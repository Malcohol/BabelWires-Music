/**
 * Write a Standard MIDI File based on the contents of a tree of Features.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <Smf/smfWriter.hpp>

#include <Smf/Percussion/gm2StandardPercussionSet.hpp>
#include <Smf/Percussion/gmPercussionSet.hpp>
#include <Smf/gmSpec.hpp>
#include <Smf/midiInstrumentMapping.hpp>
#include <Smf/smfCommon.hpp>
#include <Smf/unknownMidiInstrumentEvent.hpp>

#include <MusicLib/DataTypes/minCentreMaxValue.hpp>
#include <MusicLib/Types/Track/TrackEvents/keySignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/metronomeIntervalEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/notePressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/notationRateEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/panEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/percussionEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/pitchBendEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/pressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/selectInstrumentEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/timeSignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/volumeEvent.hpp>
#include <MusicLib/Utilities/filteredTrackIterator.hpp>
#include <MusicLib/Utilities/trackTraverser.hpp>

#include <BabelWiresLib/TypeSystem/typeSystem.hpp>
#include <BabelWiresLib/Types/File/fileTypeT.hpp>
#include <BaseLib/Context/context.hpp>

#include <BaseLib/Log/userLogger.hpp>

#include <algorithm>
#include <numeric>
#include <set>
#include <sstream>

namespace {
    // See page 237 of the SC-8850 English manual for the part to block conversion.
    // We will always use the default part mapping, where parts correspond to midi channels.
    const std::array<unsigned int, 16> s_gsChannelToBlockMapping{1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 10, 11, 12, 13, 14, 15};

    bool hasValidMidiAddress(const smf::UnknownMidiInstrumentEvent& event) {
        const auto msb = event.getBankMSB();
        const auto lsb = event.getBankLSB();
        return (event.getProgram() <= 127) && (!msb || (*msb <= 127)) && (!lsb || (*lsb <= 127));
    }

} // namespace

smf::SmfWriter::SmfWriter(const babelwires::Context& context, babelwires::UserLogger& userLogger,
                          const babelwires::ValueTreeRoot& sequence, std::ostream& ostream)
    : m_projectContext(context)
    , m_userLogger(userLogger)
    , m_smfFeature(sequence)
    , m_ostream(ostream)
    , m_os(&m_ostream)
    , m_division(256)
    , m_standardPercussionSets(context) {}

void smf::SmfWriter::writeUint16(std::uint16_t i) {
    m_os->put(i >> 8);
    m_os->put(i & 255);
}

void smf::SmfWriter::writeUint24(std::uint32_t i) {
    assert((i < (1 << 24)) && "Value cannot be represented in 24 bits");
    m_os->put(i >> 16);
    m_os->put((i >> 8) & 255);
    m_os->put(i & 255);
}

void smf::SmfWriter::writeUint32(std::uint32_t i) {
    m_os->put(i >> 24);
    m_os->put((i >> 16) & 255);
    m_os->put((i >> 8) & 255);
    m_os->put(i & 255);
}

void smf::SmfWriter::writeVariableLengthQuantity(std::uint32_t i) {
    assert((i <= 0x0fffffff) && "Value is too big for a variable-lengths quantity");

    if (i >= (1u << 21)) {
        m_os->put(((i >> 21) & 0x7f) | 0x80);
    }
    if (i >= (1u << 14)) {
        m_os->put(((i >> 14) & 0x7f) | 0x80);
    }
    if (i >= (1u << 7)) {
        m_os->put(((i >> 7) & 0x7f) | 0x80);
    }
    m_os->put(i & 0x7f);
}

void smf::SmfWriter::writeModelDuration(const bw_music::Duration& time, const bw_music::Duration& previousTime) {
    assert((previousTime >= 0) && (time >= previousTime));
    const auto toTicks = [this](const bw_music::Duration& absoluteTime) {
        const std::int64_t scaled = static_cast<std::int64_t>(absoluteTime.getNumerator()) * m_division * 4;
        const std::int64_t denominator = absoluteTime.getDenominator();
        if ((scaled % denominator != 0) && !m_warnedAboutRounding) {
            m_userLogger.logWarning() << "Some MIDI event times were rounded to the nearest tick";
            m_warnedAboutRounding = true;
        }
        return (scaled + denominator / 2) / denominator;
    };

    const std::int64_t currentTicks = toTicks(time);
    const std::int64_t previousTicks = toTicks(previousTime);
    const std::int64_t ticks = currentTicks - previousTicks;
    constexpr std::int64_t maxDelta = 0x0fffffff;
    if ((ticks > maxDelta) && !m_warnedAboutTruncation) {
        m_userLogger.logWarning() << "A MIDI event delta exceeded the maximum and was truncated";
        m_warnedAboutTruncation = true;
    }
    // TODO Insert dummy events, such as empty text meta-events, to preserve deltas longer than maxDelta.
    writeVariableLengthQuantity(static_cast<std::uint32_t>(std::min(ticks, maxDelta)));
}

void smf::SmfWriter::writeTempoEvent(bw_music::Tempo tempo) {
    m_os->put(0xffu);
    m_os->put(0x51u);
    m_os->put(0x03u);

    writeUint24(tempo.getMicrosecondsPerQuaternote());
}

void smf::SmfWriter::writeTextMetaEvent(int type, const babelwires::Text& text) {
    assert((0 <= type) && (type <= 15) && "Type is out-of-range.");
    babelwires::Byte t = type;
    m_os->put(0xffu);
    m_os->put(t);

    const std::string asciiText = text.tryToPrintableAscii();
    writeVariableLengthQuantity(asciiText.length());

    *m_os << asciiText;
}

smf::SmfSequence::ConstInstance smf::SmfWriter::getSmfSequenceConst() const {
    return babelwires::FileTypeT<SmfSequence>::ConstInstance(m_smfFeature).getConts();
}

void smf::SmfWriter::writeHeaderChunk(const OutputTracks& tracks) {
    const auto& smfType = getSmfSequenceConst();

    constexpr std::uint64_t maxDivision = 0x7fff;
    std::uint64_t requiredDivision = 1;
    // Model durations are in whole notes; MIDI divisions are ticks per quarter note.
    const auto includeDuration = [&requiredDivision](bw_music::Duration duration) {
        if (requiredDivision > maxDivision) {
            return;
        }
        const auto denominator = static_cast<std::uint64_t>(duration.getDenominator());
        const std::uint64_t required = denominator / std::gcd(denominator, std::uint64_t{4});
        requiredDivision = std::lcm(requiredDivision, required);
    };

    for (const auto& outputTrack : tracks) {
        for (const auto& [channelNumber, track] : outputTrack) {
            includeDuration(track->getDuration());
            for (const auto& event : *track) {
                includeDuration(event.getTimeSinceLastEvent());
            }
        }
    }
    m_division = static_cast<int>(std::min(requiredDivision, maxDivision));

    const unsigned int tagIndex = smfType.getInstanceType().getIndexOfTag(smfType.getSelectedTag());

    m_os->write("MThd", 4);
    writeUint32(6);
    writeUint16(tagIndex);
    writeUint16(static_cast<std::uint16_t>(tracks.size()));

    // 0 in high-bit implies metrical.
    writeUint16(m_division);
}

void smf::SmfWriter::write14bitControllerEventContents(int channelNumber, babelwires::Byte controllerMsb,
                                                       babelwires::Byte controllerLsb, std::uint32_t value) {
    assert((channelNumber >= 0) && (channelNumber <= 15) && "Channel number is out-of-range.");
    assert(value <= 0x3fff && "Value is out-of-range.");
    assert(controllerMsb <= 0x7F && "Controller MSB is out-of-range.");
    assert(controllerLsb <= 0x7F && "Controller LSB is out-of-range.");
    const std::uint8_t msb = (value >> 7) & 0x7F;
    const std::uint8_t lsb = value & 0x7F;
    m_os->put(0b10110000 | channelNumber);
    m_os->put(controllerMsb);
    m_os->put(msb);
    // Note: We cannot optimize away the LSB event even if the LSB is zero: The parser interprets an MSB with no LSB as
    // a 7-bit value which will get scaled. This is not the same as writing an MSB with a zero LSB explicitly.
    // TODO It would be possible to maintain the running state and skip either the MSB or LSB if it hasn't changed.
    writeVariableLengthQuantity(0);
    m_os->put(0b10110000 | channelNumber);
    m_os->put(controllerLsb);
    m_os->put(lsb);
}

smf::SmfWriter::WriteTrackEventResult
smf::SmfWriter::writeInstrumentSelection(int channelNumber, bw_music::Duration eventTime,
                                         bw_music::Duration previousEventTime,
                                         const bw_music::SelectInstrumentEvent& selection) {
    const auto spec = getSmfSequenceConst().getMeta().getSpec().get();
    if (m_channelSetup[channelNumber].m_kitIfPercussion) {
        m_userLogger.logWarning() << "Melodic instrument selection on channel " << channelNumber
                                  << " cannot be written because the channel uses a percussion kit";
        return WriteTrackEventResult::Warned;
    }
    if ((spec == GMSpecType::Value::GM) && (channelNumber == 9)) {
        m_userLogger.logWarning() << "Melodic instrument selection on channel " << channelNumber
                                  << " cannot be represented in GM";
        return WriteTrackEventResult::Warned;
    }

    std::optional<babelwires::Byte> bankMSB;
    std::optional<babelwires::Byte> bankLSB;
    babelwires::Byte program;
    if (const auto* unknown = selection.tryAs<UnknownMidiInstrumentEvent>()) {
        if ((spec != GMSpecType::Value::NONE) && (spec != unknown->getSpec())) {
            m_userLogger.logWarning() << "Unknown MIDI instrument on channel " << channelNumber << " from spec "
                                      << GMSpecType::getIdentifierFromValue(unknown->getSpec())
                                      << " cannot be written to spec " << GMSpecType::getIdentifierFromValue(spec);
            return WriteTrackEventResult::Warned;
        }
        bankMSB = unknown->getBankMSB();
        bankLSB = unknown->getBankLSB();
        program = unknown->getProgram();
        if (!hasValidMidiAddress(*unknown)) {
            m_userLogger.logWarning() << "Invalid MIDI instrument address on channel " << channelNumber;
            return WriteTrackEventResult::Warned;
        }
        if (!bankMSB || !bankLSB) {
            m_userLogger.logWarning() << "Unknown MIDI instrument on channel " << channelNumber
                                      << " depends on an unknown bank state";
        }
    } else {
        const auto address = getMidiAddressForInstrument(spec, selection.getInstrument());
        if (!address) {
            m_userLogger.logWarning() << "Instrument " << selection.getInstrument() << " on channel " << channelNumber
                                      << " has no MIDI address in the " << GMSpecType::getIdentifierFromValue(spec)
                                      << " spec";
            return WriteTrackEventResult::Warned;
        }
        if ((spec != GMSpecType::Value::GM) || m_channelSetup[channelNumber].m_requiresGmBankSelects) {
            bankMSB = address->m_bankMSB;
            bankLSB = address->m_bankLSB;
        }
        program = address->m_program;
    }

    writeModelDuration(eventTime, previousEventTime);
    if ((spec == GMSpecType::Value::GS) && (channelNumber == 9)) {
        writeGsPartMode(channelNumber, 0);
        writeVariableLengthQuantity(0);
    }
    const auto controlStatus = static_cast<std::uint8_t>(0b10110000 | channelNumber);
    if (bankMSB) {
        writeMessage(std::array<std::uint8_t, 3>{controlStatus, c_bankSelectMsbController, *bankMSB});
        writeVariableLengthQuantity(0);
    }
    if (bankLSB) {
        writeMessage(std::array<std::uint8_t, 3>{controlStatus, c_bankSelectLsbController, *bankLSB});
        writeVariableLengthQuantity(0);
    }
    writeMessage(std::array<std::uint8_t, 2>{static_cast<std::uint8_t>(0b11000000 | channelNumber), program});
    return WriteTrackEventResult::Written;
}

void smf::SmfWriter::writeTimeSignature(bw_music::Duration eventTime, bw_music::Duration previousEventTime,
                                        const bw_music::TimeSignature& signature, babelwires::Rational notationRate,
                                        bw_music::Duration metronomeInterval) {
    const std::int64_t scaledRate = 8 * static_cast<std::int64_t>(notationRate.getNumerator());
    const std::int64_t scaledInterval = 96 * static_cast<std::int64_t>(metronomeInterval.getNumerator());
    const auto rateDenominator = notationRate.getDenominator();
    const auto intervalDenominator = metronomeInterval.getDenominator();
    std::uint8_t notesPerMidiQuarter = 8;
    std::uint8_t clocksPerClick = 24;
    if ((scaledRate % rateDenominator != 0) || (scaledRate / rateDenominator < 1) ||
        (scaledRate / rateDenominator > 255)) {
        m_userLogger.logWarning() << "The notation rate " << notationRate
                                  << " cannot be represented in SMF; using default 1 at time " << eventTime;
    } else {
        notesPerMidiQuarter = static_cast<std::uint8_t>(scaledRate / rateDenominator);
    }
    if ((scaledInterval % intervalDenominator != 0) ||
        (scaledInterval / intervalDenominator < 1) || (scaledInterval / intervalDenominator > 255)) {
        m_userLogger.logWarning() << "The metronome interval " << metronomeInterval
                                  << " cannot be represented in SMF; using default 1/4 at time " << eventTime;
    } else {
        clocksPerClick = static_cast<std::uint8_t>(scaledInterval / intervalDenominator);
    }
    writeModelDuration(eventTime, previousEventTime);
    writeMessage(std::array<std::uint8_t, 7>{0xff, 0x58, 0x04, signature.getNumerator(),
                                             signature.getDenominatorPower(), clocksPerClick, notesPerMidiQuarter});
}

smf::SmfWriter::WriteTrackEventResult smf::SmfWriter::writeTrackEvent(int channelNumber, bw_music::Duration eventTime,
                                                                      bw_music::Duration previousEventTime,
                                                                      const bw_music::TrackEvent& e) {
    // Channel number -1 is used for global events.
    assert(channelNumber >= -1);
    assert(channelNumber <= 15);

    if (channelNumber == -1) {
        if (const auto* tempo = e.tryAs<bw_music::TempoEvent>()) {
            writeModelDuration(eventTime, previousEventTime);
            writeTempoEvent(tempo->getTempoValue());
            return WriteTrackEventResult::Written;
        }
        if (const auto* keyEvent = e.tryAs<bw_music::KeySignatureEvent>()) {
            const auto key = keyEvent->getKeySignature();
            const auto accidental =
                std::find(c_keySignatureAccidentals.begin(), c_keySignatureAccidentals.end(), key.m_accidentals);
            assert(accidental != c_keySignatureAccidentals.end());
            const int count = static_cast<int>(accidental - c_keySignatureAccidentals.begin()) - 7;
            std::uint8_t mode;
            switch (key.m_mode) {
                case bw_music::KeySignatureModeEnum::Value::Major:
                    mode = 0;
                    break;
                case bw_music::KeySignatureModeEnum::Value::Minor:
                    mode = 1;
                    break;
                default:
                    assert(false);
                    break;
            }
            writeModelDuration(eventTime, previousEventTime);
            writeMessage(std::array<std::uint8_t, 5>{0xff, 0x59, 0x02, static_cast<std::uint8_t>(count), mode});
            return WriteTrackEventResult::Written;
        }
    } else {
        if (const auto* selection = e.tryAs<bw_music::SelectInstrumentEvent>()) {
            return writeInstrumentSelection(channelNumber, eventTime, previousEventTime, *selection);
        }
        if (const auto* pan = e.tryAs<bw_music::PanEvent>()) {
            writeModelDuration(eventTime, previousEventTime);
            write14bitControllerEventContents(channelNumber, c_panMsbController, c_panLsbController,
                                              pan->getPanStorage().getUnsigned<14>());
            return WriteTrackEventResult::Written;
        }
        if (const auto* volume = e.tryAs<bw_music::VolumeEvent>()) {
            writeModelDuration(eventTime, previousEventTime);
            write14bitControllerEventContents(channelNumber, c_volumeMsbController, c_volumeLsbController,
                                              volume->getVolumeStorage().getUnsigned<14>());
            return WriteTrackEventResult::Written;
        }
        if (const auto* expression = e.tryAs<bw_music::ExpressionEvent>()) {
            writeModelDuration(eventTime, previousEventTime);
            write14bitControllerEventContents(channelNumber, c_expressionMsbController, c_expressionLsbController,
                                              expression->getExpressionStorage().getUnsigned<14>());
            return WriteTrackEventResult::Written;
        }
        if (const auto* sustain = e.tryAs<bw_music::SustainEvent>()) {
            writeModelDuration(eventTime, previousEventTime);
            m_os->put(0b10110000 | channelNumber);
            m_os->put(c_sustainController);
            m_os->put(sustain->getSustainStorage().getUnsigned<7>());
            return WriteTrackEventResult::Written;
        }
        if (const auto* pitchBend = e.tryAs<bw_music::PitchBendEvent>()) {
            writeModelDuration(eventTime, previousEventTime);
            const std::uint16_t encodedPitchBend =
                static_cast<std::uint16_t>(pitchBend->getPitchBendStorage().getUnsigned<14>());
            m_os->put(0b11100000 | channelNumber);
            m_os->put(encodedPitchBend & 0x7f);
            m_os->put((encodedPitchBend >> 7) & 0x7f);
            return WriteTrackEventResult::Written;
        }
        if (const auto* channelPressure = e.tryAs<bw_music::PressureEvent>()) {
            writeModelDuration(eventTime, previousEventTime);
            m_os->put(0b11010000 | channelNumber);
            m_os->put(channelPressure->getPressureStorage().getUnsigned<7>());
            return WriteTrackEventResult::Written;
        }
        if (const auto* notePressure = e.tryAs<bw_music::NotePressureEvent>()) {
            writeModelDuration(eventTime, previousEventTime);
            m_os->put(0b10100000 | channelNumber);
            m_os->put(notePressure->getPitch());
            m_os->put(notePressure->getPressureStorage().getUnsigned<7>());
            return WriteTrackEventResult::Written;
        }

        if (const bw_music::PercussionSetWithPitchMap* const kitIfPercussion =
                m_channelSetup[channelNumber].m_kitIfPercussion) {
            if (const bw_music::PercussionOnEvent* percussionOn = e.tryAs<bw_music::PercussionOnEvent>()) {
                if (auto maybePitch = kitIfPercussion->tryGetPitchFromInstrument(percussionOn->getInstrument())) {
                    writeModelDuration(eventTime, previousEventTime);
                    m_os->put(0b10010000 | channelNumber);
                    m_os->put(*maybePitch);
                    m_os->put(percussionOn->getVelocityStorage().getUnsigned<7>());
                    return WriteTrackEventResult::Written;
                } else {
                    return WriteTrackEventResult::NotInPercussionSet;
                }
            } else if (const bw_music::PercussionOffEvent* percussionOff = e.tryAs<bw_music::PercussionOffEvent>()) {
                if (auto maybePitch = kitIfPercussion->tryGetPitchFromInstrument(percussionOff->getInstrument())) {
                    writeModelDuration(eventTime, previousEventTime);
                    m_os->put(0b10000000 | channelNumber);
                    m_os->put(*maybePitch);
                    m_os->put(percussionOff->getVelocityStorage().getUnsigned<7>());
                    return WriteTrackEventResult::Written;
                } else {
                    return WriteTrackEventResult::NotInPercussionSet;
                }
            }
        } else {
            if (const bw_music::NoteOnEvent* noteOn = e.tryAs<bw_music::NoteOnEvent>()) {
                writeModelDuration(eventTime, previousEventTime);
                m_os->put(0b10010000 | channelNumber);
                m_os->put(noteOn->getPitch());
                m_os->put(noteOn->getVelocityStorage().getUnsigned<7>());
                return WriteTrackEventResult::Written;
            } else if (const bw_music::NoteOffEvent* noteOff = e.tryAs<bw_music::NoteOffEvent>()) {
                writeModelDuration(eventTime, previousEventTime);
                m_os->put(0b10000000 | channelNumber);
                m_os->put(noteOff->getPitch());
                m_os->put(noteOff->getVelocityStorage().getUnsigned<7>());
                return WriteTrackEventResult::Written;
            }
        }
    }
    return WriteTrackEventResult::WrongCategory;
}

void smf::SmfWriter::writeTrackEvents(const std::vector<ChannelAndTrack>& tracks) {
    const int numTracks = tracks.size();

    bw_music::Duration trackDuration = 0;

    // TODO Use the mergeFunction to multiplex the channels.

    std::vector<bw_music::TrackTraverser<bw_music::FilteredTrackIterator<bw_music::TrackEvent>>> traversers;

    for (int i = 0; i < numTracks; ++i) {
        const bw_music::Track& track = *std::get<1>(tracks[i]);
        traversers.emplace_back(track, bw_music::iterateOver<bw_music::TrackEvent>(track));
        traversers.back().leastUpperBoundDuration(trackDuration);
    }

    bw_music::Duration timeSinceStart = 0;
    bw_music::Duration timeOfLastEvent = 0;
    bw_music::TimeSignature timeSignature;
    babelwires::Rational notationRate = 1;
    bw_music::Duration metronomeInterval(1, 4);
    bool hasMoreEvents = true;
    while (hasMoreEvents) {
        bw_music::Duration timeToNextEvent = trackDuration - timeSinceStart;
        for (int i = 0; i < numTracks; ++i) {
            traversers[i].greatestLowerBoundNextEvent(timeToNextEvent);
        }

        hasMoreEvents = false;
        for (int i = 0; i < numTracks; ++i) {
            const int channelNumber = std::get<0>(tracks[i]);
            bool timeSignaturePending = false;
            traversers[i].advance(timeToNextEvent, [this, &timeToNextEvent, &timeOfLastEvent, &timeSinceStart,
                                                    &timeSignature, &notationRate, &metronomeInterval,
                                                    &timeSignaturePending, channelNumber](const bw_music::TrackEvent& event) {
                if (channelNumber == -1) {
                    if (const auto* signature = event.tryAs<bw_music::TimeSignatureEvent>()) {
                        timeSignature = signature->getTimeSignature();
                        timeSignaturePending = true;
                        return;
                    }
                    if (const auto* rate = event.tryAs<bw_music::NotationRateEvent>()) {
                        notationRate = rate->getRate();
                        timeSignaturePending = true;
                        return;
                    }
                    if (const auto* interval = event.tryAs<bw_music::MetronomeIntervalEvent>()) {
                        metronomeInterval = interval->getInterval();
                        timeSignaturePending = true;
                        return;
                    }
                }
                const bw_music::Duration eventTime = timeSinceStart + timeToNextEvent;
                const auto result = writeTrackEvent(channelNumber, eventTime, timeOfLastEvent, event);
                if (result == WriteTrackEventResult::Written) {
                    timeOfLastEvent = eventTime;
                } else if (result != WriteTrackEventResult::Warned) {
                    // TODO Build summary and report once, rather than one at a time.
                    m_userLogger.logWarning() << "Event could not be written";
                }
            });
            if (timeSignaturePending) {
                const bw_music::Duration eventTime = timeSinceStart + timeToNextEvent;
                writeTimeSignature(eventTime, timeOfLastEvent, timeSignature, notationRate, metronomeInterval);
                timeOfLastEvent = eventTime;
            }
            hasMoreEvents = hasMoreEvents || traversers[i].hasMoreEvents();
        }

        timeSinceStart += timeToNextEvent;
    }

    // End of track event.
    writeModelDuration(trackDuration, timeOfLastEvent);
}

template <std::size_t N> void smf::SmfWriter::writeMessage(const std::array<std::uint8_t, N>& message) {
    for (int i = 0; i < message.size(); ++i) {
        m_os->put(message[i]);
    }
}

void smf::SmfWriter::writeGsPartMode(int channelNumber, babelwires::Byte mode) {
    const std::uint8_t block = 0x10 | s_gsChannelToBlockMapping[channelNumber];
    const std::uint8_t checksum = (0x80 - ((0x40 + block + 0x15 + mode) % 0x80)) % 0x80;
    writeMessage(std::array<std::uint8_t, 12>{0b11110000, 0x0A, 0x41, 0x10, 0x42, 0x12, 0x40, block, 0x15, mode,
                                              checksum, 0xF7});
}

namespace {
    bool hasTempoEventAtTimeZero(const bw_music::Track& track) {
        for (const auto& event : track) {
            if (event.getTimeSinceLastEvent() > 0) {
                return false;
            } else if (const auto* tempoEvent = event.tryAs<bw_music::TempoEvent>()) {
                return true;
            }
        }
        return false;
    }
} // namespace

void smf::SmfWriter::writeGlobalSetup(const bw_music::Track* globalTrack) {
    const auto& metadata = getSmfSequenceConst().getMeta();

    switch (metadata.getSpec().get()) {
        case GMSpecType::Value::GM:
            writeVariableLengthQuantity(0);
            writeMessage(std::array<std::uint8_t, 7>{0b11110000, 0x05, 0x7E, 0x7F, 0x09, 0x01, 0xF7});
            break;
        case GMSpecType::Value::GM2:
            writeVariableLengthQuantity(0);
            writeMessage(std::array<std::uint8_t, 7>{0b11110000, 0x05, 0x7E, 0x7F, 0x09, 0x03, 0xF7});
            break;
        case GMSpecType::Value::GS:
            writeVariableLengthQuantity(0);
            writeMessage(std::array<std::uint8_t, 12>{0b11110000, 0x0A, 0x41, 0x10, 0x42, 0x12, 0x40, 0x00, 0x7F, 0x00,
                                                      0x41, 0xF7});
            break;
        case GMSpecType::Value::XG:
            writeVariableLengthQuantity(0);
            writeMessage(
                std::array<std::uint8_t, 10>{0b11110000, 0x08, 0x43, 0x10, 0x4C, 0x00, 0x00, 0x7E, 0x00, 0xF7});
        default:
        case GMSpecType::Value::NONE:
            break;
    }

    if (const auto& copyright = metadata.tryGetCopyR()) {
        if (!copyright->get().getData().empty()) {
            writeVariableLengthQuantity(0);
            writeTextMetaEvent(2, copyright->get());
        }
    }
    if (const auto& sequenceOrTrackName = metadata.tryGetName()) {
        if (!sequenceOrTrackName->get().getData().empty()) {
            writeVariableLengthQuantity(0);
            writeTextMetaEvent(3, sequenceOrTrackName->get());
        }
    }
    if (const auto& initialTempo = metadata.tryGetITempo()) {
        if (globalTrack && hasTempoEventAtTimeZero(*globalTrack)) {
            // The logic for preferring the global track's initial tempo is that that the tempo events in the global
            // track might have subtle relationships not accounted for by the explicitly set initial tempo.
            m_userLogger.logWarning()
                << "The global track has a tempo event at time 0, so the explicitly set initial tempo will be ignored.";
        } else {
            writeVariableLengthQuantity(0);
            writeTempoEvent(bw_music::TempoEvent(0, initialTempo->get().toDouble()).getTempoValue());
        }
        // MAYBEDO If neither then write a 120 bpm tempo event, since that is the MIDI default.
    }
}

void smf::SmfWriter::writeTrack(const std::vector<ChannelAndTrack>& tracks, bool includeGlobalSetup) {
    std::ostream* oldStream = m_os;
    std::ostringstream tempStream;
    m_os = &tempStream;
    if (includeGlobalSetup) {
        const bw_music::Track* globalTrack = nullptr;
        for (const auto& trackAndChannel : tracks) {
            if (std::get<0>(trackAndChannel) == -1) {
                globalTrack = std::get<1>(trackAndChannel);
                break;
            }
        }
        writeGlobalSetup(globalTrack);
    }

    const GMSpecType::Value gmSpec = getSmfSequenceConst().getMeta().getSpec().get();

    for (int i = 0; i < tracks.size(); ++i) {
        const int channelNumber = std::get<0>(tracks[i]);
        if (channelNumber == -1) {
            // No channel setup required when track is just for global events.
            continue;
        }
        ChannelSetup& channelSetup = m_channelSetup[channelNumber];
        if (!channelSetup.m_setupWritten) {
            const std::optional<StandardPercussionSets::ChannelSetupInfo> info =
                m_standardPercussionSets.getChannelSetupInfoFromPercussionSet(channelSetup.m_kitIfPercussion,
                                                                              channelNumber);
            if (info) {
                if (gmSpec == GMSpecType::Value::GS) {
                    // Set GS "Use For Rhythm Part"
                    writeVariableLengthQuantity(0);
                    writeGsPartMode(channelNumber, info->m_gsPartMode);
                } else {
                    // Bank select MSB
                    writeVariableLengthQuantity(0);
                    writeMessage(std::array<std::uint8_t, 3>{static_cast<std::uint8_t>(0b10110000 | channelNumber),
                                                             0x00, info->m_bankMSB});

                    // Bank select LSB
                    writeVariableLengthQuantity(0);
                    writeMessage(std::array<std::uint8_t, 3>{static_cast<std::uint8_t>(0b10110000 | channelNumber),
                                                             0x20, info->m_bankLSB});
                }

                // Program change.
                writeVariableLengthQuantity(0);
                writeMessage(std::array<std::uint8_t, 2>{static_cast<std::uint8_t>(0b11000000 | channelNumber),
                                                         info->m_program});
            }
            channelSetup.m_setupWritten = true;
        }
    }

    writeTrackEvents(tracks);

    // End of track.
    m_os->put(0xffu);
    m_os->put(0x2Fu);
    m_os->put(0x00u);

    m_os = oldStream;
    m_os->write("MTrk", 4);
    writeUint32(static_cast<std::uint32_t>(tempStream.tellp()));
    m_os->write(tempStream.str().data(), tempStream.tellp());
}

void smf::SmfWriter::setUpPercussionKit(const std::unordered_set<babelwires::ShortId>& instrumentsInUse,
                                        int channelNumber) {
    const GMSpecType::Value gmSpec = getSmfSequenceConst().getMeta().getSpec().get();
    std::unordered_set<babelwires::ShortId> excludedInstruments;
    m_channelSetup[channelNumber].m_kitIfPercussion =
        m_standardPercussionSets.getBestPercussionSet(gmSpec, channelNumber, instrumentsInUse, excludedInstruments);
    if (!excludedInstruments.empty()) {
        m_userLogger.logWarning() << "Percussion events for " << excludedInstruments.size()
                                  << " instruments could not be represented in channel " << channelNumber;
    }
}

namespace {
    void getPercussionInstrumentsInUse(const bw_music::Track& track,
                                       std::unordered_set<babelwires::ShortId>& instrumentsInUse) {
        for (auto it : bw_music::iterateOver<bw_music::PercussionEvent>(track)) {
            instrumentsInUse.insert(it.getInstrument());
        }
    }

} // namespace

void smf::SmfWriter::setUpChannels(const OutputTracks& tracks) {
    std::array<std::unordered_set<babelwires::ShortId>, 16> instrumentsInUse;
    const auto spec = getSmfSequenceConst().getMeta().getSpec().get();
    for (const auto& outputTrack : tracks) {
        for (const auto& [channelNumber, track] : outputTrack) {
            if (channelNumber >= 0) {
                getPercussionInstrumentsInUse(*track, instrumentsInUse[channelNumber]);
                if (spec == GMSpecType::Value::GM) {
                    for (const auto& event : bw_music::iterateOver<UnknownMidiInstrumentEvent>(*track)) {
                        if ((event.getSpec() == spec) && hasValidMidiAddress(event) &&
                            ((event.getBankMSB() && (*event.getBankMSB() != 0)) ||
                             (event.getBankLSB() && (*event.getBankLSB() != 0)))) {
                            m_channelSetup[channelNumber].m_requiresGmBankSelects = true;
                        }
                    }
                }
            }
        }
    }
    for (int i = 0; i < 16; ++i) {
        setUpPercussionKit(instrumentsInUse[i], i);
    }
}

void smf::SmfWriter::write() {
    const auto& smfType = getSmfSequenceConst();
    const auto& globalTrack = smfType.getGlobal().get();
    const auto& instrumentState = smfType.getInstSt();
    std::array<bool, 16> hasHost{};
    OutputTracks outputTracks;

    const auto addChannelTracks = [&instrumentState, &hasHost](const RecordOfMidiTracks::ConstInstance& tracks,
                                                               std::vector<ChannelAndTrack>& outputTrack) {
        for (unsigned int c = 0; c < 16; ++c) {
            if (auto track = tracks.tryGetTrack(c)) {
                if (!hasHost[c]) {
                    if (auto state = instrumentState.tryGetTrack(c)) {
                        outputTrack.emplace_back(c, &state->get());
                    }
                    hasHost[c] = true;
                }
                outputTrack.emplace_back(c, &track->get());
            }
        }
    };

    if (smfType.getInstanceType().getIndexOfTag(smfType.getSelectedTag()) == 0) {
        outputTracks.resize(1);
        outputTracks[0].emplace_back(-1, &globalTrack);
        addChannelTracks(smfType.getTrcks0(), outputTracks[0]);
    } else {
        const auto& tracks = smfType.getTrcks1();
        const int numTracks = tracks.getSize();
        outputTracks.resize(numTracks);
        outputTracks[0].emplace_back(-1, &globalTrack);
        for (int i = 0; i < numTracks; ++i) {
            addChannelTracks(tracks.getEntry(i), outputTracks[i]);
        }
    }

    for (unsigned int c = 0; c < 16; ++c) {
        if (!hasHost[c]) {
            if (auto state = instrumentState.tryGetTrack(c)) {
                if ((state->get().getNumEvents() > 0) || (state->get().getDuration() > 0)) {
                    m_userLogger.logWarning()
                        << "Instrument state on channel " << c << " has no output track and will be ignored";
                }
            }
        }
    }

    setUpChannels(outputTracks);
    writeHeaderChunk(outputTracks);
    for (std::size_t i = 0; i < outputTracks.size(); ++i) {
        writeTrack(outputTracks[i], i == 0);
    }
}

void smf::writeToSmf(const babelwires::Context& context, babelwires::UserLogger& userLogger,
                     const babelwires::ValueTreeRoot& sequence, std::ostream& output) {
    smf::SmfWriter writer(context, userLogger, sequence, output);
    writer.write();
}

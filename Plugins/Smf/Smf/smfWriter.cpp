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
#include <Smf/midiTrackAndChannel.hpp>
#include <Smf/smfCommon.hpp>

#include <MusicLib/Types/Track/TrackEvents/notePressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/panEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/percussionEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/pitchBendEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/pressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/volumeEvent.hpp>
#include <MusicLib/Utilities/filteredTrackIterator.hpp>
#include <MusicLib/Utilities/minCentreMaxValue.hpp>
#include <MusicLib/Utilities/musicUtilities.hpp>
#include <MusicLib/Utilities/trackTraverser.hpp>

#include <BabelWiresLib/TypeSystem/typeSystem.hpp>
#include <BabelWiresLib/Types/File/fileTypeT.hpp>
#include <BaseLib/Context/context.hpp>

#include <BaseLib/Log/userLogger.hpp>

#include <algorithm>
#include <set>
#include <sstream>

namespace {
    // See page 237 of the SC-8850 English manual for the part to block conversion.
    // We will always use the default part mapping, where parts correspond to midi channels.
    const std::array<unsigned int, 16> s_gsChannelToBlockMapping{1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 10, 11, 12, 13, 14, 15};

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

    if (const std::uint32_t b0 = ((i >> 21) & 0x7f)) {
        m_os->put(b0 | 0x80);
    }
    if (const std::uint32_t b1 = ((i >> 14) & 0x7f)) {
        m_os->put(b1 | 0x80);
    }
    if (const std::uint32_t b2 = ((i >> 7) & 0x7f)) {
        m_os->put(b2 | 0x80);
    }
    const std::uint32_t b3 = i & 0x7f;
    m_os->put(b3);
}

void smf::SmfWriter::writeModelDuration(const bw_music::ModelDuration& d) {
    // TODO: Quantize if this isn't exact.
    const int numDivisions = (d.getNumerator() * m_division * 4) / (d.getDenominator());
    writeVariableLengthQuantity(numDivisions);
}

void smf::SmfWriter::writeTempoEvent(bw_music::TempoValue tempo) {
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

void smf::SmfWriter::writeHeaderChunk(unsigned int numTracks) {
    const auto& smfType = getSmfSequenceConst();

    assert((m_division < (2 << 15)) && "division is too large");

    const unsigned int tagIndex = smfType.getInstanceType().getIndexOfTag(smfType.getSelectedTag());

    m_os->write("MThd", 4);
    writeUint32(6);
    writeUint16(tagIndex);
    writeUint16((tagIndex == 0) ? 1 : numTracks);

    {
        int division = 1;
        applyToAllTracks([&division](unsigned int channelNumber, const bw_music::Track& track) {
            division = babelwires::lcm(division, bw_music::getMinimumDenominator(track));
        });
        division = babelwires::lcm(division, bw_music::getMinimumDenominator(smfType.getGlobal().get()));
        m_division = division;
    }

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
    writeModelDuration(0);
    m_os->put(0b10110000 | channelNumber);
    m_os->put(controllerLsb);
    m_os->put(lsb);
}

smf::SmfWriter::WriteTrackEventResult smf::SmfWriter::writeTrackEvent(int channelNumber,
                                                                      bw_music::ModelDuration timeSinceLastEvent,
                                                                      const bw_music::TrackEvent& e) {
    // Channel number -1 is used for global events such as tempo.
    assert(channelNumber >= -1);
    assert(channelNumber <= 15);

    if (channelNumber == -1) {
        if (const auto* tempo = e.tryAs<bw_music::TempoEvent>()) {
            writeModelDuration(timeSinceLastEvent);
            writeTempoEvent(tempo->getTempoValue());
            return WriteTrackEventResult::Written;
        }
    } else {
        if (const auto* pan = e.tryAs<bw_music::PanEvent>()) {
            writeModelDuration(timeSinceLastEvent);
            write14bitControllerEventContents(channelNumber, c_panMsbController, c_panLsbController,
                                              pan->getPanStorage().getUnsigned<14>());
            return WriteTrackEventResult::Written;
        }
        if (const auto* volume = e.tryAs<bw_music::VolumeEvent>()) {
            writeModelDuration(timeSinceLastEvent);
            write14bitControllerEventContents(channelNumber, c_volumeMsbController, c_volumeLsbController,
                                              volume->getVolumeStorage().getUnsigned<14>());
            return WriteTrackEventResult::Written;
        }
        if (const auto* expression = e.tryAs<bw_music::ExpressionEvent>()) {
            writeModelDuration(timeSinceLastEvent);
            write14bitControllerEventContents(channelNumber, c_expressionMsbController, c_expressionLsbController,
                                              expression->getExpressionStorage().getUnsigned<14>());
            return WriteTrackEventResult::Written;
        }
        if (const auto* sustain = e.tryAs<bw_music::SustainEvent>()) {
            writeModelDuration(timeSinceLastEvent);
            m_os->put(0b10110000 | channelNumber);
            m_os->put(c_sustainController);
            m_os->put(sustain->getSustainStorage().getUnsigned<7>());
            return WriteTrackEventResult::Written;
        }
        if (const auto* pitchBend = e.tryAs<bw_music::PitchBendEvent>()) {
            writeModelDuration(timeSinceLastEvent);
            const std::uint16_t encodedPitchBend =
                static_cast<std::uint16_t>(pitchBend->getPitchBendStorage().getUnsigned<14>());
            m_os->put(0b11100000 | channelNumber);
            m_os->put(encodedPitchBend & 0x7f);
            m_os->put((encodedPitchBend >> 7) & 0x7f);
            return WriteTrackEventResult::Written;
        }
        if (const auto* channelPressure = e.tryAs<bw_music::PressureEvent>()) {
            writeModelDuration(timeSinceLastEvent);
            m_os->put(0b11010000 | channelNumber);
            m_os->put(channelPressure->getPressureStorage().getUnsigned<7>());
            return WriteTrackEventResult::Written;
        }
        if (const auto* notePressure = e.tryAs<bw_music::NotePressureEvent>()) {
            writeModelDuration(timeSinceLastEvent);
            m_os->put(0b10100000 | channelNumber);
            m_os->put(notePressure->getPitch());
            m_os->put(notePressure->getPressureStorage().getUnsigned<7>());
            return WriteTrackEventResult::Written;
        }

        if (const bw_music::PercussionSetWithPitchMap* const kitIfPercussion =
                m_channelSetup[channelNumber].m_kitIfPercussion) {
            if (const bw_music::PercussionOnEvent* percussionOn = e.tryAs<bw_music::PercussionOnEvent>()) {
                if (auto maybePitch = kitIfPercussion->tryGetPitchFromInstrument(percussionOn->getInstrument())) {
                    writeModelDuration(timeSinceLastEvent);
                    m_os->put(0b10010000 | channelNumber);
                    m_os->put(*maybePitch);
                    m_os->put(percussionOn->getVelocityStorage().getUnsigned<7>());
                    return WriteTrackEventResult::Written;
                } else {
                    return WriteTrackEventResult::NotInPercussionSet;
                }
            } else if (const bw_music::PercussionOffEvent* percussionOff = e.tryAs<bw_music::PercussionOffEvent>()) {
                if (auto maybePitch = kitIfPercussion->tryGetPitchFromInstrument(percussionOff->getInstrument())) {
                    writeModelDuration(timeSinceLastEvent);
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
                writeModelDuration(timeSinceLastEvent);
                m_os->put(0b10010000 | channelNumber);
                m_os->put(noteOn->getPitch());
                m_os->put(noteOn->getVelocityStorage().getUnsigned<7>());
                return WriteTrackEventResult::Written;
            } else if (const bw_music::NoteOffEvent* noteOff = e.tryAs<bw_music::NoteOffEvent>()) {
                writeModelDuration(timeSinceLastEvent);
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

    bw_music::ModelDuration trackDuration = 0;

    // TODO Use the mergeFunction to multiplex the channels.

    std::vector<bw_music::TrackTraverser<bw_music::FilteredTrackIterator<bw_music::TrackEvent>>> traversers;

    for (int i = 0; i < numTracks; ++i) {
        const bw_music::Track& track = *std::get<1>(tracks[i]);
        traversers.emplace_back(track, bw_music::iterateOver<bw_music::TrackEvent>(track));
        traversers.back().leastUpperBoundDuration(trackDuration);
    }

    bw_music::ModelDuration timeSinceStart = 0;
    bw_music::ModelDuration timeOfLastEvent = 0;
    bool hasMoreEvents = true;
    while (hasMoreEvents) {
        bw_music::ModelDuration timeToNextEvent = trackDuration - timeSinceStart;
        for (int i = 0; i < numTracks; ++i) {
            traversers[i].greatestLowerBoundNextEvent(timeToNextEvent);
        }

        bool isFirstEventAtThisTime = true;
        hasMoreEvents = false;

        for (int i = 0; i < numTracks; ++i) {
            const unsigned int channelNumber = std::get<0>(tracks[i]);
            traversers[i].advance(timeToNextEvent, [this, &isFirstEventAtThisTime, &timeToNextEvent, &timeOfLastEvent,
                                                    &timeSinceStart, channelNumber](const bw_music::TrackEvent& event) {
                const bw_music::ModelDuration timeToThisEvent = isFirstEventAtThisTime ? timeToNextEvent : 0;
                const WriteTrackEventResult result = writeTrackEvent(channelNumber, timeToThisEvent, event);
                if (result == WriteTrackEventResult::Written) {
                    timeOfLastEvent = timeSinceStart + timeToNextEvent;
                    isFirstEventAtThisTime = false;
                } else {
                    // TODO Build summary and report once, rather than one at a time.
                    m_userLogger.logWarning() << "Event could not be written";
                }
            });
            hasMoreEvents = hasMoreEvents || traversers[i].hasMoreEvents();
        }

        timeSinceStart += timeToNextEvent;
    }

    // End of track event.
    writeModelDuration(trackDuration - timeOfLastEvent);
}

template <std::size_t N> void smf::SmfWriter::writeMessage(const std::array<std::uint8_t, N>& message) {
    for (int i = 0; i < message.size(); ++i) {
        m_os->put(message[i]);
    }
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
            writeModelDuration(0);
            writeMessage(std::array<std::uint8_t, 7>{0b11110000, 0x05, 0x7E, 0x7F, 0x09, 0x01, 0xF7});
            break;
        case GMSpecType::Value::GM2:
            writeModelDuration(0);
            writeMessage(std::array<std::uint8_t, 7>{0b11110000, 0x05, 0x7E, 0x7F, 0x09, 0x03, 0xF7});
            break;
        case GMSpecType::Value::GS:
            writeModelDuration(0);
            writeMessage(std::array<std::uint8_t, 12>{0b11110000, 0x0A, 0x41, 0x10, 0x42, 0x12, 0x40, 0x00, 0x7F, 0x00,
                                                      0x41, 0xF7});
            break;
        case GMSpecType::Value::XG:
            writeModelDuration(0);
            writeMessage(
                std::array<std::uint8_t, 10>{0b11110000, 0x08, 0x43, 0x10, 0x4C, 0x00, 0x00, 0x7E, 0x00, 0xF7});
        default:
        case GMSpecType::Value::NONE:
            break;
    }

    if (const auto& copyright = metadata.tryGetCopyR()) {
        if (!copyright->get().getData().empty()) {
            writeModelDuration(0);
            writeTextMetaEvent(2, copyright->get());
        }
    }
    if (const auto& sequenceOrTrackName = metadata.tryGetName()) {
        if (!sequenceOrTrackName->get().getData().empty()) {
            writeModelDuration(0);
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
            writeModelDuration(0);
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
        const unsigned int channelNumber = std::get<0>(tracks[i]);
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
                    writeModelDuration(0);
                    const std::uint8_t block = 0x10 | s_gsChannelToBlockMapping[channelNumber];
                    const std::uint8_t checksum = (0x80 - ((0x40 + block + 0x15 + info->m_gsPartMode) % 0x80)) % 0x80;
                    writeMessage(std::array<std::uint8_t, 12>{0b11110000, 0x0A, 0x41, 0x10, 0x42, 0x12, 0x40, block,
                                                              0x15, info->m_gsPartMode, checksum, 0xF7});
                } else {
                    // Bank select MSB
                    writeModelDuration(0);
                    writeMessage(std::array<std::uint8_t, 3>{static_cast<std::uint8_t>(0b10110000 | channelNumber),
                                                             0x00, info->m_bankMSB});

                    // Bank select LSB
                    writeModelDuration(0);
                    writeMessage(std::array<std::uint8_t, 3>{static_cast<std::uint8_t>(0b10110000 | channelNumber),
                                                             0x20, info->m_bankLSB});
                }

                // Program change.
                writeModelDuration(0);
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

void smf::SmfWriter::setUpPercussionSets() {
    std::array<std::unordered_set<babelwires::ShortId>, 16> instrumentsInUse;
    applyToAllTracks([this, &instrumentsInUse](unsigned int channelNumber, const bw_music::Track& track) {
        getPercussionInstrumentsInUse(track, instrumentsInUse[channelNumber]);
    });
    for (int i = 0; i < 16; ++i) {
        setUpPercussionKit(instrumentsInUse[i], i);
    }
}

void smf::SmfWriter::applyToAllTracks(std::function<void(unsigned int, const bw_music::Track&)> func) {
    const auto& smfType = getSmfSequenceConst();
    if (smfType.getInstanceType().getIndexOfTag(smfType.getSelectedTag()) == 0) {
        const auto& tracks = smfType.getTrcks0();
        for (unsigned int c = 0; c < 16; ++c) {
            if (auto track = tracks.tryGetTrack(c)) {
                func(c, track->get());
            }
        }
    } else {
        const auto& tracks = smfType.getTrcks1();
        const int numTracks = tracks.getSize();
        for (int i = 0; i < numTracks; ++i) {
            auto entry = tracks.getEntry(i);
            func(entry.getChan().get(), entry.getTrack().get());
        }
    }
}

void smf::SmfWriter::write() {
    setUpPercussionSets();

    std::vector<ChannelAndTrack> channelAndTrackValues;

    const auto& smfType = getSmfSequenceConst();
    const auto& globalTrack = smfType.getGlobal().get();

    if (smfType.getInstanceType().getIndexOfTag(smfType.getSelectedTag()) == 0) {
        const auto& tracks = smfType.getTrcks0();
        channelAndTrackValues.emplace_back(ChannelAndTrack{-1, &globalTrack});
        for (unsigned int c = 0; c < 16; ++c) {
            if (auto track = tracks.tryGetTrack(c)) {
                channelAndTrackValues.emplace_back(ChannelAndTrack{c, &track->get()});
            }
        }
        writeHeaderChunk(channelAndTrackValues.size());
        writeTrack(channelAndTrackValues, true);
    } else {
        const auto& tracks = smfType.getTrcks1();
        const int numTracks = tracks.getSize();

        // 1 for the track of Global events.
        writeHeaderChunk(numTracks + 1);

        writeTrack({ChannelAndTrack{-1, &globalTrack}}, true);

        for (int i = 0; i < numTracks; ++i) {
            channelAndTrackValues.clear();
            auto trackAndChannel = tracks.getEntry(i);
            if (trackAndChannel.getTrack().get().getNumEvents() > 0) {
                channelAndTrackValues.emplace_back(
                    ChannelAndTrack{trackAndChannel.getChan().get(), &trackAndChannel.getTrack().get()});
            }
            for (unsigned int c = 0; c < 16; ++c) {
                if (auto extraTrack = trackAndChannel.tryGetTrack(c)) {
                    if (extraTrack->get().getNumEvents() > 0) {
                        channelAndTrackValues.emplace_back(ChannelAndTrack{c, &extraTrack->get()});
                    }
                }
            }
            writeTrack(channelAndTrackValues, false);
        }
    }
}

void smf::writeToSmf(const babelwires::Context& context, babelwires::UserLogger& userLogger,
                     const babelwires::ValueTreeRoot& sequence, std::ostream& output) {
    smf::SmfWriter writer(context, userLogger, sequence, output);
    writer.write();
}

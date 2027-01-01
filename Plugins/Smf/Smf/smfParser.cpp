/**
 * Parse a Standard MIDI File into a tree of Features.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <Smf/smfParser.hpp>

#include <Smf/Parsing/smfByteParser.hpp>
#include <Smf/Percussion/gm2StandardPercussionSet.hpp>
#include <Smf/Percussion/gmPercussionSet.hpp>
#include <Smf/midiInstrumentMapping.hpp>
#include <Smf/smfCommon.hpp>
#include <Smf/unknownMidiInstrumentEvent.hpp>

#include <MusicLib/Instruments/builtInInstruments.hpp>
#include <MusicLib/Percussion/builtInPercussionInstruments.hpp>
#include <MusicLib/Types/Track/TrackEvents/instrumentEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/keySignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/metronomeIntervalEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/notePressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/notationRateEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/panEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/percussionEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/pitchBendEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/pressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/selectInstrumentEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/textEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/timeSignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/volumeEvent.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/DataTypes/minCentreMaxValue.hpp>

#include <BabelWiresLib/TypeSystem/typeSystem.hpp>
#include <BabelWiresLib/Types/File/fileTypeT.hpp>
#include <BaseLib/Context/context.hpp>
#include <BaseLib/Math/fixed.hpp>

#include <BaseLib/Log/debugLogger.hpp>
#include <BaseLib/Result/result.hpp>
#include <BaseLib/Result/resultDSL.hpp>

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iomanip>

namespace {
    static const int MAX_CHANNELS = 16;

    // See page 237 of the SC-8850 English manual
    const std::array<unsigned int, 16> s_gsBlockToPartMapping{10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 12, 13, 14, 15, 16};

    std::uint16_t combine14BitControllerValue(babelwires::Byte msb, babelwires::Byte lsb) {
        return static_cast<std::uint16_t>((static_cast<std::uint16_t>(msb) << 7) | lsb);
    }
} // namespace

// ---------------------------------------------------------------------------
// SmfConsumer
// ---------------------------------------------------------------------------

smf::SmfConsumer::SmfConsumer(const babelwires::Context& context, babelwires::UserLogger& userLogger)
    : m_projectContext(context)
    , m_userLogger(userLogger)
    , m_standardPercussionSets(context) {

    m_result = std::make_unique<babelwires::ValueTreeRoot>(
        context.get<babelwires::TypeSystem>(),
        babelwires::FileTypeT<SmfSequence>::getType(context.get<babelwires::TypeSystem>()));
    m_result->setToDefault();
}

smf::SmfSequence::ConstInstance smf::SmfConsumer::getSmfSequenceConst() const {
    return babelwires::FileTypeT<SmfSequence>::ConstInstance(*m_result).getConts();
}

smf::SmfSequence::Instance smf::SmfConsumer::getSmfSequence() {
    return babelwires::FileTypeT<SmfSequence>::Instance(*m_result).getConts();
}

smf::MidiMetadata::Instance smf::SmfConsumer::getMidiMetadata() {
    return getSmfSequence().getMeta();
}

bw_music::Duration smf::SmfConsumer::ticksToDuration(std::uint64_t ticks) const {
    return bw_music::Duration(ticks, m_division * 4);
}

babelwires::Result smf::SmfConsumer::onSequenceStart(std::uint16_t numTracks, std::uint16_t format,
                                                     std::uint16_t division) {
    if (division & (1 << 15)) {
        return babelwires::Error() << "SMPTE format durations not supported";
    }
    if (format == 2) {
        return babelwires::Error() << "Standard MIDI File Format 2 files are not currently supported";
    }
    m_numTracks = numTracks;
    m_division = division;
    m_format = format;
    getMidiMetadata().getSpec().set(GMSpecType::Value::NONE);
    if (m_format == 1) {
        getSmfSequence().selectTag("SMF1");
    }
    return {};
}

std::unique_ptr<smf::SmfTrackEventConsumer> smf::SmfConsumer::onTrack(std::uint16_t trackIndex) {
    const bool hasMainMetadata = (m_format == 0) || (trackIndex == 0);
    return std::make_unique<TrackConsumer>(*this, trackIndex, hasMainMetadata);
}

babelwires::Result smf::SmfConsumer::readTempoEvent(int trackIndex, bw_music::Duration absoluteTime,
                                                    std::uint32_t tempoValue) {
    ASSIGN_OR_ERROR(const auto tempo, bw_music::Tempo::fromMicrosecondsPerQuaternote(tempoValue));

    addGlobalEvent(absoluteTime, bw_music::TempoEvent{0, tempo});

    // TODO: Always activate the ITempo field, since 120 bpm should be assumed if no other tempo event is present.
    if (absoluteTime == 0) {
        const double roundedBpm = tempo.getBpmRounded(2);
        getMidiMetadata().activateAndGetITempo().set(babelwires::Fixed::assertFromDouble(roundedBpm, 2));
    }
    return {};
}

void smf::SmfConsumer::addGlobalEvent(bw_music::Duration absoluteTime, bw_music::TrackEvent&& event) {
    assert(!m_hasGlobalEvents || (absoluteTime >= m_timeOfLastGlobalEvent));
    event.setTimeSinceLastEvent(absoluteTime - m_timeOfLastGlobalEvent);
    m_globalTrack.addEvent(std::move(event));
    m_timeOfLastGlobalEvent = absoluteTime;
    m_hasGlobalEvents = true;
}

void smf::SmfConsumer::setGMSpec(GMSpecType::Value gmSpec, bw_music::Duration absoluteTime) {
    const auto defaultInstrument =
        bw_music::BuiltInInstruments::getIdentifierFromValue(bw_music::BuiltInInstruments::Value::AcGrPi);
    for (unsigned int i = 0; i < MAX_CHANNELS; ++i) {
        ChannelState& channel = m_channelState[i];
        const bool defaultPercussion = i == 9;
        const babelwires::Byte bankMSB =
            (gmSpec == GMSpecType::Value::GM2) ? (defaultPercussion ? 120 : 121) :
            ((gmSpec == GMSpecType::Value::XG) && defaultPercussion) ? 127 : 0;
        channel.m_pendingBankMSB = channel.m_activeBankMSB = bankMSB;
        channel.m_pendingBankLSB = channel.m_activeBankLSB = 0;
        channel.m_program = 0;
        channel.m_gsPartMode = ((gmSpec == GMSpecType::Value::GS) && defaultPercussion) ? 1 : 0;
        channel.m_kitIfPercussion = m_standardPercussionSets.getDefaultPercussionSet(gmSpec, i);

        if (channel.m_lastMelodicSelection) {
            channel.m_instrumentTrackDuration = std::max(channel.m_instrumentTrackDuration, absoluteTime);
            if (!channel.m_kitIfPercussion && (*channel.m_lastMelodicSelection != defaultInstrument)) {
                addInstrumentEvent(i, absoluteTime, bw_music::SelectInstrumentEvent(0, defaultInstrument));
                channel.m_lastMelodicSelection = defaultInstrument;
            }
        }
    }
    getMidiMetadata().getSpec().set(gmSpec);
}

void smf::SmfConsumer::setBankMSB(unsigned int channelNumber, const babelwires::Byte msbValue) {
    m_channelState[channelNumber].m_pendingBankMSB = msbValue;
}

void smf::SmfConsumer::setBankLSB(unsigned int channelNumber, const babelwires::Byte lsbValue) {
    m_channelState[channelNumber].m_pendingBankLSB = lsbValue;
}

void smf::SmfConsumer::setProgram(unsigned int channelNumber, const babelwires::Byte value) {
    ChannelState& channel = m_channelState[channelNumber];
    channel.m_activeBankMSB = channel.m_pendingBankMSB;
    channel.m_activeBankLSB = channel.m_pendingBankLSB;
    channel.m_program = value;
    onChangeProgram(channelNumber);
}

void smf::SmfConsumer::setGsPartMode(unsigned int blockNumber, babelwires::Byte value) {
    // For now, assume the midi channels for each part are unchanged.
    // I'm indexing midi channels from 0.
    const unsigned int channelNumber = s_gsBlockToPartMapping[blockNumber] - 1;
    m_channelState[channelNumber].m_gsPartMode = value;
    onChangeProgram(channelNumber);
}

void smf::SmfConsumer::onChangeProgram(unsigned int channelNumber) {
    ChannelState& channel = m_channelState[channelNumber];
    const GMSpecType::Value gmSpec = getMidiMetadata().getSpec().get();
    if (gmSpec == GMSpecType::Value::GM) {
        channel.m_kitIfPercussion = m_standardPercussionSets.getDefaultPercussionSet(gmSpec, channelNumber);
    } else if (gmSpec == GMSpecType::Value::NONE) {
        channel.m_kitIfPercussion = nullptr;
    } else {
        assert(channel.m_activeBankMSB && channel.m_activeBankLSB);
        const StandardPercussionSets::ChannelSetupInfo setup{
            *channel.m_activeBankMSB, *channel.m_activeBankLSB, channel.m_program, channel.m_gsPartMode};
        channel.m_kitIfPercussion = m_standardPercussionSets.getPercussionSetFromChannelSetupInfo(gmSpec, setup);
    }
}

void smf::SmfConsumer::addInstrumentEvent(unsigned int channelNumber, bw_music::Duration absoluteTime,
                                           bw_music::TrackEvent&& event) {
    ChannelState& channel = m_channelState[channelNumber];
    assert(absoluteTime >= channel.m_timeOfLastInstrumentEvent);
    event.setTimeSinceLastEvent(absoluteTime - channel.m_timeOfLastInstrumentEvent);
    channel.m_instrumentTrack.addEvent(std::move(event));
    channel.m_timeOfLastInstrumentEvent = absoluteTime;
    channel.m_instrumentTrackDuration = std::max(channel.m_instrumentTrackDuration, absoluteTime);
    channel.m_hasInstrumentEvents = true;
}

void smf::SmfConsumer::interpretSysExForGMSpec(std::span<const std::uint8_t> data,
                                               bw_music::Duration absoluteTime) {
    if (data.empty()) {
        return;
    }
    const babelwires::Byte headerId = data[0];
    if (headerId == 0x7E) {
        // Universal SysEx
        if (data.size() < 4) {
            return;
        }
        const babelwires::Byte subId1 = data[2];
        const babelwires::Byte subId2 = data[3];
        if (subId1 == 0x09) {
            // General MIDI message
            if (subId2 == 0x01) {
                // General MIDI On
                setGMSpec(GMSpecType::Value::GM, absoluteTime);
                babelwires::logDebug() << "General MIDI On";
            } else if (subId2 == 0x02) {
                // General MIDI Off
                babelwires::logDebug() << "General MIDI Off";
            } else if (subId2 == 0x03) {
                // General MIDI 2 On
                setGMSpec(GMSpecType::Value::GM2, absoluteTime);
                babelwires::logDebug() << "General MIDI 2 On";
            } else {
                babelwires::logDebug() << "Ignoring unrecognized General MIDI SysEx message";
            }
            if ((data.size() > 4) && (data[4] != 0xF7)) {
                m_userLogger.logWarning() << "Improperly terminated General MIDI SysEx message";
            }
        }
    } else if (headerId == 0x41) {
        // Roland SysEx
        const unsigned int messageSize = data.size();
        if (messageSize < 3) {
            return;
        }
        if (data[messageSize - 1] != 0xF7) {
            m_userLogger.logWarning() << "Improperly terminated Roland SysEx message";
        }
        // Checksum
        babelwires::Byte checkSum = 0;
        for (unsigned int i = 4; i < messageSize - 2; ++i) {
            // This can overflow without problems.
            checkSum += data[i];
        }
        if (data[messageSize - 2] != ((0x80 - (checkSum % 0x80)) % 0x80)) {
            m_userLogger.logWarning() << "Ignoring Roland SysEx message with invalid checksum";
            return;
        }
        const auto matches = [&data](std::initializer_list<std::int16_t> message) {
            if (data.size() != message.size()) {
                return false;
            }
            int i = 0;
            for (const std::int16_t expected : message) {
                if ((expected != -1) && (data[i] != expected)) {
                    return false;
                }
                ++i;
            }
            return true;
        };
        if (matches({0x41, -1, 0x42, 0x12, 0x40, 0x00, 0x7F, 0x00, 0x41, 0xF7})) {
            setGMSpec(GMSpecType::Value::GS, absoluteTime);
            babelwires::logDebug() << "Roland GS Reset";
            return;
        }
        if (matches({0x41, -1, 0x42, 0x12, 0x40, -1, 0x15, -1, -1, 0xF7}) && ((data[5] & 0xf0) == 0x10)) {
            // Use for rhythm part.
            const babelwires::Byte blockNumber = data[5] & 0x0f;
            const babelwires::Byte value = data[7];
            if (value > 2) {
                m_userLogger.logWarning()
                    << "Ignoring Roland SysEx use for rhythm part message with out of range value";
            } else {
                setGsPartMode(blockNumber, value);
            }
            return;
        }
    } else if (headerId == 0x43) {
        // Yamaha SysEx
        if (data.size() == 8 && data[2] == 0x4C && data[3] == 0x00 && data[4] == 0x00 && data[5] == 0x7E &&
            data[6] == 0x00 && data[7] == 0xF7) {
            setGMSpec(GMSpecType::Value::XG, absoluteTime);
            babelwires::logDebug() << "Yamaha XG Reset";
            return;
        }
    }
}

babelwires::Result smf::SmfConsumer::buildOutputTracks() {
    if (m_format == 0) {
        // Format 0: a single multi-channel track, split per channel.
        auto tracks = getSmfSequence().getTrcks0();
        if (m_tracksForMidiTrack.empty()) {
            return {};
        }
        auto& sourceTrack = m_tracksForMidiTrack.begin()->second;
        for (auto& [channelNumber, track] : sourceTrack.m_channels) {
            tracks.activateAndGetTrack(channelNumber).set(std::move(track));
        }
        if (sourceTrack.m_other) {
            tracks.activateAndGetOther().set(std::move(*sourceTrack.m_other));
        }
        return {};
    } else {
        // Format 1.
        auto tracks = getSmfSequence().getTrcks1();
        DO_OR_ERROR(tracks.setSize(std::max(1u, static_cast<unsigned int>(m_tracksForMidiTrack.size()))));
        int i = 0;
        for (auto& entry : m_tracksForMidiTrack) {
            auto track = tracks.getEntry(i++);
            for (auto& [channelNumber, channelTrack] : entry.second.m_channels) {
                track.activateAndGetTrack(channelNumber).set(std::move(channelTrack));
            }
            if (entry.second.m_other) {
                track.activateAndGetOther().set(std::move(*entry.second.m_other));
            }
        }
        return {};
    }
}

babelwires::Result smf::SmfConsumer::finalize() {
    // Assemble the global track.
    if (m_hasGlobalEvents) {
        getSmfSequence().getGlobal().set(m_globalTrack.finishAndGetTrack());
    }
    auto instrumentState = getSmfSequence().getInstSt();
    for (unsigned int channelNumber = 0; channelNumber < MAX_CHANNELS; ++channelNumber) {
        ChannelState& channel = m_channelState[channelNumber];
        if (channel.m_hasInstrumentEvents) {
            instrumentState.activateAndGetTrack(channelNumber).set(
                channel.m_instrumentTrack.finishAndGetTrack(channel.m_instrumentTrackDuration));
        }
    }
    return buildOutputTracks();
}

// ---------------------------------------------------------------------------
// SmfConsumer::TrackConsumer
// ---------------------------------------------------------------------------

smf::SmfConsumer::TrackConsumer::TrackConsumer(SmfConsumer& owner, std::uint16_t trackIndex, bool hasMainMetadata)
    : m_owner(owner)
    , m_trackIndex(trackIndex)
    , m_hasMainMetadata(hasMainMetadata)
    , m_channelContentsState{} {}

smf::SmfConsumer::TrackConsumer::ChannelContentsState*
smf::SmfConsumer::TrackConsumer::getChannelContentsState(unsigned int channelNumber) {
    assert(0 <= channelNumber);
    assert(channelNumber < MAX_CHANNELS);
    auto& channel = m_channelContentsState[channelNumber];
    if (channel == nullptr) {
        channel = std::make_unique<ChannelContentsState>();
    }
    return channel.get();
}

bw_music::Duration smf::SmfConsumer::TrackConsumer::absoluteTime(TimeInfo timeInfo) const {
    return m_owner.ticksToDuration(timeInfo.m_ticksSinceTrackStart);
}

bool smf::SmfConsumer::TrackConsumer::addNoteOn(unsigned int channelNumber,
                                                bw_music::Duration absoluteTime, bw_music::Pitch pitch,
                                                bw_music::VelocityStorage velocity) {
    if (const bw_music::PercussionSetWithPitchMap* const percussionSet =
            m_owner.m_channelState[channelNumber].m_kitIfPercussion) {
        if (auto instrument = percussionSet->tryGetInstrumentFromPitch(pitch)) {
            return addEvent<bw_music::PercussionOnEvent>(channelNumber, absoluteTime, *instrument, velocity);
        }
        return false;
    } else {
        return addEvent<bw_music::NoteOnEvent>(channelNumber, absoluteTime, pitch, velocity);
    }
}

bool smf::SmfConsumer::TrackConsumer::addNoteOff(unsigned int channelNumber,
                                                 bw_music::Duration absoluteTime, bw_music::Pitch pitch,
                                                 bw_music::VelocityStorage velocity) {
    if (const bw_music::PercussionSetWithPitchMap* const percussionSet =
            m_owner.m_channelState[channelNumber].m_kitIfPercussion) {
        if (auto instrument = percussionSet->tryGetInstrumentFromPitch(pitch)) {
            return addEvent<bw_music::PercussionOffEvent>(channelNumber, absoluteTime, *instrument,
                                                          velocity);
        }
        return false;
    } else {
        return addEvent<bw_music::NoteOffEvent>(channelNumber, absoluteTime, pitch, velocity);
    }
}

void smf::SmfConsumer::TrackConsumer::recordChannelEvent(unsigned int channelNumber,
                                                         bw_music::Duration absoluteTime) {
    assert(channelNumber < MAX_CHANNELS);
    assert(absoluteTime >= m_timeOfLastEvent);
    // Ensure that the channel contents state always exists for this channel even if no content events
    // get stored.
    getChannelContentsState(channelNumber);
    m_timeOfLastEvent = absoluteTime;
}

bool smf::SmfConsumer::TrackConsumer::addEvent(unsigned int channelNumber, bw_music::Duration absoluteTime,
                                               bw_music::TrackEvent&& event) {
    recordChannelEvent(channelNumber, absoluteTime);
    if (event.tryAs<bw_music::InstrumentEvent>()) {
        m_owner.addInstrumentEvent(channelNumber, absoluteTime, std::move(event));
    } else {
        ChannelContentsState* channel = getChannelContentsState(channelNumber);
        event.setTimeSinceLastEvent(absoluteTime - channel->m_timeOfLastEvent);
        channel->m_track.addEvent(std::move(event));
        channel->m_timeOfLastEvent = absoluteTime;
    }
    return true;
}

void smf::SmfConsumer::TrackConsumer::addTextEvent(std::optional<std::uint8_t> channelPrefix,
                                                   bw_music::Duration absoluteTime, bw_music::TrackEvent&& event) {
    if (channelPrefix) {
        addEvent(*channelPrefix, absoluteTime, std::move(event));
        return;
    }

    assert(absoluteTime >= m_timeOfLastEvent);
    if (!m_otherContentsState) {
        m_otherContentsState = std::make_unique<ChannelContentsState>();
    }
    event.setTimeSinceLastEvent(absoluteTime - m_otherContentsState->m_timeOfLastEvent);
    m_otherContentsState->m_track.addEvent(std::move(event));
    m_otherContentsState->m_timeOfLastEvent = absoluteTime;
    m_timeOfLastEvent = absoluteTime;
}

void smf::SmfConsumer::TrackConsumer::setDurationsForAllChannels(bw_music::Duration duration) {
    for (int channelNumber = 0; channelNumber < MAX_CHANNELS; ++channelNumber) {
        if (m_channelContentsState[channelNumber] != nullptr) {
            m_channelContentsState[channelNumber]->m_trackDuration = std::max(m_channelContentsState[channelNumber]->m_trackDuration, duration);
            // This instrument track for the channel should have a duration as long as any track that has events for that channel.
            ChannelState& channel = m_owner.m_channelState[channelNumber];
            channel.m_instrumentTrackDuration = std::max(channel.m_instrumentTrackDuration, duration);
        }
    }
    if (m_otherContentsState) {
        m_otherContentsState->m_trackDuration = std::max(m_otherContentsState->m_trackDuration, duration);
    }
}

template <typename STORAGE>
babelwires::ResultT<std::optional<STORAGE>>
smf::SmfConsumer::ChannelState::ControllerState::updateWithNewValue(babelwires::Byte value, bool isLsb) {
    if (isLsb) {
        m_lsb = value;
        if (m_msb.has_value()) {
            ASSIGN_OR_ERROR(const STORAGE fineStorage,
                            STORAGE::template fromUnsigned<14>(combine14BitControllerValue(*m_msb, *m_lsb)));
            return std::optional<STORAGE>{fineStorage};
        } else {
            // We don't have a complete 14-bit value yet, so no event is returned.
            return std::optional<STORAGE>{};
        }
    } else {
        m_msb = value;
        if (m_lsb.has_value()) {
            ASSIGN_OR_ERROR(const STORAGE fineStorage,
                            STORAGE::template fromUnsigned<14>(combine14BitControllerValue(*m_msb, *m_lsb)));
            return std::optional<STORAGE>{fineStorage};
        } else {
            // Assume a coarse/legacy 7-bit event (so, for example, 0x7f gets treated the same as 0x3fff).
            // If a corresponding LSB event follows at the same time, this event will be subsumed by the subsequent
            // 14-bit event when both events are processed by the TrackBuilder.
            ASSIGN_OR_ERROR(const STORAGE coarseStorage, STORAGE::template fromUnsigned<7>(value));
            return std::optional<STORAGE>{coarseStorage};
        }
    }
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onNoteOn(TimeInfo timeInfo, std::uint8_t channel4, std::uint8_t pitch7,
                                          std::uint8_t velocity7) {
    ASSIGN_OR_ERROR(const bw_music::VelocityStorage velocity, bw_music::MinMaxValue16::fromUnsigned<7>(velocity7));
    if (addNoteOn(channel4, absoluteTime(timeInfo), pitch7, velocity)) {
        return EventHandlingResult::ResetTime;
    }
    return EventHandlingResult::AccumulateTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onNoteOff(TimeInfo timeInfo, std::uint8_t channel4, std::uint8_t pitch7,
                                           std::uint8_t velocity7) {
    ASSIGN_OR_ERROR(const bw_music::VelocityStorage velocity, bw_music::MinMaxValue16::fromUnsigned<7>(velocity7));
    if (addNoteOff(channel4, absoluteTime(timeInfo), pitch7, velocity)) {
        return EventHandlingResult::ResetTime;
    }
    return EventHandlingResult::AccumulateTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onPolyphonicAftertouch(TimeInfo timeInfo, std::uint8_t channel4, std::uint8_t pitch7,
                                                        std::uint8_t pressure7) {
    // TODO: Preserve aftertouch targeting notes on another MIDI track of the same channel.
    ASSIGN_OR_ERROR(const bw_music::ControllerStorage pressure,
                    bw_music::ControllerStorage::fromUnsigned<7>(pressure7));
    if (addEvent<bw_music::NotePressureEvent>(channel4, absoluteTime(timeInfo), pitch7, pressure)) {
        return EventHandlingResult::ResetTime;
    }
    return EventHandlingResult::AccumulateTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onChannelPressure(TimeInfo timeInfo, std::uint8_t channel4, std::uint8_t pressure7) {
    ASSIGN_OR_ERROR(const bw_music::ControllerStorage pressure,
                    bw_music::ControllerStorage::fromUnsigned<7>(pressure7));
    if (addEvent<bw_music::PressureEvent>(channel4, absoluteTime(timeInfo), pressure)) {
        return EventHandlingResult::ResetTime;
    }
    return EventHandlingResult::AccumulateTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onPitchBend(TimeInfo timeInfo, std::uint8_t channel4, std::uint16_t value14) {
    ASSIGN_OR_ERROR(bw_music::CentredControllerStorage pitchBend,
                    bw_music::CentredControllerStorage::fromUnsigned<14>(value14));
    if (addEvent<bw_music::PitchBendEvent>(channel4, absoluteTime(timeInfo), std::move(pitchBend))) {
        return EventHandlingResult::ResetTime;
    }
    return EventHandlingResult::AccumulateTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onControlChange(TimeInfo timeInfo, std::uint8_t channel4, std::uint8_t controller7,
                                                 std::uint8_t value7) {
    const bw_music::Duration time = absoluteTime(timeInfo);
    ChannelState& channelState = m_owner.m_channelState[channel4];

    switch (controller7) {
        case c_bankSelectMsbController:
            m_owner.setBankMSB(channel4, value7);
            return EventHandlingResult::AccumulateTime;
        case c_volumeMsbController: {
            ASSIGN_OR_ERROR(auto volume,
                            channelState.m_volume.updateWithNewValue<bw_music::ControllerStorage>(value7, false));
            return addEvent<bw_music::VolumeEvent>(channel4, time, *volume) ? EventHandlingResult::ResetTime
                                                                            : EventHandlingResult::AccumulateTime;
        }
        case c_volumeLsbController: {
            ASSIGN_OR_ERROR(auto volume,
                            channelState.m_volume.updateWithNewValue<bw_music::ControllerStorage>(value7, true));
            if (!volume.has_value()) {
                recordChannelEvent(channel4, time);
                return EventHandlingResult::AccumulateTime;
            }
            return addEvent<bw_music::VolumeEvent>(channel4, time, *volume) ? EventHandlingResult::ResetTime
                                                                            : EventHandlingResult::AccumulateTime;
        }
        case c_panMsbController: {
            ASSIGN_OR_ERROR(auto pan,
                            channelState.m_pan.updateWithNewValue<bw_music::CentredControllerStorage>(value7, false));
            return addEvent<bw_music::PanEvent>(channel4, time, *pan) ? EventHandlingResult::ResetTime
                                                                      : EventHandlingResult::AccumulateTime;
        }
        case c_panLsbController: {
            ASSIGN_OR_ERROR(auto pan,
                            channelState.m_pan.updateWithNewValue<bw_music::CentredControllerStorage>(value7, true));
            if (!pan.has_value()) {
                recordChannelEvent(channel4, time);
                return EventHandlingResult::AccumulateTime;
            }
            return addEvent<bw_music::PanEvent>(channel4, time, *pan) ? EventHandlingResult::ResetTime
                                                                      : EventHandlingResult::AccumulateTime;
        }
        case c_expressionMsbController: {
            ASSIGN_OR_ERROR(auto expression,
                            channelState.m_expression.updateWithNewValue<bw_music::ControllerStorage>(value7, false));
            return addEvent<bw_music::ExpressionEvent>(channel4, time, *expression) ? EventHandlingResult::ResetTime
                                                                                    : EventHandlingResult::AccumulateTime;
        }
        case c_expressionLsbController: {
            ASSIGN_OR_ERROR(auto expression,
                            channelState.m_expression.updateWithNewValue<bw_music::ControllerStorage>(value7, true));
            if (!expression.has_value()) {
                recordChannelEvent(channel4, time);
                return EventHandlingResult::AccumulateTime;
            }
            return addEvent<bw_music::ExpressionEvent>(channel4, time, *expression) ? EventHandlingResult::ResetTime
                                                                                    : EventHandlingResult::AccumulateTime;
        }
        case c_bankSelectLsbController:
            m_owner.setBankLSB(channel4, value7);
            return EventHandlingResult::AccumulateTime;
        case c_sustainController: {
            ASSIGN_OR_ERROR(const bw_music::ControllerStorage sustain,
                            bw_music::ControllerStorage::fromUnsigned<7>(value7));
            return addEvent<bw_music::SustainEvent>(channel4, time, sustain) ? EventHandlingResult::ResetTime
                                                                             : EventHandlingResult::AccumulateTime;
        }
        default:
            return EventHandlingResult::AccumulateTime;
    }
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onProgramChange(TimeInfo timeInfo, std::uint8_t channel4, std::uint8_t program7) {
    m_owner.setProgram(channel4, program7);
    ChannelState& channel = m_owner.m_channelState[channel4];
    if (channel.m_kitIfPercussion) {
        return EventHandlingResult::AccumulateTime;
    }

    const auto spec = m_owner.getMidiMetadata().getSpec().get();
    std::optional<babelwires::ShortId> instrument;
    if (channel.m_activeBankMSB && channel.m_activeBankLSB) {
        instrument = getInstrumentFromMidiAddress(spec, {*channel.m_activeBankMSB, *channel.m_activeBankLSB, program7});
    }
    if (instrument) {
        addEvent<bw_music::SelectInstrumentEvent>(channel4, absoluteTime(timeInfo), *instrument);
    } else {
        auto warning = m_owner.m_userLogger.logWarning();
        warning << "Unknown MIDI instrument on channel " << static_cast<unsigned int>(channel4)
                << " (spec " << GMSpecType::getIdentifierFromValue(spec) << ", bank MSB ";
        if (channel.m_activeBankMSB) {
            warning << static_cast<unsigned int>(*channel.m_activeBankMSB);
        } else {
            warning << "unknown";
        }
        warning << ", bank LSB ";
        if (channel.m_activeBankLSB) {
            warning << static_cast<unsigned int>(*channel.m_activeBankLSB);
        } else {
            warning << "unknown";
        }
        warning << ", program " << static_cast<unsigned int>(program7) << ")";
        UnknownMidiInstrumentEvent event(0, channel4, spec, program7, channel.m_activeBankMSB,
                                         channel.m_activeBankLSB);
        instrument = event.getInstrument();
        addEvent(channel4, absoluteTime(timeInfo), std::move(event));
    }
    channel.m_lastMelodicSelection = *instrument;
    return EventHandlingResult::ResetTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onTempoEvent(TimeInfo timeInfo, std::optional<std::uint8_t>,
                                               std::uint32_t tempoValue24) {
    DO_OR_ERROR(
        m_owner.readTempoEvent(m_trackIndex, m_owner.ticksToDuration(timeInfo.m_ticksSinceTrackStart), tempoValue24));
    return EventHandlingResult::ResetTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onTimeSignature(TimeInfo timeInfo, std::optional<std::uint8_t>,
                                                 std::uint8_t numerator,
                                                 std::uint8_t denominatorPower,
                                                 std::uint8_t midiClocksPerMetronomeClick,
                                                 std::uint8_t num32ndNotesPerMidiQuarterNote) {
    if ((numerator == 0) || (num32ndNotesPerMidiQuarterNote == 0)) {
        m_owner.m_userLogger.logWarning() << "Ignoring time signature in track " << m_trackIndex
                                          << " with zero numerator or 32nd notes per MIDI quarter (numerator "
                                          << static_cast<unsigned int>(numerator) << ", 32nd notes "
                                          << static_cast<unsigned int>(num32ndNotesPerMidiQuarterNote) << ")";
        return EventHandlingResult::AccumulateTime;
    }
    if (denominatorPower > bw_music::TimeSignature::c_maxDenominatorPower) {
        m_owner.m_userLogger.logWarning() << "Ignoring time signature in track " << m_trackIndex
                                          << " with unsupported denominator power "
                                          << static_cast<unsigned int>(denominatorPower);
        return EventHandlingResult::AccumulateTime;
    }

    const bw_music::Duration time = absoluteTime(timeInfo);
    m_owner.addGlobalEvent(time, bw_music::TimeSignatureEvent{0, {numerator, denominatorPower}});

    const babelwires::Rational notationRate(num32ndNotesPerMidiQuarterNote, 8);
    if (notationRate != m_owner.m_notationRate) {
        m_owner.addGlobalEvent(time, bw_music::NotationRateEvent{0, notationRate});
        m_owner.m_notationRate = notationRate;
    }

    if (midiClocksPerMetronomeClick > 0) {
        const bw_music::Duration metronomeInterval(midiClocksPerMetronomeClick, 96);
        if (metronomeInterval != m_owner.m_metronomeInterval) {
            m_owner.addGlobalEvent(time, bw_music::MetronomeIntervalEvent{0, metronomeInterval});
            m_owner.m_metronomeInterval = metronomeInterval;
        }
    } else {
        m_owner.m_userLogger.logWarning() << "Ignoring zero metronome clocks per click in track " << m_trackIndex;
    }
    return EventHandlingResult::ResetTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onKeySignature(TimeInfo timeInfo, std::optional<std::uint8_t>,
                                                std::uint8_t numSharpsOrFlats,
                                                KeySignatureMode mode) {
    const int accidentals = (numSharpsOrFlats < 0x80) ? numSharpsOrFlats : static_cast<int>(numSharpsOrFlats) - 256;
    if ((accidentals < -7) || (accidentals > 7)) {
        m_owner.m_userLogger.logWarning() << "Ignoring key signature in track " << m_trackIndex
                                          << " with invalid accidental count " << accidentals;
        return EventHandlingResult::AccumulateTime;
    }

    bw_music::KeySignature key;
    key.m_accidentals = c_keySignatureAccidentals[accidentals + 7];
    switch (mode) {
        case KeySignatureMode::Major: key.m_mode = bw_music::KeySignatureModeEnum::Value::Major; break;
        case KeySignatureMode::Minor: key.m_mode = bw_music::KeySignatureModeEnum::Value::Minor; break;
        default:
            m_owner.m_userLogger.logWarning() << "Ignoring key signature in track " << m_trackIndex
                                              << " with invalid mode";
            return EventHandlingResult::AccumulateTime;
    }
    m_owner.addGlobalEvent(absoluteTime(timeInfo), bw_music::KeySignatureEvent{0, key});
    return EventHandlingResult::ResetTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onTextEvent(TimeInfo timeInfo, std::optional<std::uint8_t> channelPrefix,
                                            std::span<const std::uint8_t> text) {
    const std::string bytes(text.begin(), text.end());
    addTextEvent(channelPrefix, absoluteTime(timeInfo),
                 bw_music::GenericTextEvent(0, babelwires::Text::tryFromPrintableAscii(bytes)));
    return EventHandlingResult::ResetTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onLyric(TimeInfo timeInfo, std::optional<std::uint8_t> channelPrefix,
                                        std::span<const std::uint8_t> lyric) {
    const std::string bytes(lyric.begin(), lyric.end());
    addTextEvent(channelPrefix, absoluteTime(timeInfo),
                 bw_music::LyricEvent(0, babelwires::Text::tryFromPrintableAscii(bytes)));
    return EventHandlingResult::ResetTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onCopyright(TimeInfo timeInfo, std::optional<std::uint8_t>,
                                             std::span<const std::uint8_t> copyright) {
    if (m_hasMainMetadata) {
        std::string text(copyright.begin(), copyright.end());
        m_owner.getMidiMetadata().activateAndGetCopyR().set(babelwires::Text::tryFromPrintableAscii(text));
    }
    return EventHandlingResult::AccumulateTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onSequenceOrTrackName(TimeInfo timeInfo, std::optional<std::uint8_t>,
                                                       std::span<const std::uint8_t> name) {
    if (m_hasMainMetadata) {
        std::string text(name.begin(), name.end());
        m_owner.getMidiMetadata().activateAndGetName().set(babelwires::Text::tryFromPrintableAscii(text));
    }
    return EventHandlingResult::AccumulateTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onSysExEvent(TimeInfo timeInfo, std::optional<std::uint8_t>,
                                               std::span<const std::uint8_t> data) {
    m_owner.interpretSysExForGMSpec(data, absoluteTime(timeInfo));
    return EventHandlingResult::AccumulateTime;
}

babelwires::ResultT<smf::SmfTrackEventConsumer::EventHandlingResult>
smf::SmfConsumer::TrackConsumer::onEndOfTrack(TimeInfo timeInfo, std::optional<std::uint8_t>) {
    setDurationsForAllChannels(absoluteTime(timeInfo));
    finalizeTrack();
    return EventHandlingResult::AccumulateTime;
}

void smf::SmfConsumer::TrackConsumer::finalizeTrack() {
    if (m_finalized) {
        return;
    }
    m_finalized = true;
    setDurationsForAllChannels(m_timeOfLastEvent);

    TracksForMidiTrack tracks;
    for (unsigned int channelNumber = 0; channelNumber < MAX_CHANNELS; ++channelNumber) {
        if (m_channelContentsState[channelNumber] != nullptr) {
            ChannelContentsState& info = *m_channelContentsState[channelNumber];
            bw_music::Track track;
            if (m_owner.m_format == 0 && info.m_trackDuration > 0) {
                // Format 0: all channels share the MIDI track's duration. m_trackDuration is only
                // set if an end-of-track event was reached; a track which ended early (or which the
                // consumer finished early) leaves it 0, in which case we use the event duration.
                track = info.m_track.finishAndGetTrack(info.m_trackDuration);
            } else {
                track = info.m_track.finishAndGetTrack();
            }
            tracks.m_channels.emplace_back(channelNumber, std::move(track));
        }
    }

    if (m_otherContentsState) {
        tracks.m_other = m_otherContentsState->m_track.finishAndGetTrack(
            m_otherContentsState->m_trackDuration);
    }

    m_owner.m_tracksForMidiTrack.emplace(m_trackIndex, std::move(tracks));
}

smf::SmfConsumer::TrackConsumer::~TrackConsumer() {
    // Finalization normally happens in onEndOfTrack. This is clean-up for tracks which
    // ended without an end-of-track event (i.e. the consumer signalled Done, or parsing
    // of a later track failed).
    finalizeTrack();
}

// ---------------------------------------------------------------------------
// Entry point
// ---------------------------------------------------------------------------

babelwires::ResultT<std::unique_ptr<babelwires::ValueTreeRoot>>
smf::parseSmfSequence(babelwires::DataSource& dataSource, const babelwires::Context& context,
                      babelwires::UserLogger& userLogger) {
    SmfConsumer consumer(context, userLogger);
    SmfByteParser parser(dataSource, consumer, userLogger);
    DO_OR_ERROR(parser.parse());
    DO_OR_ERROR(consumer.finalize());
    return consumer.getResult();
}

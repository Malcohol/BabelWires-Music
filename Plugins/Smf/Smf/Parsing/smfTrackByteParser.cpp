/**
 * A steppable byte-level parser for Standard MIDI Files, which fires callbacks on a SequenceEventConsumer.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <Smf/Parsing/smfTrackByteParser.hpp>

#include <Smf/Parsing/smfEventConsumer.hpp>

#include <BaseLib/Result/resultDSL.hpp>

#include <cassert>
#include <iomanip>
#include <utility>

smf::SmfTrackByteParser::SmfTrackByteParser(babelwires::DataSource& dataSource, SmfTrackEventConsumer& consumer,
                                            std::uint32_t trackLength, std::uint16_t trackIndex,
                                            babelwires::UserAdvisoryLogger& log)
    : SmfByteReader(dataSource)
    , m_consumer(consumer)
    , m_log(log)
    , m_trackLength(trackLength)
    , m_trackDataStart(dataSource.getAbsolutePosition())
    , m_trackIndex(trackIndex) {}

babelwires::Result smf::SmfTrackByteParser::readMessageBytes(std::uint32_t length) {
    m_messageBuffer.resize(length);
    for (std::uint32_t i = 0; i < length; ++i) {
        ASSIGN_OR_ERROR(m_messageBuffer[i], getNext());
    }
    return {};
}

template <typename STREAMLIKE>
babelwires::Result smf::SmfTrackByteParser::logMessageBytes(STREAMLIKE log, std::uint32_t length) {
    DO_OR_ERROR(readMessageBytes(length));
    if (length > 0) {
        log << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(m_messageBuffer[0]);
        for (std::uint32_t i = 1; i < length; ++i) {
            log << ", " << std::setfill('0') << std::setw(2) << static_cast<int>(m_messageBuffer[i]);
        }
    }
    return {};
}

template <typename... ARGS, typename... CALL_ARGS>
babelwires::Result smf::SmfTrackByteParser::fireCallback(
    std::uint64_t delta, babelwires::ResultT<EventHandlingResult> (SmfTrackEventConsumer::*callback)(TimeInfo, ARGS...),
    CALL_ARGS&&... args) {
    m_ticksSinceLastHandledEvent += delta;
    m_ticksSinceTrackStart += delta;

    const TimeInfo timeInfo{m_ticksSinceLastHandledEvent, m_ticksSinceTrackStart};
    ASSIGN_OR_ERROR(const EventHandlingResult result,
                    (m_consumer.*callback)(timeInfo, std::forward<CALL_ARGS>(args)...));
    return handleCallbackResult(result);
}

babelwires::Result smf::SmfTrackByteParser::handleCallbackResult(EventHandlingResult result) {
    switch (result) {
        case EventHandlingResult::ResetTime:
            m_ticksSinceLastHandledEvent = 0;
            break;
        case EventHandlingResult::Done:
            m_state = State::Done;
            break;
        case EventHandlingResult::AccumulateTime:
            break;
    }
    return {};
}

babelwires::ResultT<std::uint64_t> smf::SmfTrackByteParser::getTicksOfNextEvent() {
    assert(m_state == State::Ready);
    // Delta-times are variable length quantities, which are at most 4 bytes long.
    ASSIGN_OR_ERROR(const int numBytesBuffered, m_dataSource.setRewindPoint(4));
    if (numBytesBuffered == 0) {
        return babelwires::Error() << "Read all of track " << m_trackIndex
                                   << " without finding an end-of-track event";
    }
    auto deltaResult = readVariableLengthQuantity();
    m_dataSource.rewind();
    ASSIGN_OR_ERROR(const std::uint32_t delta, std::move(deltaResult));
    return m_ticksSinceTrackStart + delta;
}

babelwires::Result smf::SmfTrackByteParser::parseNextEvent() {
    assert(m_state == State::Ready);
    if ((m_dataSource.getAbsolutePosition() - m_trackDataStart) >= static_cast<int>(m_trackLength)) {
        return babelwires::Error() << "Read all of track " << m_trackIndex
                                   << " without finding an end-of-track event";
    }

    // Read the delta time.
    ASSIGN_OR_ERROR(const std::uint32_t delta, readVariableLengthQuantity());

    // Peek in case running status should be used.
    ASSIGN_OR_ERROR(babelwires::Byte statusByte, peekNext());
    if ((statusByte & 0x80) || (m_lastStatusByte == 0)) {
        // A new status byte, so consume it.
        DO_OR_ERROR(getNext());

        // Buffer stores the status when a Voice Category Status (ie, 0x80 to 0xEF) is received.
        // Buffer is cleared when a System Common Category Status (ie, 0xF0 to 0xF7) is received.
        // Nothing is done to the buffer when a RealTime Category message is received.
        if ((statusByte >= 0x80) && (statusByte <= 0xEF)) {
            // Voice category status
            m_lastStatusByte = statusByte;
        } else if ((statusByte >= 0xF0) && (statusByte <= 0xF7)) {
            // System common category status
            m_lastStatusByte = 0;
        }
    } else {
        // Running status.
        statusByte = m_lastStatusByte;
    }

    const babelwires::Byte statusHi = statusByte >> 4;
    const babelwires::Byte statusLo = statusByte & 0xf;

    if (statusHi == 0b1111) {
        return parseSystemMessage(statusLo, delta);
    } else {
        return parseChannelMessage(statusHi, statusLo, delta);
    }
}

babelwires::Result smf::SmfTrackByteParser::parseChannelMessage(babelwires::Byte statusHi, babelwires::Byte statusLo,
                                                                std::uint64_t delta) {
    m_channelPrefix.reset();
    switch (statusHi) {
        case 0b1000: // Note off.
        {
            ASSIGN_OR_ERROR(const std::uint8_t pitch, readU7());
            ASSIGN_OR_ERROR(const std::uint8_t velocity, readU7());
            return fireCallback(delta, &SmfTrackEventConsumer::onNoteOff, statusLo, pitch, velocity);
        }
        case 0b1001: // Note on.
        {
            ASSIGN_OR_ERROR(const std::uint8_t pitch, readU7());
            ASSIGN_OR_ERROR(const std::uint8_t velocity, readU7());
            if (velocity != 0) {
                return fireCallback(delta, &SmfTrackEventConsumer::onNoteOn, statusLo, pitch, velocity);
            } else {
                // A note-on with velocity 0 is defined as a note-off.
                return fireCallback(delta, &SmfTrackEventConsumer::onNoteOff, statusLo, pitch, velocity);
            }
        }
        case 0b1010: // Polyphonic key pressure (aftertouch).
        {
            ASSIGN_OR_ERROR(const std::uint8_t pitch, readU7());
            ASSIGN_OR_ERROR(const std::uint8_t pressure, readU7());
            return fireCallback(delta, &SmfTrackEventConsumer::onPolyphonicAftertouch, statusLo, pitch, pressure);
        }
        case 0b1011: // Control change.
        {
            ASSIGN_OR_ERROR(const std::uint8_t controller, readU7());
            ASSIGN_OR_ERROR(const std::uint8_t value, readU7());
            if (controller >= 120) {
                // Channel mode message.
                SmfTrackEventConsumer::ChannelMode mode;
                switch (controller) {
                    case 120: mode = SmfTrackEventConsumer::ChannelMode::AllSoundOff; break;
                    case 121: mode = SmfTrackEventConsumer::ChannelMode::ResetAllControllers; break;
                    case 122: mode = SmfTrackEventConsumer::ChannelMode::LocalControl; break;
                    case 123: mode = SmfTrackEventConsumer::ChannelMode::AllNotesOff; break;
                    case 124: mode = SmfTrackEventConsumer::ChannelMode::OmniOff; break;
                    case 125: mode = SmfTrackEventConsumer::ChannelMode::OmniOn; break;
                    case 126: mode = SmfTrackEventConsumer::ChannelMode::Mono; break;
                    case 127: mode = SmfTrackEventConsumer::ChannelMode::Poly; break;
                    default: assert(false && "Unexpected channel mode controller"); return {};
                }
                return fireCallback(delta, &SmfTrackEventConsumer::onChannelMode, statusLo, mode, value);
            } else {
                return fireCallback(delta, &SmfTrackEventConsumer::onControlChange, statusLo, controller, value);
            }
        }
        case 0b1100: // Program change.
        {
            ASSIGN_OR_ERROR(const std::uint8_t program, readU7());
            return fireCallback(delta, &SmfTrackEventConsumer::onProgramChange, statusLo, program);
        }
        case 0b1101: // Channel pressure.
        {
            ASSIGN_OR_ERROR(const std::uint8_t pressure, readU7());
            return fireCallback(delta, &SmfTrackEventConsumer::onChannelPressure, statusLo, pressure);
        }
        case 0b1110: // Pitch wheel.
        {
            ASSIGN_OR_ERROR(const std::uint16_t value14, readU14());
            return fireCallback(delta, &SmfTrackEventConsumer::onPitchBend, statusLo, value14);
        }
        default: {
            return babelwires::Error() << "Unrecognized MIDI message with status hi-nibble "
                                       << static_cast<int>(statusHi);
        }
    }
}

babelwires::Result smf::SmfTrackByteParser::parseSystemMessage(babelwires::Byte statusLo, std::uint64_t delta) {
    if (statusLo == 0x00) {
        // SysEx event (0xF0).
        ASSIGN_OR_ERROR(const std::uint32_t length, readVariableLengthQuantity());
        if (length < 1) {
            return babelwires::Error() << "SysEx event in track " << m_trackIndex << " has invalid length";
        }
        DO_OR_ERROR(readMessageBytes(length));
        m_sysExInProgress = m_messageBuffer.back() != 0xf7;
        return fireCallback(delta, &SmfTrackEventConsumer::onSysExEvent,
                            m_channelPrefix,
                            std::span<const std::uint8_t>(m_messageBuffer.data(), m_messageBuffer.size()));
    } else if (statusLo == 0x07) {
        ASSIGN_OR_ERROR(const std::uint32_t length, readVariableLengthQuantity());
        DO_OR_ERROR(readMessageBytes(length));
        const auto callback = m_sysExInProgress ? &SmfTrackEventConsumer::onSysExContinuationEvent
                                                : &SmfTrackEventConsumer::onEscapeEvent;
        if (m_sysExInProgress && !m_messageBuffer.empty() && m_messageBuffer.back() == 0xf7) {
            m_sysExInProgress = false;
        }
        return fireCallback(delta, callback, m_channelPrefix,
                            std::span<const std::uint8_t>(m_messageBuffer.data(), m_messageBuffer.size()));
    } else if ((statusLo >= 0x01 && statusLo <= 0x03) || statusLo == 0x06) {
        if (statusLo != 0x06) {
            DO_OR_ERROR(readU7());
        }
        if (statusLo == 0x02) {
            DO_OR_ERROR(readU7());
        }
        // The SMF specification explicitly says these are not legal (although they may be
        // carried inside F7 escape messages).
        m_log.logWarning() << "Skipping non-standard MIDI system common event 0x" << std::hex
                           << static_cast<int>(0xF0 | statusLo) << " in track " << std::dec << m_trackIndex;
        m_ticksSinceLastHandledEvent += delta;
        m_ticksSinceTrackStart += delta;
        return {};
    } else if (statusLo == 0x0f) {
        // Meta-event (0xFF).
        return parseMetaEvent(delta);
    } else {
        return babelwires::Error() << "Unrecognized MIDI message with status byte "
                                   << static_cast<int>(0xF0 | statusLo) << " in track " << m_trackIndex;
    }
}

babelwires::Result smf::SmfTrackByteParser::parseMetaEvent(std::uint64_t delta) {
    ASSIGN_OR_ERROR(const babelwires::Byte type, getNext());
    ASSIGN_OR_ERROR(const std::uint32_t length, readVariableLengthQuantity());

    switch (type) {
        case 0x00: // Sequence number
        {
            if (length != 2) {
                return babelwires::Error() << "Sequence number meta-event in track " << m_trackIndex
                                           << " has incorrect length " << length;
            }
            ASSIGN_OR_ERROR(const std::uint16_t seqNum, readU16());
            return fireCallback(delta, &SmfTrackEventConsumer::onSequenceNumber, m_channelPrefix, seqNum);
        }
        case 0x01: // Text event
        case 0x02: // Copyright
        case 0x03: // Sequence or track name
        case 0x04: // Instrument name
        case 0x05: // Lyric
        case 0x06: // Marker
        case 0x07: // Cue point
        case 0x08: // Program name
        case 0x09: // Device name
        {
            DO_OR_ERROR(readMessageBytes(length));
            const std::span<const std::uint8_t> text(m_messageBuffer.data(), m_messageBuffer.size());
            switch (type) {
                case 0x01:
                    return fireCallback(delta, &SmfTrackEventConsumer::onTextEvent, m_channelPrefix, text);
                case 0x02:
                    return fireCallback(delta, &SmfTrackEventConsumer::onCopyright, m_channelPrefix, text);
                case 0x03:
                    return fireCallback(delta, &SmfTrackEventConsumer::onSequenceOrTrackName, m_channelPrefix, text);
                case 0x04:
                    return fireCallback(delta, &SmfTrackEventConsumer::onInstrumentName, m_channelPrefix, text);
                case 0x05:
                    return fireCallback(delta, &SmfTrackEventConsumer::onLyric, m_channelPrefix, text);
                case 0x06:
                    return fireCallback(delta, &SmfTrackEventConsumer::onMarker, m_channelPrefix, text);
                case 0x07:
                    return fireCallback(delta, &SmfTrackEventConsumer::onCuePoint, m_channelPrefix, text);
                case 0x08:
                    return fireCallback(delta, &SmfTrackEventConsumer::onProgramName, m_channelPrefix, text);
                case 0x09:
                    return fireCallback(delta, &SmfTrackEventConsumer::onDeviceName, m_channelPrefix, text);
                default:
                    assert(false && "Unexpected text meta-event type");
                    return {};
            }
        }
        case 0x20: // Channel prefix
        {
            if (length != 1) {
                return babelwires::Error() << "Channel prefix meta-event in track " << m_trackIndex
                                           << " has incorrect length " << length;
            }
            ASSIGN_OR_ERROR(const std::uint8_t channel, readU7());
            if (channel > 15) {
                return babelwires::Error() << "Channel prefix meta-event in track " << m_trackIndex
                                           << " has invalid channel " << static_cast<int>(channel);
            }
            m_channelPrefix = channel;
            return fireCallback(delta, &SmfTrackEventConsumer::onChannelPrefix, channel);
        }
        case 0x21: // MIDI port
        {
            if (length != 1) {
                return babelwires::Error() << "MIDI port meta-event in track " << m_trackIndex
                                           << " has incorrect length " << length;
            }
            ASSIGN_OR_ERROR(const std::uint8_t port, readU7());
            return fireCallback(delta, &SmfTrackEventConsumer::onMidiPort, m_channelPrefix, port);
        }
        case 0x2F: // End of track.
        {
            if ((m_dataSource.getAbsolutePosition() - m_trackDataStart) != static_cast<int>(m_trackLength)) {
                return babelwires::Error() << "MIDI track " << m_trackIndex << " had an unexpected end-of-track event";
            }
            if (length != 0) {
                return babelwires::Error() << "End of Track meta-event in track " << m_trackIndex
                                           << " has incorrect length " << length;
            }
            // Fire the callback, then mark as done.
            DO_OR_ERROR(fireCallback(delta, &SmfTrackEventConsumer::onEndOfTrack, m_channelPrefix));
            m_state = State::Done;
            return {};
        }
        case 0x51: // Set tempo
        {
            if (length != 3) {
                return babelwires::Error() << "Tempo meta-event in track " << m_trackIndex << " has incorrect length "
                                           << length;
            }
            ASSIGN_OR_ERROR(const std::uint32_t tempoValue, readU24());
            return fireCallback(delta, &SmfTrackEventConsumer::onTempoEvent, m_channelPrefix, tempoValue);
        }
        case 0x54: // SMPTE offset
        {
            if (length != 5) {
                return babelwires::Error() << "SMPTE Offset meta-event in track " << m_trackIndex
                                           << " has incorrect length " << length;
            }
            ASSIGN_OR_ERROR(const babelwires::Byte hr, getNext());
            ASSIGN_OR_ERROR(const babelwires::Byte mn, getNext());
            ASSIGN_OR_ERROR(const babelwires::Byte se, getNext());
            ASSIGN_OR_ERROR(const babelwires::Byte fr, getNext());
            ASSIGN_OR_ERROR(const babelwires::Byte ff, getNext());

            SmfTrackEventConsumer::SmpteFrameRate frameRate;
            switch (hr >> 5) {
                case 0: frameRate = SmfTrackEventConsumer::SmpteFrameRate::Fps24; break;
                case 1: frameRate = SmfTrackEventConsumer::SmpteFrameRate::Fps25; break;
                case 2: frameRate = SmfTrackEventConsumer::SmpteFrameRate::Fps29Drop; break;
                case 3: frameRate = SmfTrackEventConsumer::SmpteFrameRate::Fps30; break;
                default: assert(false && "Unexpected SMPTE frame rate"); return {};
            }
            const SmfTrackEventConsumer::SmpteOffset smpteOffset{frameRate, static_cast<std::uint8_t>(hr & 0x1f),
                                                              mn, se, fr, ff};
            return fireCallback(delta, &SmfTrackEventConsumer::onSmpteOffset, m_channelPrefix, smpteOffset);
        }
        case 0x58: // Time signature
        {
            if (length != 4) {
                return babelwires::Error() << "Time Signature meta-event in track " << m_trackIndex
                                           << " has incorrect length " << length;
            }
            ASSIGN_OR_ERROR(const babelwires::Byte nn, getNext());
            ASSIGN_OR_ERROR(const babelwires::Byte dd, getNext());
            ASSIGN_OR_ERROR(const babelwires::Byte cc, getNext());
            ASSIGN_OR_ERROR(const babelwires::Byte bb, getNext());
            return fireCallback(delta, &SmfTrackEventConsumer::onTimeSignature, m_channelPrefix, nn, dd, cc, bb);
        }
        case 0x59: // Key signature
        {
            if (length != 2) {
                return babelwires::Error() << "Key Signature meta-event in track " << m_trackIndex
                                           << " has incorrect length " << length;
            }
            ASSIGN_OR_ERROR(const babelwires::Byte sf, getNext());
            ASSIGN_OR_ERROR(const babelwires::Byte mi, getNext());
            if (mi > 1) {
                return babelwires::Error() << "Key Signature meta-event in track " << m_trackIndex
                                           << " has invalid mode " << static_cast<int>(mi);
            }
            const auto mode = (mi == 0) ? SmfTrackEventConsumer::KeySignatureMode::Major
                                        : SmfTrackEventConsumer::KeySignatureMode::Minor;
            return fireCallback(delta, &SmfTrackEventConsumer::onKeySignature, m_channelPrefix, sf, mode);
        }
        case 0x7F: // Sequencer specific event
        {
            DO_OR_ERROR(readMessageBytes(length));
            return fireCallback(delta, &SmfTrackEventConsumer::onSequencerSpecificEvent,
                                m_channelPrefix,
                                std::span<const std::uint8_t>(m_messageBuffer.data(), m_messageBuffer.size()));
        }
        default: // Unknown meta-event type
        {
            // This event can be parsed, but it is outside the spec and has no callback.
            // Log a warning and skip it.
            DO_OR_ERROR(logMessageBytes(m_log.logWarning()
                                            << "Skipping unknown meta-event of type " << std::hex
                                            << static_cast<int>(type) << " in track " << m_trackIndex << ": ",
                                        length));
            // Accumulate the delta time since no event was delivered.
            m_ticksSinceLastHandledEvent += delta;
            m_ticksSinceTrackStart += delta;
            return {};
        }
    }
}

#include <gtest/gtest.h>

#include <Smf/Parsing/smfTrackByteParser.hpp>
#include <Smf/libRegistration.hpp>
#include <Smf/smfParser.hpp>

#include <MusicLib/Types/Track/TrackEvents/keySignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/metronomeIntervalEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/notationRateEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/textEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/timeSignatureEvent.hpp>
#include <MusicLib/libRegistration.hpp>

#include <BaseLib/IO/bufferDataSource.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <array>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace {
    using Consumer = smf::SmfTrackEventConsumer;

    Consumer::TimeInfo at(std::uint64_t ticks) {
        // Assumes that time since last event not used.
        return {0, ticks};
    }
} // namespace

TEST(SmfParserTest, textAndLyricsFollowChannelPrefixAndSourceTrack) {
    for (const std::uint16_t format : {0, 1}) {
        testUtils::TestEnvironment env;
        bw_music::registerLib(env.m_projectContext);
        ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
        smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
        ASSERT_TRUE(consumer.onSequenceStart((format == 0 ? 1 : 2), format, 96));
        if (format == 1) {
            auto emptyTrack = consumer.onTrack(0);
            ASSERT_TRUE(emptyTrack->onEndOfTrack(at(12), std::nullopt));
        }

        auto track = consumer.onTrack(format == 0 ? 0 : 1);
        const std::array<std::uint8_t, 3> lossy{'A', '\n', 0xff};
        const std::array<std::uint8_t, 2> lyric{'h', 'i'};
        const std::array<std::uint8_t, 1> tail{'z'};
        ASSERT_TRUE(track->onTextEvent(at(24), std::nullopt, lossy));
        ASSERT_TRUE(track->onTextEvent(at(24), std::nullopt, lossy));
        ASSERT_TRUE(track->onLyric(at(24), std::nullopt, {}));
        ASSERT_TRUE(track->onLyric(at(48), std::uint8_t{2}, lyric));
        ASSERT_TRUE(track->onTextEvent(at(48), std::uint8_t{2}, tail));
        ASSERT_TRUE(track->onTextEvent(at(72), std::uint8_t{15}, tail));
        ASSERT_TRUE(track->onTextEvent(at(96), std::nullopt, tail));
        ASSERT_TRUE(track->onEndOfTrack(at(192), std::nullopt));
        track.reset();
        ASSERT_TRUE(consumer.finalize());
        auto result = consumer.getResult();
        smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};

        if (format == 1) {
            EXPECT_FALSE(sequence.getTrcks1().getEntry(0).tryGetOther());
        }
        const auto tracks = format == 0 ? sequence.getTrcks0() : sequence.getTrcks1().getEntry(1);
        const auto other = tracks.tryGetOther();
        ASSERT_TRUE(other);
        ASSERT_EQ(other->get().getNumEvents(), 4);
        EXPECT_EQ(other->get().getDuration(), babelwires::Rational(1, 2));
        auto event = other->get().begin();
        ASSERT_NE(event->tryAs<bw_music::GenericTextEvent>(), nullptr);
        EXPECT_EQ(event->as<bw_music::GenericTextEvent>().getText(), u8"A??");
        EXPECT_EQ(event->getTimeSinceLastEvent(), babelwires::Rational(1, 16));
        ++event;
        EXPECT_EQ(event->as<bw_music::GenericTextEvent>().getText(), u8"A??");
        EXPECT_EQ(event->getTimeSinceLastEvent(), 0);
        ++event;
        EXPECT_EQ(event->as<bw_music::LyricEvent>().getText(), u8"");
        ++event;
        EXPECT_EQ(event->as<bw_music::GenericTextEvent>().getText(), u8"z");
        EXPECT_EQ(event->getTimeSinceLastEvent(), babelwires::Rational(3, 16));

        const auto channel2 = tracks.tryGetTrack(2);
        const auto channel15 = tracks.tryGetTrack(15);
        ASSERT_TRUE(channel2);
        ASSERT_TRUE(channel15);
        ASSERT_EQ(channel2->get().getNumEvents(), 2);
        auto channelEvent = channel2->get().begin();
        EXPECT_EQ(channelEvent->as<bw_music::LyricEvent>().getText(), u8"hi");
        EXPECT_EQ(channelEvent->getTimeSinceLastEvent(), babelwires::Rational(1, 8));
        ++channelEvent;
        EXPECT_EQ(channelEvent->as<bw_music::GenericTextEvent>().getText(), u8"z");
        ASSERT_EQ(channel15->get().getNumEvents(), 1);
        EXPECT_EQ(channel15->get().begin()->as<bw_music::GenericTextEvent>().getText(), u8"z");
    }
}

TEST(SmfParserTest, skipsRawSystemCommonEventsAndPreservesEscapesAndTiming) {
    testUtils::TestLogWithListener log;
    struct TrackConsumer : Consumer {
        TimeInfo m_escapeTime{};
        TimeInfo m_noteTime{};
        std::vector<std::uint8_t> m_escape;

        babelwires::ResultT<EventHandlingResult> onEscapeEvent(
            TimeInfo time, std::optional<std::uint8_t>, std::span<const std::uint8_t> data) override {
            m_escapeTime = time;
            m_escape.assign(data.begin(), data.end());
            return EventHandlingResult::AccumulateTime;
        }

        babelwires::ResultT<EventHandlingResult> onNoteOn(
            TimeInfo time, std::uint8_t, std::uint8_t, std::uint8_t) override {
            m_noteTime = time;
            return EventHandlingResult::ResetTime;
        }
    } consumer;

    std::vector<babelwires::Byte> bytes{
        2, 0xf1, 0x7f,                 // Raw MTC Quarter Frame.
        3, 0xf2, 0x01, 0x02,           // Raw Song Position Pointer.
        5, 0xf3, 0x03,                 // Raw Song Select.
        7, 0xf6,                       // Raw Tune Request.
        11, 0xf7, 0x02, 0xf1, 0x7f,   // Escape containing an MTC Quarter Frame.
        13, 0x90, 60, 100,            // Note On, channel 0.
        0, 0xff, 0x2f, 0              // End of Track.
    };
    const auto length = static_cast<std::uint32_t>(bytes.size());
    babelwires::BufferDataSource source(std::move(bytes));
    smf::SmfTrackByteParser parser(source, consumer, length, 4, log);

    for (int i = 0; i < 4; ++i) {
        ASSERT_TRUE(parser.parseNextEvent());
    }
    for (const char* status : {"0xf1", "0xf2", "0xf3", "0xf6"}) {
        EXPECT_TRUE(log.hasSubstring(status)) << status;
    }
    EXPECT_TRUE(log.hasSubstring("in track 4"));
    const auto warnings = log.getLogContents();

    ASSERT_TRUE(parser.parseNextEvent());
    EXPECT_EQ(log.getLogContents(), warnings);
    EXPECT_EQ(consumer.m_escape, (std::vector<std::uint8_t>{0xf1, 0x7f}));
    EXPECT_EQ(consumer.m_escapeTime.m_ticksSinceLastHandledEvent, 28);
    EXPECT_EQ(consumer.m_escapeTime.m_ticksSinceTrackStart, 28);
    ASSERT_TRUE(parser.parseNextEvent());
    EXPECT_EQ(consumer.m_noteTime.m_ticksSinceLastHandledEvent, 41);
    EXPECT_EQ(consumer.m_noteTime.m_ticksSinceTrackStart, 41);
    ASSERT_TRUE(parser.parseNextEvent());
    EXPECT_EQ(parser.getState(), smf::SmfTrackByteParser::State::Done);
}

TEST(SmfParserTest, channelPrefixScopesMetaEventsAndSysEx) {
    testUtils::TestLogWithListener log;
    struct TrackConsumer : Consumer {
        std::vector<std::pair<std::string, std::optional<std::uint8_t>>> m_events;
        std::vector<std::uint8_t> m_prefixes;
        std::vector<std::uint64_t> m_instrumentDeltas;

        babelwires::ResultT<EventHandlingResult> onChannelPrefix(TimeInfo, std::uint8_t channel) override {
            m_prefixes.push_back(channel);
            return EventHandlingResult::ResetTime;
        }
        babelwires::ResultT<EventHandlingResult> onTextEvent(
            TimeInfo, std::optional<std::uint8_t> prefix, std::span<const std::uint8_t>) override {
            m_events.emplace_back("text", prefix);
            return EventHandlingResult::AccumulateTime;
        }
        babelwires::ResultT<EventHandlingResult> onInstrumentName(
            TimeInfo time, std::optional<std::uint8_t> prefix, std::span<const std::uint8_t>) override {
            m_instrumentDeltas.push_back(time.m_ticksSinceLastHandledEvent);
            m_events.emplace_back("instrument", prefix);
            return EventHandlingResult::AccumulateTime;
        }
        babelwires::ResultT<EventHandlingResult> onTempoEvent(
            TimeInfo, std::optional<std::uint8_t> prefix, std::uint32_t) override {
            m_events.emplace_back("tempo", prefix);
            return EventHandlingResult::AccumulateTime;
        }
        babelwires::ResultT<EventHandlingResult> onMidiPort(
            TimeInfo, std::optional<std::uint8_t> prefix, std::uint8_t) override {
            m_events.emplace_back("port", prefix);
            return EventHandlingResult::AccumulateTime;
        }
        babelwires::ResultT<EventHandlingResult> onSequencerSpecificEvent(
            TimeInfo, std::optional<std::uint8_t> prefix, std::span<const std::uint8_t>) override {
            m_events.emplace_back("sequencer", prefix);
            return EventHandlingResult::AccumulateTime;
        }
        babelwires::ResultT<EventHandlingResult> onEscapeEvent(
            TimeInfo, std::optional<std::uint8_t> prefix, std::span<const std::uint8_t>) override {
            m_events.emplace_back("escape", prefix);
            return EventHandlingResult::AccumulateTime;
        }
        babelwires::ResultT<EventHandlingResult> onEndOfTrack(
            TimeInfo, std::optional<std::uint8_t> prefix) override {
            m_events.emplace_back("end", prefix);
            return EventHandlingResult::AccumulateTime;
        }
    } consumer;

    std::vector<babelwires::Byte> bytes{
        0, 0xff, 0x01, 1, 'a',             // Text, before any prefix.
        1, 0xff, 0x20, 1, 0,               // Channel Prefix 0.
        2, 0xff, 0x04, 1, 'I',             // Instrument Name.
        0, 0xff, 0x51, 3, 0x07, 0xa1, 0x20, // Tempo, 500000 microseconds per quarter note.
        0, 0xf7, 2, 0xf1, 0x7f,            // Escape containing an MTC Quarter Frame.
        0, 0xff, 0x20, 1, 15,              // Channel Prefix 15.
        0, 0xff, 0x21, 1, 2,               // MIDI Port 2.
        0, 0xff, 0x7e, 1, 0x42,            // Unknown meta-event.
        0, 0xf6,                           // Raw Tune Request.
        0, 0xff, 0x7f, 1, 0x42,            // Sequencer-Specific meta-event.
        0, 0x95, 60, 100,                  // Note On, channel 5; clears the prefix.
        0, 0xff, 0x04, 1, 'J',             // Instrument Name.
        0, 0xff, 0x20, 1, 1,               // Channel Prefix 1.
        0, 0x91, 60, 0,                    // Note On with velocity 0; clears the prefix.
        0, 0xff, 0x01, 1, 'b',             // Text.
        0, 0xff, 0x20, 1, 2,               // Channel Prefix 2.
        0, 0xff, 0x2f, 0                   // End of Track.
    };
    const auto length = static_cast<std::uint32_t>(bytes.size());
    babelwires::BufferDataSource source(std::move(bytes));
    smf::SmfTrackByteParser parser(source, consumer, length, 0, log);
    for (int i = 0; i < 17; ++i) {
        ASSERT_TRUE(parser.parseNextEvent()) << i;
    }

    const std::vector<std::pair<std::string, std::optional<std::uint8_t>>> expected{
        {"text", std::nullopt}, {"instrument", 0}, {"tempo", 0}, {"escape", 0},
        {"port", 15}, {"sequencer", 15}, {"instrument", std::nullopt},
        {"text", std::nullopt}, {"end", 2}
    };
    EXPECT_EQ(consumer.m_events, expected);
    EXPECT_EQ(consumer.m_prefixes, (std::vector<std::uint8_t>{0, 15, 1, 2}));
    EXPECT_EQ(consumer.m_instrumentDeltas, (std::vector<std::uint64_t>{2, 0}));
    EXPECT_EQ(parser.getState(), smf::SmfTrackByteParser::State::Done);
}

TEST(SmfParserTest, rejectsInvalidChannelPrefixes) {
    for (const babelwires::Byte channel : {0x10, 0x7f, 0x80}) {
        testUtils::TestLogWithListener log;
        Consumer consumer;
        std::vector<babelwires::Byte> bytes{
            0, 0xff, 0x20, 1, channel, // Channel Prefix with an invalid channel.
            0, 0xff, 0x2f, 0           // End of Track.
        };
        const auto length = static_cast<std::uint32_t>(bytes.size());
        babelwires::BufferDataSource source(std::move(bytes));
        smf::SmfTrackByteParser parser(source, consumer, length, 0, log);
        EXPECT_FALSE(parser.parseNextEvent()) << static_cast<int>(channel);
    }
}

TEST(SmfParserTest, distinguishesSysExPacketsAndEscapes) {
    testUtils::TestLogWithListener log;
    struct TrackConsumer : Consumer {
        struct Packet {
            std::string m_kind;
            std::optional<std::uint8_t> m_prefix;
            std::vector<std::uint8_t> m_data;
            std::uint64_t m_ticks;
            bool operator==(const Packet&) const = default;
        };
        std::vector<Packet> m_packets;

        babelwires::ResultT<EventHandlingResult> record(
            const char* kind, TimeInfo time, std::optional<std::uint8_t> prefix, std::span<const std::uint8_t> data) {
            m_packets.push_back({kind, prefix, {data.begin(), data.end()}, time.m_ticksSinceTrackStart});
            return EventHandlingResult::AccumulateTime;
        }
        babelwires::ResultT<EventHandlingResult> onSysExEvent(
            TimeInfo time, std::optional<std::uint8_t> prefix, std::span<const std::uint8_t> data) override {
            return record("start", time, prefix, data);
        }
        babelwires::ResultT<EventHandlingResult> onSysExContinuationEvent(
            TimeInfo time, std::optional<std::uint8_t> prefix, std::span<const std::uint8_t> data) override {
            return record("continuation", time, prefix, data);
        }
        babelwires::ResultT<EventHandlingResult> onEscapeEvent(
            TimeInfo time, std::optional<std::uint8_t> prefix, std::span<const std::uint8_t> data) override {
            return record("escape", time, prefix, data);
        }
    } consumer;

    std::vector<babelwires::Byte> bytes{
        0, 0xff, 0x20, 1, 3,      // Channel Prefix 3.
        0, 0xf7, 2, 0xf1, 0x7f,   // Escape containing an MTC Quarter Frame.
        1, 0xf0, 2, 0x7d, 0xf7,   // Complete SysEx.
        1, 0xf7, 1, 0xf7,         // Escape containing an F7 byte.
        1, 0xf0, 2, 0x7d, 1,      // Start of a split SysEx.
        1, 0xf7, 0,               // Empty SysEx continuation.
        1, 0xff, 0x01, 1, 'a',    // Text between SysEx packets.
        1, 0xf7, 1, 2,            // SysEx continuation.
        1, 0xf7, 1, 0xf7,         // Final SysEx continuation.
        1, 0xf7, 0,               // Empty escape.
        0, 0xff, 0x2f, 0          // End of Track.
    };
    const auto length = static_cast<std::uint32_t>(bytes.size());
    babelwires::BufferDataSource source(std::move(bytes));
    smf::SmfTrackByteParser parser(source, consumer, length, 0, log);
    for (int i = 0; i < 11; ++i) {
        ASSERT_TRUE(parser.parseNextEvent()) << i;
    }
    const std::vector<TrackConsumer::Packet> expected{
        {"escape", 3, {0xf1, 0x7f}, 0},
        {"start", 3, {0x7d, 0xf7}, 1},
        {"escape", 3, {0xf7}, 2},
        {"start", 3, {0x7d, 1}, 3},
        {"continuation", 3, {}, 4},
        {"continuation", 3, {2}, 6},
        {"continuation", 3, {0xf7}, 7},
        {"escape", 3, {}, 8}
    };
    EXPECT_EQ(consumer.m_packets, expected);
    EXPECT_EQ(parser.getState(), smf::SmfTrackByteParser::State::Done);
}

TEST(SmfParserTest, keySignatureWithoutTempoCreatesGlobalTrack) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(1, 0, 96));
    auto track = consumer.onTrack(0);
    const auto handled = track->onKeySignature(at(96), std::uint8_t{2}, 0xf9, Consumer::KeySignatureMode::Minor);
    ASSERT_TRUE(handled);
    EXPECT_EQ(*handled, Consumer::EventHandlingResult::ResetTime);
    ASSERT_TRUE(track->onEndOfTrack(at(96), std::nullopt));
    track.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};

    const auto& global = sequence.getGlobal().get();
    ASSERT_EQ(global.getNumEvents(), 1);
    const auto* key = global.begin()->tryAs<bw_music::KeySignatureEvent>();
    ASSERT_NE(key, nullptr);
    EXPECT_EQ(key->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
    EXPECT_EQ(key->getKeySignature().m_accidentals, bw_music::KeySignatureAccidentalsEnum::Value::Flat7);
    EXPECT_EQ(key->getKeySignature().m_mode, bw_music::KeySignatureModeEnum::Value::Minor);
}

TEST(SmfParserTest, keySignaturesAndTemposShareGlobalTimelineAcrossTracks) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(2, 1, 96));
    auto track0 = consumer.onTrack(0);
    auto track1 = consumer.onTrack(1);

    ASSERT_TRUE(track0->onKeySignature(at(0), std::nullopt, 1, Consumer::KeySignatureMode::Major));
    ASSERT_TRUE(track1->onNoteOn(at(12), 0, 60, 100));
    ASSERT_TRUE(track1->onTempoEvent(at(24), std::uint8_t{2}, 500000));
    ASSERT_TRUE(track0->onKeySignature(at(48), std::nullopt, 0xf9, Consumer::KeySignatureMode::Major));
    ASSERT_TRUE(track1->onKeySignature(at(48), std::nullopt, 7, Consumer::KeySignatureMode::Minor));
    ASSERT_TRUE(track0->onTempoEvent(at(72), std::nullopt, 600000));
    const auto skipped = track1->onKeySignature(at(96), std::nullopt, 8, Consumer::KeySignatureMode::Major);
    ASSERT_TRUE(skipped);
    EXPECT_EQ(*skipped, Consumer::EventHandlingResult::AccumulateTime);
    ASSERT_TRUE(track0->onKeySignature(at(108), std::nullopt, 0xf8, Consumer::KeySignatureMode::Minor));
    ASSERT_TRUE(track1->onKeySignature(at(120), std::nullopt, 0xff, Consumer::KeySignatureMode::Minor));
    ASSERT_TRUE(track1->onNoteOff(at(192), 0, 60, 0));
    ASSERT_TRUE(track0->onEndOfTrack(at(192), std::nullopt));
    ASSERT_TRUE(track1->onEndOfTrack(at(192), std::nullopt));
    track0.reset();
    track1.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};

    const auto& global = sequence.getGlobal().get();
    ASSERT_EQ(global.getNumEvents(), 5);
    auto it = global.begin();
    ASSERT_NE(it->tryAs<bw_music::KeySignatureEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::KeySignatureEvent>().getKeySignature().m_accidentals,
              bw_music::KeySignatureAccidentalsEnum::Value::Sharp1);
    EXPECT_EQ(it->getTimeSinceLastEvent(), 0);
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::TempoEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 16));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::KeySignatureEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::KeySignatureEvent>().getKeySignature().m_accidentals,
              bw_music::KeySignatureAccidentalsEnum::Value::Sharp7);
    EXPECT_EQ(it->as<bw_music::KeySignatureEvent>().getKeySignature().m_mode,
              bw_music::KeySignatureModeEnum::Value::Minor);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 16));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::TempoEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 16));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::KeySignatureEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::KeySignatureEvent>().getKeySignature().m_accidentals,
              bw_music::KeySignatureAccidentalsEnum::Value::Flat1);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 8));
    EXPECT_EQ(++it, global.end());
    EXPECT_TRUE(env.m_log.hasSubstring("invalid accidental count 8"));
    EXPECT_TRUE(env.m_log.hasSubstring("invalid accidental count -8"));

    const auto tracks = sequence.getTrcks1();
    ASSERT_EQ(tracks.getSize(), 2);
    const auto channel = tracks.getEntry(1).tryGetTrack(0);
    ASSERT_TRUE(channel);
    auto note = channel->get().begin();
    ASSERT_NE(note, channel->get().end());
    EXPECT_NE(note->tryAs<bw_music::NoteOnEvent>(), nullptr);
    EXPECT_EQ(note->getTimeSinceLastEvent(), babelwires::Rational(1, 32));
    ASSERT_NE(++note, channel->get().end());
    EXPECT_NE(note->tryAs<bw_music::NoteOffEvent>(), nullptr);
    EXPECT_EQ(note->getTimeSinceLastEvent(), babelwires::Rational(15, 32));
}

TEST(SmfParserTest, timeSignatureWithoutTempoCreatesGlobalTrack) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(1, 0, 96));
    auto track = consumer.onTrack(0);
    ASSERT_TRUE(track->onTimeSignature(at(96), std::uint8_t{2}, 6, 3, 36, 16));
    ASSERT_TRUE(track->onEndOfTrack(at(96), std::nullopt));
    track.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};

    const auto& global = sequence.getGlobal().get();
    ASSERT_EQ(global.getNumEvents(), 3);
    auto it = global.begin();
    const auto* time = it->tryAs<bw_music::TimeSignatureEvent>();
    ASSERT_NE(time, nullptr);
    EXPECT_EQ(time->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
    const bw_music::TimeSignature sixEight{6, 3};
    EXPECT_EQ(time->getTimeSignature(), sixEight);
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::NotationRateEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::NotationRateEvent>().getRate(), 2);
    EXPECT_EQ(it->getTimeSinceLastEvent(), 0);
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::MetronomeIntervalEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::MetronomeIntervalEvent>().getInterval(), babelwires::Rational(3, 8));
    EXPECT_EQ(it->getTimeSinceLastEvent(), 0);
    EXPECT_EQ(++it, global.end());
}

TEST(SmfParserTest, timeSignaturesShareGlobalTimelineAcrossTracks) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(2, 1, 96));
    auto track0 = consumer.onTrack(0);
    auto track1 = consumer.onTrack(1);

    const auto handled = track0->onTimeSignature(at(0), std::nullopt, 4, 2, 24, 8);
    ASSERT_TRUE(handled);
    EXPECT_EQ(*handled, Consumer::EventHandlingResult::ResetTime);
    ASSERT_TRUE(track1->onNoteOn(at(12), 0, 60, 100));
    ASSERT_TRUE(track0->onKeySignature(at(24), std::nullopt, 1, Consumer::KeySignatureMode::Major));
    ASSERT_TRUE(track1->onTempoEvent(at(48), std::nullopt, 500000));
    ASSERT_TRUE(track0->onTimeSignature(at(72), std::nullopt, 6, 3, 36, 16));
    ASSERT_TRUE(track1->onTimeSignature(at(72), std::nullopt, 255, 8, 0, 255));
    const auto zeroNumerator = track0->onTimeSignature(at(96), std::nullopt, 0, 2, 24, 8);
    ASSERT_TRUE(zeroNumerator);
    EXPECT_EQ(*zeroNumerator, Consumer::EventHandlingResult::AccumulateTime);
    const auto zeroNotes = track1->onTimeSignature(at(120), std::nullopt, 4, 2, 24, 0);
    ASSERT_TRUE(zeroNotes);
    EXPECT_EQ(*zeroNotes, Consumer::EventHandlingResult::AccumulateTime);
    ASSERT_TRUE(track1->onTimeSignature(at(144), std::nullopt, 3, 2, 24, 8));
    ASSERT_TRUE(track1->onNoteOff(at(180), 0, 60, 0));
    ASSERT_TRUE(track0->onEndOfTrack(at(192), std::nullopt));
    ASSERT_TRUE(track1->onEndOfTrack(at(192), std::nullopt));
    track0.reset();
    track1.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};

    const auto& global = sequence.getGlobal().get();
    ASSERT_EQ(global.getNumEvents(), 9);
    auto it = global.begin();
    ASSERT_NE(it->tryAs<bw_music::TimeSignatureEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::TimeSignatureEvent>().getTimeSignature(), bw_music::TimeSignature());
    EXPECT_EQ(it->getTimeSinceLastEvent(), 0);
    ASSERT_NE(++it, global.end());
    EXPECT_NE(it->tryAs<bw_music::KeySignatureEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 16));
    ASSERT_NE(++it, global.end());
    EXPECT_NE(it->tryAs<bw_music::TempoEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 16));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::MetronomeIntervalEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::MetronomeIntervalEvent>().getInterval(), babelwires::Rational(3, 8));
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 16));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::TimeSignatureEvent>(), nullptr);
    const bw_music::TimeSignature unusual{255, 8};
    EXPECT_EQ(it->as<bw_music::TimeSignatureEvent>().getTimeSignature(), unusual);
    EXPECT_EQ(it->getTimeSinceLastEvent(), 0);
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::NotationRateEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::NotationRateEvent>().getRate(), babelwires::Rational(255, 8));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::TimeSignatureEvent>(), nullptr);
    const bw_music::TimeSignature threeFour{3, 2};
    EXPECT_EQ(it->as<bw_music::TimeSignatureEvent>().getTimeSignature(), threeFour);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(3, 16));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::NotationRateEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::NotationRateEvent>().getRate(), 1);
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::MetronomeIntervalEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::MetronomeIntervalEvent>().getInterval(), babelwires::Rational(1, 4));
    EXPECT_EQ(++it, global.end());
    EXPECT_TRUE(env.m_log.hasSubstring("zero numerator or 32nd notes per MIDI quarter"));
    EXPECT_TRUE(env.m_log.hasSubstring("zero metronome clocks per click"));

    const auto tracks = sequence.getTrcks1();
    ASSERT_EQ(tracks.getSize(), 2);
    const auto channel = tracks.getEntry(1).tryGetTrack(0);
    ASSERT_TRUE(channel);
    auto note = channel->get().begin();
    ASSERT_NE(note, channel->get().end());
    EXPECT_NE(note->tryAs<bw_music::NoteOnEvent>(), nullptr);
    EXPECT_EQ(note->getTimeSinceLastEvent(), babelwires::Rational(1, 32));
    ASSERT_NE(++note, channel->get().end());
    EXPECT_NE(note->tryAs<bw_music::NoteOffEvent>(), nullptr);
    EXPECT_EQ(note->getTimeSinceLastEvent(), babelwires::Rational(7, 16));
}

TEST(SmfParserTest, zeroMetronomeClocksLeavePreviousIntervalUnchanged) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(1, 0, 96));
    auto track = consumer.onTrack(0);
    ASSERT_TRUE(track->onTimeSignature(at(0), std::nullopt, 4, 2, 0, 16));
    ASSERT_TRUE(track->onTimeSignature(at(96), std::nullopt, 6, 3, 36, 16));
    ASSERT_TRUE(track->onTimeSignature(at(192), std::nullopt, 3, 2, 0, 8));
    ASSERT_TRUE(track->onTimeSignature(at(288), std::nullopt, 4, 2, 36, 8));
    ASSERT_TRUE(track->onEndOfTrack(at(288), std::nullopt));
    track.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};

    const auto& global = sequence.getGlobal().get();
    ASSERT_EQ(global.getNumEvents(), 7);
    auto it = global.begin();
    ASSERT_NE(it->tryAs<bw_music::TimeSignatureEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::TimeSignatureEvent>().getTimeSignature(), (bw_music::TimeSignature{4, 2}));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::NotationRateEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::NotationRateEvent>().getRate(), 2);
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::TimeSignatureEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::TimeSignatureEvent>().getTimeSignature(), (bw_music::TimeSignature{6, 3}));
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::MetronomeIntervalEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::MetronomeIntervalEvent>().getInterval(), babelwires::Rational(3, 8));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::TimeSignatureEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::TimeSignatureEvent>().getTimeSignature(), (bw_music::TimeSignature{3, 2}));
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::NotationRateEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::NotationRateEvent>().getRate(), 1);
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::TimeSignatureEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::TimeSignatureEvent>().getTimeSignature(), (bw_music::TimeSignature{4, 2}));
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
    EXPECT_EQ(++it, global.end());

    const auto log = env.m_log.getLogContents();
    const std::string warning = "zero metronome clocks per click";
    const auto firstWarning = log.find(warning);
    ASSERT_NE(firstWarning, std::string::npos);
    EXPECT_NE(log.find(warning, firstWarning + warning.size()), std::string::npos);
}

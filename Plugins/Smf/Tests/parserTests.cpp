#include <gtest/gtest.h>

#include <Smf/Parsing/smfTrackByteParser.hpp>
#include <Smf/libRegistration.hpp>
#include <Smf/smfParser.hpp>

#include <MusicLib/Types/Track/TrackEvents/keySignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/metronomeIntervalEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/notationRateEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/timeSignatureEvent.hpp>
#include <MusicLib/libRegistration.hpp>

#include <BaseLib/IO/bufferDataSource.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <cstdint>

namespace {
    using Consumer = smf::SmfTrackEventConsumer;

    Consumer::TimeInfo at(std::uint64_t ticks) {
        // Assumes that time since last event not used.
        return {0, ticks};
    }
} // namespace

TEST(SmfParserTest, skipsRawSystemCommonEventsAndPreservesEscapesAndTiming) {
    testUtils::TestLogWithListener log;
    struct TrackConsumer : Consumer {
        TimeInfo m_escapeTime{};
        TimeInfo m_noteTime{};
        std::vector<std::uint8_t> m_escape;

        babelwires::ResultT<EventHandlingResult> onSysExContinuationEvent(
            TimeInfo time, std::span<const std::uint8_t> data) override {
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
        2, 0xf1, 0x7f,
        3, 0xf2, 0x01, 0x02,
        5, 0xf3, 0x03,
        7, 0xf6,
        11, 0xf7, 0x02, 0xf1, 0x7f,
        13, 0x90, 60, 100,
        0, 0xff, 0x2f, 0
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

TEST(SmfParserTest, keySignatureWithoutTempoCreatesGlobalTrack) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(1, 0, 96));
    auto track = consumer.onTrack(0);
    const auto handled = track->onKeySignature(at(96), 0xf9, Consumer::KeySignatureMode::Minor);
    ASSERT_TRUE(handled);
    EXPECT_EQ(*handled, Consumer::EventHandlingResult::ResetTime);
    ASSERT_TRUE(track->onEndOfTrack(at(96)));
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

    ASSERT_TRUE(track0->onKeySignature(at(0), 1, Consumer::KeySignatureMode::Major));
    ASSERT_TRUE(track1->onNoteOn(at(12), 0, 60, 100));
    ASSERT_TRUE(track1->onTempoEvent(at(24), 500000));
    ASSERT_TRUE(track0->onKeySignature(at(48), 0xf9, Consumer::KeySignatureMode::Major));
    ASSERT_TRUE(track1->onKeySignature(at(48), 7, Consumer::KeySignatureMode::Minor));
    ASSERT_TRUE(track0->onTempoEvent(at(72), 600000));
    const auto skipped = track1->onKeySignature(at(96), 8, Consumer::KeySignatureMode::Major);
    ASSERT_TRUE(skipped);
    EXPECT_EQ(*skipped, Consumer::EventHandlingResult::AccumulateTime);
    ASSERT_TRUE(track0->onKeySignature(at(108), 0xf8, Consumer::KeySignatureMode::Minor));
    ASSERT_TRUE(track1->onKeySignature(at(120), 0xff, Consumer::KeySignatureMode::Minor));
    ASSERT_TRUE(track1->onNoteOff(at(192), 0, 60, 0));
    ASSERT_TRUE(track0->onEndOfTrack(at(192)));
    ASSERT_TRUE(track1->onEndOfTrack(at(192)));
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
    ASSERT_TRUE(track->onTimeSignature(at(96), 6, 3, 36, 16));
    ASSERT_TRUE(track->onEndOfTrack(at(96)));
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

    const auto handled = track0->onTimeSignature(at(0), 4, 2, 24, 8);
    ASSERT_TRUE(handled);
    EXPECT_EQ(*handled, Consumer::EventHandlingResult::ResetTime);
    ASSERT_TRUE(track1->onNoteOn(at(12), 0, 60, 100));
    ASSERT_TRUE(track0->onKeySignature(at(24), 1, Consumer::KeySignatureMode::Major));
    ASSERT_TRUE(track1->onTempoEvent(at(48), 500000));
    ASSERT_TRUE(track0->onTimeSignature(at(72), 6, 3, 36, 16));
    ASSERT_TRUE(track1->onTimeSignature(at(72), 255, 8, 0, 255));
    const auto zeroNumerator = track0->onTimeSignature(at(96), 0, 2, 24, 8);
    ASSERT_TRUE(zeroNumerator);
    EXPECT_EQ(*zeroNumerator, Consumer::EventHandlingResult::AccumulateTime);
    const auto zeroNotes = track1->onTimeSignature(at(120), 4, 2, 24, 0);
    ASSERT_TRUE(zeroNotes);
    EXPECT_EQ(*zeroNotes, Consumer::EventHandlingResult::AccumulateTime);
    ASSERT_TRUE(track1->onTimeSignature(at(144), 3, 2, 24, 8));
    ASSERT_TRUE(track1->onNoteOff(at(180), 0, 60, 0));
    ASSERT_TRUE(track0->onEndOfTrack(at(192)));
    ASSERT_TRUE(track1->onEndOfTrack(at(192)));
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
    ASSERT_TRUE(track->onTimeSignature(at(0), 4, 2, 0, 16));
    ASSERT_TRUE(track->onTimeSignature(at(96), 6, 3, 36, 16));
    ASSERT_TRUE(track->onTimeSignature(at(192), 3, 2, 0, 8));
    ASSERT_TRUE(track->onTimeSignature(at(288), 4, 2, 36, 8));
    ASSERT_TRUE(track->onEndOfTrack(at(288)));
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

#include <gtest/gtest.h>

#include <Smf/libRegistration.hpp>
#include <Smf/smfParser.hpp>

#include <MusicLib/Types/Track/TrackEvents/keySignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
#include <MusicLib/libRegistration.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <cstdint>

namespace {
    using Consumer = smf::SmfTrackEventConsumer;

    Consumer::TimeInfo at(std::uint64_t ticks) {
        return {0, ticks};
    }
} // namespace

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

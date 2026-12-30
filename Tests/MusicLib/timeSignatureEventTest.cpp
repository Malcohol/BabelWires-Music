#include <gtest/gtest.h>

#include <MusicLib/Types/Track/TrackEvents/metronomeIntervalEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/notationRateEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/timeSignatureEvent.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>

#include <Tests/TestUtils/testLog.hpp>

TEST(TimeSignatureEventTest, equalityAndHashing) {
    testUtils::TestLog log;
    const bw_music::TimeSignature commonTime;
    const bw_music::TimeSignatureEvent first(1, commonTime);

    EXPECT_TRUE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, commonTime)));
    EXPECT_FALSE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, {3, 2})));
    EXPECT_FALSE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, {4, 3})));

    EXPECT_EQ(first.getHash(), bw_music::TimeSignatureEvent(1, commonTime).getHash());
    EXPECT_NE(first.getHash(), bw_music::TimeSignatureEvent(0, {3, 2}).getHash());
}

TEST(TimeSignatureEventTest, timeSignatureEventsCoalesce) {
    testUtils::TestLog log;
    const bw_music::TimeSignature commonTime;
    const bw_music::TimeSignature sixEight{6, 3};
    const bw_music::TimeSignatureEvent first(1, commonTime);

    bw_music::TrackBuilder builder;
    builder.addEvent(first);
    builder.addEvent(bw_music::TempoEvent(0, 100.0));
    builder.addEvent(bw_music::TimeSignatureEvent(0, sixEight));
    const auto track = builder.finishAndGetTrack();
    ASSERT_EQ(track.getNumEvents(), 2);
    auto it = track.begin();
    ASSERT_NE(it->tryAs<bw_music::TempoEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), 1);
    ASSERT_NE(++it, track.end());
    const auto* time = it->tryAs<bw_music::TimeSignatureEvent>();
    ASSERT_NE(time, nullptr);
    EXPECT_EQ(time->getTimeSignature(), sixEight);
    EXPECT_EQ(++it, track.end());
}

TEST(TimeSignatureEventTest, notationAndMetronomeChangesCoalesceIndependently) {
    testUtils::TestLog log;
    bw_music::TrackBuilder builder;
    builder.addEvent(bw_music::NotationRateEvent(1, 2));
    builder.addEvent(bw_music::MetronomeIntervalEvent(0, babelwires::Rational(3, 8)));
    builder.addEvent(bw_music::NotationRateEvent(0, 1));
    builder.addEvent(bw_music::MetronomeIntervalEvent(0, babelwires::Rational(1, 4)));
    const auto track = builder.finishAndGetTrack();
    ASSERT_EQ(track.getNumEvents(), 2);
    auto it = track.begin();
    ASSERT_NE(it->tryAs<bw_music::NotationRateEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::NotationRateEvent>().getRate(), 1);
    EXPECT_EQ(it->getTimeSinceLastEvent(), 1);
    ASSERT_NE(++it, track.end());
    ASSERT_NE(it->tryAs<bw_music::MetronomeIntervalEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::MetronomeIntervalEvent>().getInterval(), babelwires::Rational(1, 4));
    EXPECT_EQ(++it, track.end());
    EXPECT_DEBUG_DEATH((void)bw_music::NotationRateEvent(0, 0), "notation rate");
    EXPECT_DEBUG_DEATH((void)bw_music::MetronomeIntervalEvent(0, 0), "metronome interval");
    EXPECT_DEBUG_DEATH((void)bw_music::MetronomeIntervalEvent(0, -1), "metronome interval");
}

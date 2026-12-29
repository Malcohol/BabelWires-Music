#include <gtest/gtest.h>

#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/timeSignatureEvent.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>

#include <Tests/TestUtils/testLog.hpp>

TEST(TimeSignatureEventTest, equalityAndHashing) {
    testUtils::TestLog log;
    const bw_music::TimeSignature commonTime;
    const bw_music::TimeSignature sixEight{6, 3, babelwires::Rational(1, 8)};
    const bw_music::TimeSignatureEvent first(1, commonTime);

    EXPECT_TRUE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, commonTime)));
    EXPECT_FALSE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, {3, 2, babelwires::Rational(1, 4)})));
    EXPECT_FALSE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, {4, 3, babelwires::Rational(1, 4)})));
    EXPECT_FALSE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, {4, 2, babelwires::Rational(1, 8)})));

    EXPECT_EQ(first.getHash(), bw_music::TimeSignatureEvent(1, commonTime).getHash());
    EXPECT_NE(first.getHash(), bw_music::TimeSignatureEvent(0, {3, 2, babelwires::Rational(1, 4)}).getHash());
}

TEST(TimeSignatureEventTest, timeSignatureEventsCoalesce) {
    testUtils::TestLog log;
    const bw_music::TimeSignature commonTime;
    const bw_music::TimeSignature sixEight{6, 3, babelwires::Rational(1, 8)};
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


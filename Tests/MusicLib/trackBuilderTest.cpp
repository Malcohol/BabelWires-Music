#include <gtest/gtest.h>

#include <MusicLib/Types/Track/TrackEvents/expressionEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/panEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/volumeEvent.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/Utilities/trackValidator.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>
#include <Tests/TestUtils/seqTestUtils.hpp>

#include <array>

namespace {
    struct TestEnclosedEvent : bw_music::TrackEvent {
        DOWNCASTABLE(TestEnclosedEvent, bw_music::TrackEvent);
        STREAM_EVENT(TestEnclosedEvent);

        TestEnclosedEvent(bw_music::ModelDuration timeSinceLastEvent, bw_music::Pitch pitch)
            : TrackEvent(timeSinceLastEvent)
            , m_pitch(pitch) {}

        bw_music::TrackEvent::GroupingInfo getGroupingInfo() const override {
            return {bw_music::NoteEvent::getNoteEventCategory(), m_pitch,
                bw_music::TrackEvent::GroupRole::EnclosedInGroup};
        }
        bw_music::Pitch m_pitch;

      protected:
        bool doIsPayloadEqual(const bw_music::TrackEvent& other) const override {
            auto& otherEvent = static_cast<const TestEnclosedEvent&>(other);
            return bw_music::TrackEvent::doIsPayloadEqual(other) && (m_pitch == otherEvent.m_pitch);
        }
    };
} // namespace

TEST(TrackBuilderTest, validator_validSimple) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;

    track.addEvent(bw_music::NoteOnEvent(0, 60));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    track.addEvent(bw_music::NoteOnEvent(0, 62));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    track.addEvent(bw_music::NoteOnEvent(0, 64));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    track.addEvent(bw_music::NoteOnEvent(0, 67));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));

    EXPECT_TRUE(bw_music::isTrackValid(track));
}

TEST(TrackBuilderTest, validator_invalidSimpleZeroLengthNote) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;

    track.addEvent(bw_music::NoteOnEvent(0, 60));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    track.addEvent(bw_music::NoteOnEvent(0, 62));
    track.addEvent(bw_music::NoteOffEvent(0, 62));
    track.addEvent(bw_music::NoteOnEvent(0, 64));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    track.addEvent(bw_music::NoteOnEvent(0, 67));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));

    EXPECT_FALSE(bw_music::isTrackValid(track));
}

TEST(TrackBuilderTest, validator_invalidSimpleEndEventOutsideGroup) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;

    track.addEvent(bw_music::NoteOnEvent(0, 60));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    track.addEvent(bw_music::NoteOnEvent(0, 62));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    track.addEvent(bw_music::NoteOnEvent(0, 64));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    track.addEvent(bw_music::NoteOnEvent(0, 67));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));

    EXPECT_FALSE(bw_music::isTrackValid(track));
}

TEST(TrackBuilderTest, validator_invalidStartEventInsideGroup) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;

    track.addEvent(bw_music::NoteOnEvent(0, 60));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    track.addEvent(bw_music::NoteOnEvent(0, 62));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    track.addEvent(bw_music::NoteOnEvent(0, 64));
    track.addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 4), 64));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    track.addEvent(bw_music::NoteOnEvent(0, 67));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));

    EXPECT_FALSE(bw_music::isTrackValid(track));
}

TEST(TrackBuilderTest, validator_invalidUnterminatedGroup) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;

    track.addEvent(bw_music::NoteOnEvent(0, 60));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    track.addEvent(bw_music::NoteOnEvent(0, 62));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    track.addEvent(bw_music::NoteOnEvent(0, 64));
    track.addEvent(bw_music::NoteOnEvent(0, 72)); // unterminated
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    track.addEvent(bw_music::NoteOnEvent(0, 67));
    track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));

    EXPECT_FALSE(bw_music::isTrackValid(track));
}

TEST(TrackBuilderTest, builder_validSimple) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;
    bw_music::TrackBuilder trackBuilder;

    auto addEvent = [&track, &trackBuilder](auto&& event) {
        track.addEvent(event);
        trackBuilder.addEvent(std::forward<decltype(event)>(event));
    };

    addEvent(bw_music::NoteOnEvent(0, 60));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOnEvent(0, 62));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    addEvent(bw_music::NoteOnEvent(0, 64));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    addEvent(bw_music::NoteOnEvent(0, 67));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));

    auto builtTrack = trackBuilder.finishAndGetTrack();
    EXPECT_TRUE(bw_music::isTrackValid(track));
    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getDuration());
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getTotalEventDuration());
    EXPECT_EQ(track.getNumEvents(), builtTrack.getNumEvents());
}

TEST(TrackBuilderTest, builder_sameTimeLaterExpressionSubsumesEarlierExpression) {
    testUtils::TestLog log;

    bw_music::TrackBuilder trackBuilder;

    trackBuilder.addEvent(bw_music::ExpressionEvent(babelwires::Rational(1, 4), 0.25));
    trackBuilder.addEvent(bw_music::ExpressionEvent(0, 0.75));

    auto builtTrack = trackBuilder.finishAndGetTrack();

    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(builtTrack.getDuration(), babelwires::Rational(1, 4));
    EXPECT_EQ(builtTrack.getTotalEventDuration(), babelwires::Rational(1, 4));
    EXPECT_EQ(builtTrack.getNumEvents(), 1);

    auto it = builtTrack.begin();
    ASSERT_NE(it, builtTrack.end());
    ASSERT_NE(it->tryAs<bw_music::ExpressionEvent>(), nullptr);
    EXPECT_EQ(it->tryAs<bw_music::ExpressionEvent>()->getExpressionStorage(),
              bw_music::ControllerStorage::assertFromNormalizedDouble(0.75));
}

TEST(TrackBuilderTest, builder_sameTimeLaterVolumeSubsumesEarlierVolume) {
    bw_music::TrackBuilder trackBuilder;

    trackBuilder.addEvent(bw_music::VolumeEvent(babelwires::Rational(1, 4),
                                                bw_music::ControllerStorage::assertFromUnsigned<7>(64u)));
    trackBuilder.addEvent(bw_music::VolumeEvent(0,
                                                bw_music::ControllerStorage::assertFromUnsigned<14>(0x3123u)));

    auto builtTrack = trackBuilder.finishAndGetTrack();

    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(builtTrack.getDuration(), babelwires::Rational(1, 4));
    EXPECT_EQ(builtTrack.getNumEvents(), 1);

    auto it = builtTrack.begin();
    ASSERT_NE(it, builtTrack.end());
    ASSERT_NE(it->tryAs<bw_music::VolumeEvent>(), nullptr);
    EXPECT_EQ(it->tryAs<bw_music::VolumeEvent>()->getVolumeStorage(),
              bw_music::ControllerStorage::assertFromUnsigned<14>(0x3123u));
}

TEST(TrackBuilderTest, builder_sameTimeLaterPanSubsumesEarlierPan) {
    bw_music::TrackBuilder trackBuilder;

    trackBuilder.addEvent(bw_music::PanEvent(babelwires::Rational(1, 4),
                                             bw_music::CentredControllerStorage::assertFromUnsigned<7>(32u)));
    trackBuilder.addEvent(bw_music::PanEvent(0,
                                             bw_music::CentredControllerStorage::assertFromUnsigned<14>(0x2a55u)));

    auto builtTrack = trackBuilder.finishAndGetTrack();

    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(builtTrack.getDuration(), babelwires::Rational(1, 4));
    EXPECT_EQ(builtTrack.getNumEvents(), 1);

    auto it = builtTrack.begin();
    ASSERT_NE(it, builtTrack.end());
    ASSERT_NE(it->tryAs<bw_music::PanEvent>(), nullptr);
    EXPECT_EQ(it->tryAs<bw_music::PanEvent>()->getPanStorage(),
              bw_music::CentredControllerStorage::assertFromUnsigned<14>(0x2a55u));
}

TEST(TrackBuilderTest, builder_InvalidSimpleZeroLengthNote) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;
    bw_music::TrackBuilder trackBuilder;

    auto addEvent = [&track, &trackBuilder](auto&& event) {
        track.addEvent(event);
        trackBuilder.addEvent(std::forward<decltype(event)>(event));
    };

    addEvent(bw_music::NoteOnEvent(0, 60));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOnEvent(0, 62));
    addEvent(bw_music::NoteOffEvent(0, 62));
    addEvent(bw_music::NoteOnEvent(0, 64));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    addEvent(bw_music::NoteOnEvent(0, 67));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));

    auto builtTrack = trackBuilder.finishAndGetTrack();
    EXPECT_FALSE(bw_music::isTrackValid(track));
    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getDuration());
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getTotalEventDuration());
    EXPECT_GT(track.getNumEvents(), builtTrack.getNumEvents());
}

TEST(TrackBuilderTest, builder_InvalidSimpleEndEventOutsideGroup) {
    testUtils::TestLog log;
    
    bw_music::UnsafeTrack track;
    bw_music::TrackBuilder trackBuilder;

    auto addEvent = [&track, &trackBuilder](auto&& event) {
        track.addEvent(event);
        trackBuilder.addEvent(std::forward<decltype(event)>(event));
    };

    addEvent(bw_music::NoteOnEvent(0, 60));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOnEvent(0, 62));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    addEvent(bw_music::NoteOnEvent(0, 64));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    addEvent(bw_music::NoteOnEvent(0, 67));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));

    auto builtTrack = trackBuilder.finishAndGetTrack();
    EXPECT_FALSE(bw_music::isTrackValid(track));
    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getDuration());
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getTotalEventDuration());
    EXPECT_GT(track.getNumEvents(), builtTrack.getNumEvents());
}

TEST(TrackBuilderTest, builder_InvalidStartEventInsideGroup) {
    testUtils::TestLog log;
    
    bw_music::UnsafeTrack track;
    bw_music::TrackBuilder trackBuilder;

    auto addEvent = [&track, &trackBuilder](auto&& event) {
        track.addEvent(event);
        trackBuilder.addEvent(std::forward<decltype(event)>(event));
    };

    addEvent(bw_music::NoteOnEvent(0, 60));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOnEvent(0, 62));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    addEvent(bw_music::NoteOnEvent(0, 64));
    addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 4), 64));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    addEvent(bw_music::NoteOnEvent(0, 67));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));

    auto builtTrack = trackBuilder.finishAndGetTrack();
    EXPECT_FALSE(bw_music::isTrackValid(track));
    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getDuration());
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getTotalEventDuration());
    EXPECT_GT(track.getNumEvents(), builtTrack.getNumEvents());
}

TEST(TrackBuilderTest, builder_InvalidReordered) {
    testUtils::TestLog log;
    
    bw_music::UnsafeTrack track;
    bw_music::TrackBuilder trackBuilder;

    auto addEvent = [&track, &trackBuilder](auto&& event) {
        track.addEvent(event);
        trackBuilder.addEvent(std::forward<decltype(event)>(event));
    };

    addEvent(bw_music::NoteOnEvent(0, 60));
    addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOffEvent(0, 60));
    addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOffEvent(0, 60));
    addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOffEvent(0, 60));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));

    auto builtTrack = trackBuilder.finishAndGetTrack();
    EXPECT_FALSE(bw_music::isTrackValid(track));
    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getDuration());
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getTotalEventDuration());
    EXPECT_EQ(builtTrack.getNumEvents(), track.getNumEvents());
}

TEST(TrackBuilderTest, builder_invalidUnterminatedGroup) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;
    bw_music::TrackBuilder trackBuilder;

    auto addEvent = [&track, &trackBuilder](auto&& event) {
        track.addEvent(event);
        trackBuilder.addEvent(std::forward<decltype(event)>(event));
    };

    addEvent(bw_music::NoteOnEvent(0, 72)); // unterminated
    addEvent(bw_music::NoteOnEvent(0, 60));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOnEvent(0, 62));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    addEvent(bw_music::NoteOnEvent(0, 84)); // unterminated
    addEvent(bw_music::NoteOnEvent(0, 64));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    addEvent(bw_music::NoteOnEvent(0, 67));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));
    addEvent(bw_music::NoteOnEvent(0, 48)); // unterminated and at the end of the track

    EXPECT_FALSE(bw_music::isTrackValid(track));

    auto builtTrack = trackBuilder.finishAndGetTrack();
    EXPECT_FALSE(bw_music::isTrackValid(track));
    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getDuration());
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getTotalEventDuration());
    // Two events added and one event removed
    EXPECT_EQ(builtTrack.getNumEvents(), track.getNumEvents() + 1);
}

TEST(TrackBuilderTest, builder_invalidUnterminatedGroupWithDuration) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;
    bw_music::TrackBuilder trackBuilder;

    auto addEvent = [&track, &trackBuilder](auto&& event) {
        track.addEvent(event);
        trackBuilder.addEvent(std::forward<decltype(event)>(event));
    };

    addEvent(bw_music::NoteOnEvent(0, 72)); // unterminated
    addEvent(bw_music::NoteOnEvent(0, 60));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOnEvent(0, 62));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    addEvent(bw_music::NoteOnEvent(0, 84)); // unterminated
    addEvent(bw_music::NoteOnEvent(0, 64));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    addEvent(bw_music::NoteOnEvent(0, 67));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));
    addEvent(bw_music::NoteOnEvent(0, 48)); // unterminated and not at the end of the track

    EXPECT_FALSE(bw_music::isTrackValid(track));

    auto builtTrack = trackBuilder.finishAndGetTrack(4);
    EXPECT_FALSE(bw_music::isTrackValid(track));
    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(builtTrack.getDuration(), 4);
    EXPECT_EQ(builtTrack.getTotalEventDuration(), 4);
    // Three events added
    EXPECT_EQ(builtTrack.getNumEvents(), track.getNumEvents() + 3);
}

TEST(TrackBuilderTest, builder_invalidUnterminatedGroupWithDuration2) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;
    bw_music::TrackBuilder trackBuilder;

    auto addEvent = [&track, &trackBuilder](auto&& event) {
        track.addEvent(event);
        trackBuilder.addEvent(std::forward<decltype(event)>(event));
    };

    addEvent(bw_music::NoteOnEvent(0, 72)); // unterminated
    addEvent(bw_music::NoteOnEvent(0, 60));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOnEvent(0, 62));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    addEvent(bw_music::NoteOnEvent(0, 84)); // unterminated
    addEvent(bw_music::NoteOnEvent(0, 64));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    addEvent(bw_music::NoteOnEvent(0, 67));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(3, 1), 50)); // Outside a group, so should be dropped.
    addEvent(bw_music::NoteOnEvent(0, 48)); // unterminated and at the end of the track

    EXPECT_FALSE(bw_music::isTrackValid(track));

    auto builtTrack = trackBuilder.finishAndGetTrack(4);
    EXPECT_FALSE(bw_music::isTrackValid(track));
    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(builtTrack.getDuration(), 4);
    EXPECT_EQ(builtTrack.getTotalEventDuration(), 4);
    // Two events added, two removed
    EXPECT_EQ(builtTrack.getNumEvents(), track.getNumEvents());
}

TEST(TrackBuilderTest, builder_InvalidReorderedAndZeroLength) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack track;
    bw_music::TrackBuilder trackBuilder;

    auto addEvent = [&track, &trackBuilder](auto&& event) {
        track.addEvent(event);
        trackBuilder.addEvent(std::forward<decltype(event)>(event));
    };

    addEvent(bw_music::NoteOnEvent(0, 60));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
    addEvent(bw_music::NoteOnEvent(0, 62));
    addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 4), 62));
    addEvent(bw_music::NoteOnEvent(0, 62));
    addEvent(bw_music::NoteOffEvent(0, 62));
    addEvent(bw_music::NoteOffEvent(0, 62));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 62));
    addEvent(bw_music::NoteOnEvent(0, 64));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 64));
    addEvent(bw_music::NoteOnEvent(0, 67));
    addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 67));

    auto builtTrack = trackBuilder.finishAndGetTrack();
    EXPECT_FALSE(bw_music::isTrackValid(track));
    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getDuration());
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getTotalEventDuration());
    EXPECT_EQ(builtTrack.getNumEvents(), track.getNumEvents() - 2);
}

TEST(TrackBuilderTest, builder_InvalidMixture) {
    testUtils::TestLog log;

    bw_music::UnsafeTrack goodEvents;
    goodEvents.addEvent(bw_music::NoteOnEvent(0, 60));
    goodEvents.addEvent(TestEnclosedEvent(bw_music::ModelDuration(1, 8), 60));
    goodEvents.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 60));
    goodEvents.addEvent(bw_music::NoteOnEvent(0, 62));
    goodEvents.addEvent(TestEnclosedEvent(bw_music::ModelDuration(1, 8), 62));
    goodEvents.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 62));
    goodEvents.addEvent(bw_music::NoteOnEvent(0, 64));
    goodEvents.addEvent(TestEnclosedEvent(bw_music::ModelDuration(1, 8), 64));
    goodEvents.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 64));
    goodEvents.addEvent(bw_music::NoteOnEvent(0, 67));
    goodEvents.addEvent(TestEnclosedEvent(bw_music::ModelDuration(1, 8), 67));
    goodEvents.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 67));

    bw_music::UnsafeTrack badEvents;
    badEvents.addEvent(TestEnclosedEvent(0, 72));
    badEvents.addEvent(bw_music::NoteOffEvent(0, 72));
    badEvents.addEvent(bw_music::NoteOffEvent(0, 72));
    badEvents.addEvent(TestEnclosedEvent(0, 72));
    badEvents.addEvent(bw_music::NoteOnEvent(0, 72));
    badEvents.addEvent(bw_music::NoteOffEvent(0, 72));
    badEvents.addEvent(bw_music::NoteOnEvent(0, 72));

    bw_music::UnsafeTrack track;
    bw_music::TrackBuilder trackBuilder;

    auto addEvent = [&track, &trackBuilder](auto&& event) {
        track.addEvent(event);
        trackBuilder.addEvent(std::forward<decltype(event)>(event));
    };

    // getBadEvent() repeatedly produces badEvents
    auto badEventIt = badEvents.end();
    auto getBadEvent = [&badEventIt, &badEvents]() -> const bw_music::TrackEvent& {
        if (badEventIt == badEvents.end()) {
            badEventIt = badEvents.begin();
        }
        return *badEventIt++;
    };

    for (const auto& goodEvent : goodEvents) {
        bw_music::TrackEventHolder g = goodEvent;
        bw_music::TrackEventHolder b = getBadEvent();
        b->setTimeSinceLastEvent(g->getTimeSinceLastEvent());
        g->setTimeSinceLastEvent(0);
        addEvent(b.release());
        addEvent(g.release());
        addEvent(getBadEvent());
        addEvent(getBadEvent());
    }

    auto builtTrack = trackBuilder.finishAndGetTrack();
    EXPECT_FALSE(bw_music::isTrackValid(track));
    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getDuration());
    EXPECT_EQ(track.getTotalEventDuration(), builtTrack.getTotalEventDuration());
    EXPECT_EQ(builtTrack.getTotalEventDuration(), goodEvents.getTotalEventDuration());

    unsigned int goodEventCount = 0;
    for (const auto& builtEvent : builtTrack) {
        if (builtEvent.getGroupingInfo().m_groupKey.m_groupValue < 72) {
            ++goodEventCount;
        }
    }
    EXPECT_EQ(goodEventCount, goodEvents.getNumEvents());
}

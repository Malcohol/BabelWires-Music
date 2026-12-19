#include <gtest/gtest.h>

#include <MusicLib/Types/Track/TrackEvents/expressionEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/instrumentEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/panEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/notePressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/pitchBendEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/pressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/sustainEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/volumeEvent.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/Utilities/filteredTrackIterator.hpp>
#include <MusicLib/Utilities/trackValidator.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>
#include <Tests/TestUtils/seqTestUtils.hpp>

#include <array>
#include <vector>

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
    testUtils::TestLog log;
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
    testUtils::TestLog log;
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

TEST(TrackBuilderTest, builder_instrumentEventsCoalesceByConcreteType) {
    testUtils::TestLog log;
    bw_music::TrackBuilder trackBuilder;
    trackBuilder.addEvent(bw_music::NoteOnEvent(0, 60));
    trackBuilder.addEvent(bw_music::NotePressureEvent(0, 60, 0.5));
    trackBuilder.addEvent(bw_music::VolumeEvent(babelwires::Rational(1, 4), 0.25));
    trackBuilder.addEvent(bw_music::PanEvent(0, -0.5));
    trackBuilder.addEvent(bw_music::ExpressionEvent(0, 0.25));
    trackBuilder.addEvent(bw_music::PitchBendEvent(0, -0.5));
    trackBuilder.addEvent(bw_music::PressureEvent(0, 0.25));
    trackBuilder.addEvent(bw_music::SustainEvent(0, 0.0));
    trackBuilder.addEvent(bw_music::PitchBendEvent(0, 0.5));
    trackBuilder.addEvent(bw_music::PressureEvent(0, 0.75));
    trackBuilder.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));

    const bw_music::Track track = trackBuilder.finishAndGetTrack();
    ASSERT_TRUE(bw_music::isTrackValid(track));
    ASSERT_EQ(track.getNumEvents(), 9);
    auto noteIt = track.begin();
    ASSERT_NE(noteIt, track.end());
    EXPECT_NE(noteIt->tryAs<bw_music::NoteOnEvent>(), nullptr);
    EXPECT_EQ(noteIt->tryAs<bw_music::InstrumentEvent>(), nullptr);
    ++noteIt;
    ASSERT_NE(noteIt, track.end());
    EXPECT_NE(noteIt->tryAs<bw_music::NotePressureEvent>(), nullptr);
    EXPECT_EQ(noteIt->tryAs<bw_music::InstrumentEvent>(), nullptr);

    auto [it, end] = bw_music::iterateOver<bw_music::InstrumentEvent>(track);
    ASSERT_NE(it, end);
    EXPECT_NE(it->tryAs<bw_music::VolumeEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
    ++it;
    ASSERT_NE(it, end);
    EXPECT_NE(it->tryAs<bw_music::PanEvent>(), nullptr);
    ++it;
    ASSERT_NE(it, end);
    EXPECT_NE(it->tryAs<bw_music::ExpressionEvent>(), nullptr);
    ++it;
    ASSERT_NE(it, end);
    EXPECT_NE(it->tryAs<bw_music::SustainEvent>(), nullptr);
    ++it;
    ASSERT_NE(it, end);
    const auto* pitchBend = it->tryAs<bw_music::PitchBendEvent>();
    ASSERT_NE(pitchBend, nullptr);
    EXPECT_EQ(pitchBend->getPitchBendStorage(),
              bw_music::CentredControllerStorage::assertFromSignedNormalizedDouble(0.5));
    ++it;
    ASSERT_NE(it, end);
    const auto* pressure = it->tryAs<bw_music::PressureEvent>();
    ASSERT_NE(pressure, nullptr);
    EXPECT_EQ(pressure->getPressureStorage(), bw_music::ControllerStorage::assertFromNormalizedDouble(0.75));
    ++it;
    EXPECT_EQ(it, end);
}

TEST(TrackBuilderTest, builder_simultaneousSustainPreservesReleaseAndFinalValue) {
    using Storage = bw_music::ControllerStorage;
    const Storage off = Storage::assertFromUnsigned<14>(0x1001u);
    const Storage anotherOff = Storage::assertFromUnsigned<14>(0x1002u);
    const Storage offBoundary = Storage::assertFromUnsigned<7>(63u);
    const Storage onBoundary = Storage::assertFromUnsigned<7>(64u);
    const Storage on = Storage::assertFromUnsigned<14>(0x3001u);

    struct TestCase {
        std::vector<Storage> m_input;
        std::vector<Storage> m_expected;
    };
    const std::vector<TestCase> cases{
        {{on, off, onBoundary}, {off, onBoundary}},
        {{off, on, offBoundary}, {offBoundary}},
        {{off, offBoundary, onBoundary, on}, {offBoundary, on}},
        {{off, on, offBoundary, onBoundary}, {offBoundary, onBoundary}},
        {{on, onBoundary}, {onBoundary}},
        {{off, anotherOff}, {anotherOff}},
        {{offBoundary, onBoundary}, {offBoundary, onBoundary}},
    };

    for (std::size_t caseIndex = 0; caseIndex < cases.size(); ++caseIndex) {
        SCOPED_TRACE(caseIndex);
        bw_music::TrackBuilder trackBuilder;
        bw_music::ModelDuration delta = babelwires::Rational(1, 4);
        for (const Storage value : cases[caseIndex].m_input) {
            trackBuilder.addEvent(bw_music::SustainEvent(delta, value));
            delta = 0;
        }

        const bw_music::Track track = trackBuilder.finishAndGetTrack();
        ASSERT_EQ(track.getNumEvents(), cases[caseIndex].m_expected.size());
        auto it = track.begin();
        for (std::size_t i = 0; i < cases[caseIndex].m_expected.size(); ++i, ++it) {
            ASSERT_NE(it, track.end());
            const auto* sustain = it->tryAs<bw_music::SustainEvent>();
            ASSERT_NE(sustain, nullptr);
            EXPECT_EQ(sustain->getSustainStorage(), cases[caseIndex].m_expected[i]);
            if (i == 0) {
                EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
            } else {
                EXPECT_EQ(it->getTimeSinceLastEvent(), 0);
            }
        }
        EXPECT_EQ(it, track.end());
    }
}

TEST(TrackBuilderTest, builder_sustainCoalescingPreservesOtherEventsAndTimes) {
    using Storage = bw_music::ControllerStorage;
    const Storage off = Storage::assertFromUnsigned<7>(63u);
    const Storage on = Storage::assertFromUnsigned<7>(64u);
    bw_music::TrackBuilder trackBuilder;
    trackBuilder.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 4), on));
    trackBuilder.addEvent(bw_music::VolumeEvent(0, 0.5));
    trackBuilder.addEvent(bw_music::SustainEvent(0, off));
    trackBuilder.addEvent(bw_music::PanEvent(0, 0.5));
    trackBuilder.addEvent(bw_music::SustainEvent(0, on));
    trackBuilder.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 4), off));

    const bw_music::Track track = trackBuilder.finishAndGetTrack();
    ASSERT_EQ(track.getNumEvents(), 5);
    auto it = track.begin();
    ASSERT_NE(it, track.end());
    EXPECT_NE(it->tryAs<bw_music::VolumeEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
    ++it;
    ASSERT_NE(it, track.end());
    ASSERT_NE(it->tryAs<bw_music::SustainEvent>(), nullptr);
    EXPECT_EQ(it->tryAs<bw_music::SustainEvent>()->getSustainStorage(), off);
    ++it;
    ASSERT_NE(it, track.end());
    EXPECT_NE(it->tryAs<bw_music::PanEvent>(), nullptr);
    ++it;
    ASSERT_NE(it, track.end());
    ASSERT_NE(it->tryAs<bw_music::SustainEvent>(), nullptr);
    EXPECT_EQ(it->tryAs<bw_music::SustainEvent>()->getSustainStorage(), on);
    ++it;
    ASSERT_NE(it, track.end());
    ASSERT_NE(it->tryAs<bw_music::SustainEvent>(), nullptr);
    EXPECT_EQ(it->tryAs<bw_music::SustainEvent>()->getSustainStorage(), off);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
    ++it;
    EXPECT_EQ(it, track.end());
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

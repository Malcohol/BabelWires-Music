#include <gtest/gtest.h>

#include <MusicLib/Types/Track/TrackEvents/expressionEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/instrumentEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/panEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/notePressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/percussionEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/pitchBendEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/pressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/sustainEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/volumeEvent.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/Utilities/filteredTrackIterator.hpp>
#include <MusicLib/Utilities/trackValidator.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>
#include <Tests/TestUtils/seqTestUtils.hpp>

TEST(InstrumentEventTest, instrumentCategoryAndGroup) {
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

    const auto instrumentCategory = bw_music::InstrumentEvent::getInstrumentEventCategory();
    EXPECT_NE(instrumentCategory, bw_music::TrackEvent::GroupKey::getGenericCategory());
    EXPECT_NE(instrumentCategory, bw_music::NoteEvent::getNoteEventCategory());
    EXPECT_NE(instrumentCategory, bw_music::PercussionEvent::getPercussionEventCategory());
    const auto& groupCounts = track.getNumEventGroupsByCategory();
    ASSERT_EQ(groupCounts.size(), 2);
    const auto instrumentCount = groupCounts.find(instrumentCategory);
    ASSERT_NE(instrumentCount, groupCounts.end());
    EXPECT_EQ(instrumentCount->second, 6);
    const auto noteCount = groupCounts.find(bw_music::NoteEvent::getNoteEventCategory());
    ASSERT_NE(noteCount, groupCounts.end());
    EXPECT_EQ(noteCount->second, 1);
    for (const auto& event : bw_music::iterateOver<bw_music::InstrumentEvent>(track)) {
        const auto info = event.getGroupingInfo();
        EXPECT_EQ(info.m_groupKey.m_category, instrumentCategory);
        EXPECT_EQ(info.m_groupKey.m_groupValue, bw_music::TrackEvent::GroupKey::c_notAValue);
        EXPECT_EQ(info.m_groupRole, bw_music::TrackEvent::GroupRole::NotInGroup);
    }
}

TEST(InstrumentEventTest, instrumentEventsCoalesceByConcreteType) {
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

TEST(InstrumentEventTest, simultaneousSustainPreservesReleaseAndFinalValue) {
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

TEST(InstrumentEventTest, sustainCoalescingPreservesOtherEventsAndTimes) {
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

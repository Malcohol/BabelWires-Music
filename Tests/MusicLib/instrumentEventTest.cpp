#include <gtest/gtest.h>

#include <MusicLib/Types/Track/TrackEvents/expressionEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/instrumentEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/panEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/notePressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/percussionEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/pitchBendEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/pressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/selectInstrumentEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/sustainEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/volumeEvent.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/Utilities/filteredTrackIterator.hpp>
#include <MusicLib/Utilities/trackValidator.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>
#include <Tests/TestUtils/seqTestUtils.hpp>

#include <BaseLib/Hash/hash.hpp>
#include <BaseLib/Identifiers/registeredIdentifier.hpp>

namespace {
    /// This anticipates a selection event with additional data (used for handling unknown instruments).
    template <int Tag> struct SelectionWithData : bw_music::SelectInstrumentEvent {
        DOWNCASTABLE(SelectionWithData, bw_music::SelectInstrumentEvent);
        STREAM_EVENT(SelectionWithData);

        SelectionWithData(bw_music::ModelDuration timeSinceLastEvent, babelwires::ShortId instrument, int data)
            : SelectInstrumentEvent(timeSinceLastEvent, instrument)
            , m_data(data) {}

        std::size_t getHash() const override {
            return babelwires::hash::mixtureOf(SelectInstrumentEvent::getHash(), Tag, m_data);
        }

        int m_data;

      protected:
        bool doIsPayloadEqual(const bw_music::TrackEvent& other) const override {
            const auto& otherSelection = static_cast<const SelectionWithData&>(other);
            return SelectInstrumentEvent::doIsPayloadEqual(other) && (m_data == otherSelection.m_data);
        }
    };
} // namespace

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

TEST(InstrumentEventTest, instrumentSelectionEqualityHashAndGrouping) {
    testUtils::TestLog log;
    const auto piano = BW_SHORT_ID("ExtPno", "External Piano", "f6b1645d-9dd8-492e-ae60-44392aba0653");
    const auto organ = BW_SHORT_ID("ExtOrg", "External Organ", "4cfc9b17-7231-4c97-a782-7812457a8cc7");
    const bw_music::SelectInstrumentEvent selection(babelwires::Rational(1, 4), piano);
    const bw_music::SelectInstrumentEvent same(babelwires::Rational(1, 4), piano);
    const bw_music::SelectInstrumentEvent otherInstrument(babelwires::Rational(1, 4), organ);
    const bw_music::SelectInstrumentEvent otherTime(0, piano);
    const SelectionWithData<1> derived(babelwires::Rational(1, 4), piano, 42);

    EXPECT_EQ(selection.getInstrument(), piano);
    EXPECT_EQ(selection, same);
    EXPECT_EQ(selection.getHash(), same.getHash());
    EXPECT_NE(selection, otherInstrument);
    EXPECT_NE(selection.getHash(), otherInstrument.getHash());
    EXPECT_NE(selection, otherTime);
    EXPECT_NE(selection.getHash(), otherTime.getHash());
    EXPECT_TRUE(selection.isPayloadEqual(otherTime));
    EXPECT_NE(selection, derived);

    const auto grouping = selection.getGroupingInfo();
    EXPECT_EQ(grouping.m_groupKey.m_category, bw_music::InstrumentEvent::getInstrumentEventCategory());
    EXPECT_EQ(grouping.m_groupKey.m_groupValue, bw_music::TrackEvent::GroupKey::c_notAValue);
    EXPECT_EQ(grouping.m_groupRole, bw_music::TrackEvent::GroupRole::NotInGroup);
    EXPECT_NE(selection.tryAs<bw_music::InstrumentEvent>(), nullptr);
}

TEST(InstrumentEventTest, simultaneousSelectionsCoalesceAcrossTheWholeFamily) {
    testUtils::TestLog log;
    const babelwires::Rational quarter(1, 4);
    const bw_music::SelectInstrumentEvent first(quarter, "First");
    const bw_music::SelectInstrumentEvent last(0, "Last");
    const SelectionWithData<1> firstA(quarter, "First", 11);
    const SelectionWithData<1> lastA(0, "Last", 12);
    const SelectionWithData<2> firstB(quarter, "First", 21);
    const SelectionWithData<2> lastB(0, "Last", 22);

    const auto expectLastSelectionWins = [](const bw_music::TrackEvent& first, const bw_music::TrackEvent& last) {
        bw_music::TrackBuilder builder;
        builder.addEvent(first);
        builder.addEvent(bw_music::VolumeEvent(0, 0.5));
        builder.addEvent(last);
        builder.addEvent(bw_music::PanEvent(0, 0.5));
        builder.addEvent(bw_music::SelectInstrumentEvent(babelwires::Rational(1, 4), "Later"));

        const bw_music::Track track = builder.finishAndGetTrack();
        ASSERT_TRUE(bw_music::isTrackValid(track));
        ASSERT_EQ(track.getNumEvents(), 4);
        EXPECT_EQ(track.getDuration(), babelwires::Rational(1, 2));
        const auto& groupCounts = track.getNumEventGroupsByCategory();
        const auto instrumentCount = groupCounts.find(bw_music::InstrumentEvent::getInstrumentEventCategory());
        ASSERT_NE(instrumentCount, groupCounts.end());
        EXPECT_EQ(instrumentCount->second, 4);
        auto it = track.begin();
        ASSERT_NE(it->tryAs<bw_music::VolumeEvent>(), nullptr);
        EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
        ++it;
        EXPECT_EQ(*it, last);
        ++it;
        EXPECT_NE(it->tryAs<bw_music::PanEvent>(), nullptr);
        ++it;
        const auto* later = it->tryAs<bw_music::SelectInstrumentEvent>();
        ASSERT_NE(later, nullptr);
        EXPECT_EQ(later->getInstrument(), "Later");
        EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
        ++it;
        EXPECT_EQ(it, track.end());

        const bw_music::Track copy = track;
        EXPECT_EQ(copy, track);
        auto copyIt = copy.begin();
        ++copyIt;
        EXPECT_EQ(*copyIt, last);
    };

    expectLastSelectionWins(first, last);
    expectLastSelectionWins(first, lastA);
    expectLastSelectionWins(firstA, last);
    expectLastSelectionWins(firstA, lastA);
    expectLastSelectionWins(firstA, lastB);
    expectLastSelectionWins(firstB, lastA);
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

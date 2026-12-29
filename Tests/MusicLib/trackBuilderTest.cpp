#include <gtest/gtest.h>

#include <MusicLib/Types/Track/TrackEvents/keySignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/timeSignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/volumeEvent.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/Utilities/filteredTrackIterator.hpp>
#include <MusicLib/Utilities/trackValidator.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>
#include <Tests/TestUtils/seqTestUtils.hpp>

#include <array>
#include <vector>

namespace {
    struct TestEnclosedEvent : bw_music::TrackEvent {
        DOWNCASTABLE(TestEnclosedEvent, bw_music::TrackEvent);
        STREAM_EVENT(TestEnclosedEvent);

        TestEnclosedEvent(bw_music::Duration timeSinceLastEvent, bw_music::Pitch pitch)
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

    /// An event that subsumes earlier events by accumulating their values into its own.
    /// Accumulating values is probably not appropriate behaviour for real events,
    /// since it introduces hidden state that depends on the order and presence of other events.
    /// However, it demonstrates a non-trivial use of the simultaneous event subsumption mechanism.
    struct TestSubsumingEvent : bw_music::TrackEvent, public bw_music::SimultaneousEventSubsumptionInterface {
        DOWNCASTABLE(TestSubsumingEvent, bw_music::TrackEvent);
        STREAM_EVENT(TestSubsumingEvent);
        QUERYABLE_INTERFACE_PROVIDER(TrackEvent, SimultaneousEventSubsumptionInterface);

        TestSubsumingEvent(bw_music::Duration timeSinceLastEvent, int valueToAccumulate)
            : TrackEvent(timeSinceLastEvent)
            , m_valueToAccumulate(valueToAccumulate) {}

        std::unique_ptr<bw_music::SimultaneousEventSession> createSimultaneousEventSession() override {
            struct Session final : bw_music::SimultaneousEventSession {
                explicit Session(TestSubsumingEvent& owner)
                    : m_owner(owner) {}

                EventAndTraversalAction onEarlierEvent(const bw_music::TrackEvent& earlierEvent) override {
                    if (auto earlierSubsumingEvent = earlierEvent.tryAs<TestSubsumingEvent>()) {
                        m_owner.m_valueToAccumulate += earlierSubsumingEvent->m_valueToAccumulate;
                        return EventAndTraversalAction::RemoveAndContinue;
                    }
                    return EventAndTraversalAction::KeepAndContinue;
                }

                TestSubsumingEvent& m_owner;
            };
            return std::make_unique<Session>(*this);
        }

        int m_valueToAccumulate;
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


TEST(TrackBuilderTest, builder_subsumption) {
    testUtils::TestLog log;

    bw_music::TrackBuilder trackBuilder;

    trackBuilder.addEvent(TestSubsumingEvent(0, 10));
    trackBuilder.addEvent(TestSubsumingEvent(1, 10));
    trackBuilder.addEvent(bw_music::NoteOnEvent(0, 60));
    trackBuilder.addEvent(TestSubsumingEvent(0, 100));
    trackBuilder.addEvent(bw_music::NoteOnEvent(0, 64));
    trackBuilder.addEvent(TestSubsumingEvent(0, 1));
    trackBuilder.addEvent(bw_music::NoteOffEvent(1, 60));
    trackBuilder.addEvent(bw_music::NoteOffEvent(0, 64));
    
    auto builtTrack = trackBuilder.finishAndGetTrack();

    EXPECT_TRUE(bw_music::isTrackValid(builtTrack));
    EXPECT_EQ(builtTrack.getDuration(), 2);
    EXPECT_EQ(builtTrack.getTotalEventDuration(), 2);
    EXPECT_EQ(builtTrack.getNumEvents(), 6);

    auto it = builtTrack.begin();
    ASSERT_NE(it, builtTrack.end());
    ASSERT_NE(it->tryAs<TestSubsumingEvent>(), nullptr);
    EXPECT_EQ(it->as<TestSubsumingEvent>().m_valueToAccumulate, 10);
    ASSERT_NE(++it, builtTrack.end());
    ASSERT_NE(it->tryAs<bw_music::NoteOnEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::NoteOnEvent>().getPitch(), 60);
    ASSERT_NE(++it, builtTrack.end());
    ASSERT_NE(it->tryAs<bw_music::NoteOnEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::NoteOnEvent>().getPitch(), 64);
    ASSERT_NE(++it, builtTrack.end());
    // The last subsuming event retains its position after the notes.
    ASSERT_NE(it->tryAs<TestSubsumingEvent>(), nullptr);
    EXPECT_EQ(it->as<TestSubsumingEvent>().m_valueToAccumulate, 111);
    ASSERT_NE(++it, builtTrack.end());
    ASSERT_NE(it->tryAs<bw_music::NoteOffEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::NoteOffEvent>().getPitch(), 60);
    ASSERT_NE(++it, builtTrack.end());
    ASSERT_NE(it->tryAs<bw_music::NoteOffEvent>(), nullptr);
    EXPECT_EQ(it->as<bw_music::NoteOffEvent>().getPitch(), 64);    
}

TEST(TrackBuilderTest, keySignatureEventsCoalesce) {
    testUtils::TestLog log;
    using Accidentals = bw_music::KeySignatureAccidentalsEnum::Value;
    using Mode = bw_music::KeySignatureModeEnum::Value;
    const bw_music::KeySignature cMajor{Accidentals::Naturl, Mode::Major};
    const bw_music::KeySignature cMinor{Accidentals::Flat3, Mode::Minor};
    const bw_music::KeySignatureEvent first(1, cMajor);

    EXPECT_TRUE(first.isPayloadEqual(bw_music::KeySignatureEvent(0, cMajor)));

    bw_music::TrackBuilder builder;
    builder.addEvent(first);
    builder.addEvent(bw_music::TempoEvent(0, 100.0));
    builder.addEvent(bw_music::KeySignatureEvent(0, cMinor));
    const auto track = builder.finishAndGetTrack();
    ASSERT_EQ(track.getNumEvents(), 2);
    auto it = track.begin();
    ASSERT_NE(it->tryAs<bw_music::TempoEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), 1);
    ASSERT_NE(++it, track.end());
    const auto* key = it->tryAs<bw_music::KeySignatureEvent>();
    ASSERT_NE(key, nullptr);
    EXPECT_EQ(key->getKeySignature().m_accidentals, Accidentals::Flat3);
    EXPECT_EQ(key->getKeySignature().m_mode, Mode::Minor);
    EXPECT_EQ(++it, track.end());
}

TEST(TrackBuilderTest, timeSignatureEventsCompareAndCoalesce) {
    testUtils::TestLog log;
    const bw_music::TimeSignature commonTime;
    const bw_music::TimeSignature sixEight{6, 3, babelwires::Rational(1, 8)};
    const bw_music::TimeSignatureEvent first(1, commonTime);

    EXPECT_TRUE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, commonTime)));
    EXPECT_FALSE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, {3, 2, babelwires::Rational(1, 4)})));
    EXPECT_FALSE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, {4, 3, babelwires::Rational(1, 4)})));
    EXPECT_FALSE(first.isPayloadEqual(bw_music::TimeSignatureEvent(0, {4, 2, babelwires::Rational(1, 8)})));
    EXPECT_EQ(first.getHash(), bw_music::TimeSignatureEvent(1, commonTime).getHash());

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
    goodEvents.addEvent(TestEnclosedEvent(bw_music::Duration(1, 8), 60));
    goodEvents.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 60));
    goodEvents.addEvent(bw_music::NoteOnEvent(0, 62));
    goodEvents.addEvent(TestEnclosedEvent(bw_music::Duration(1, 8), 62));
    goodEvents.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 62));
    goodEvents.addEvent(bw_music::NoteOnEvent(0, 64));
    goodEvents.addEvent(TestEnclosedEvent(bw_music::Duration(1, 8), 64));
    goodEvents.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 64));
    goodEvents.addEvent(bw_music::NoteOnEvent(0, 67));
    goodEvents.addEvent(TestEnclosedEvent(bw_music::Duration(1, 8), 67));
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

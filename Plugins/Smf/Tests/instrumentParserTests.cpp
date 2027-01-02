#include <gtest/gtest.h>

#include <Smf/libRegistration.hpp>
#include <Smf/smfParser.hpp>
#include <Smf/unknownMidiInstrumentEvent.hpp>

#include <MusicLib/Instruments/builtInInstruments.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/percussionEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/selectInstrumentEvent.hpp>
#include <MusicLib/Utilities/filteredTrackIterator.hpp>
#include <MusicLib/libRegistration.hpp>

#include <BaseLib/IO/fileDataSource.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <array>
#include <span>

namespace {
    using Consumer = smf::SmfTrackEventConsumer;
    using Spec = smf::GMSpecType::Value;
    using Instrument = bw_music::BuiltInInstruments;

    Consumer::TimeInfo at(std::uint64_t ticks) {
        return {0, ticks};
    }

    const std::array<std::uint8_t, 5> gmReset{0x7e, 0x7f, 0x09, 0x01, 0xf7};
    const std::array<std::uint8_t, 5> gm2Reset{0x7e, 0x7f, 0x09, 0x03, 0xf7};
    const std::array<std::uint8_t, 10> gsReset{0x41, 0x10, 0x42, 0x12, 0x40, 0, 0x7f, 0, 0x41, 0xf7};
    const std::array<std::uint8_t, 8> xgReset{0x43, 0x10, 0x4c, 0, 0, 0x7e, 0, 0xf7};

    struct ExpectedOnset {
        std::uint64_t m_ticks;
        bool m_percussion;
    };

    void expectChannelOnsets(const bw_music::Track& track, std::span<const ExpectedOnset> expected) {
        EXPECT_EQ(track.getNumEvents(), expected.size() * 2);
        bw_music::Duration time = 0;
        std::size_t index = 0;
        for (const auto& event : track) {
            time += event.getTimeSinceLastEvent();
            const auto* note = event.tryAs<bw_music::NoteOnEvent>();
            const auto* percussion = event.tryAs<bw_music::PercussionOnEvent>();
            if (!note && !percussion) {
                continue;
            }
            ASSERT_LT(index, expected.size());
            SCOPED_TRACE(index);
            EXPECT_EQ(time, babelwires::Rational(expected[index].m_ticks, 384));
            if (expected[index].m_percussion) {
                ASSERT_NE(percussion, nullptr);
                EXPECT_EQ(percussion->getInstrument(), "Bass1");
            } else {
                ASSERT_NE(note, nullptr);
                EXPECT_EQ(note->getPitch(), 36);
            }
            ++index;
        }
        EXPECT_EQ(index, expected.size());
    }
} // namespace

TEST(SmfInstrumentParserTest, unmarkedProgramsRetainUnknownBanksAndResetWithoutReinterpretingNotes) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(1, 0, 96));
    auto track = consumer.onTrack(0);

    ASSERT_TRUE(track->onProgramChange(at(0), 0, 0));   // Unknown selection with no known bank.
    ASSERT_TRUE(track->onProgramChange(at(0), 1, 127)); // Another channel's unknown selection.
    ASSERT_TRUE(track->onNoteOn(at(4), 9, 60, 100));
    ASSERT_TRUE(track->onControlChange(at(8), 0, 0, 5));
    ASSERT_TRUE(track->onNoteOff(at(12), 9, 60, 0));
    ASSERT_TRUE(track->onProgramChange(at(16), 0, 127)); // Unknown selection with bank MSB 5.
    ASSERT_TRUE(track->onControlChange(at(24), 0, 32, 7));
    ASSERT_TRUE(track->onProgramChange(at(32), 0, 127)); // Unknown selection with bank 5/7.
    ASSERT_TRUE(track->onSysExEvent(at(40), std::uint8_t{2}, gmReset));
    ASSERT_TRUE(track->onNoteOn(at(42), 9, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(44), 9, 36, 0));
    ASSERT_TRUE(track->onProgramChange(at(48), 0, 0)); // Select Acoustic Grand Piano after the GM reset.
    ASSERT_TRUE(track->onEndOfTrack(at(64), std::nullopt));
    track.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};

    EXPECT_EQ(sequence.getMeta().getSpec().get(), Spec::GM);
    auto host = sequence.getTrcks0().tryGetTrack(0);
    ASSERT_TRUE(host);
    EXPECT_EQ(host->get().getNumEvents(), 0);
    auto state = sequence.getInstSt().tryGetTrack(0);
    auto otherState = sequence.getInstSt().tryGetTrack(1);
    ASSERT_TRUE(state);
    ASSERT_TRUE(otherState);
    EXPECT_FALSE(sequence.getInstSt().tryGetTrack(3));
    EXPECT_EQ(state->get().getDuration(), babelwires::Rational(1, 6));

    auto it = state->get().begin();
    ASSERT_NE(it, state->get().end());
    const auto* first = it->tryAs<smf::UnknownMidiInstrumentEvent>();
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->getInstrument(), bw_music::UnknownInstruments::getUnknownInstrument(0));
    EXPECT_EQ(first->getSpec(), Spec::NONE);
    EXPECT_EQ(first->getProgram(), 0);
    EXPECT_FALSE(first->getBankMSB());
    EXPECT_FALSE(first->getBankLSB());
    ++it;
    ASSERT_NE(it, state->get().end());
    const auto* second = it->tryAs<smf::UnknownMidiInstrumentEvent>();
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(second->getInstrument(), first->getInstrument());
    EXPECT_EQ(second->getTimeSinceLastEvent(), babelwires::Rational(1, 24));
    EXPECT_EQ(second->getProgram(), 127);
    EXPECT_EQ(second->getBankMSB(), 5);
    EXPECT_FALSE(second->getBankLSB());
    ++it;
    ASSERT_NE(it, state->get().end());
    const auto* third = it->tryAs<smf::UnknownMidiInstrumentEvent>();
    ASSERT_NE(third, nullptr);
    EXPECT_EQ(third->getInstrument(), first->getInstrument());
    EXPECT_EQ(third->getBankMSB(), 5);
    EXPECT_EQ(third->getBankLSB(), 7);
    ++it;
    ASSERT_NE(it, state->get().end());
    const auto* reset = it->tryAs<bw_music::SelectInstrumentEvent>();
    ASSERT_NE(reset, nullptr);
    EXPECT_EQ(reset->getInstrument(), Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi));
    EXPECT_EQ(reset->getTimeSinceLastEvent(), babelwires::Rational(1, 48));
    EXPECT_EQ(reset->tryAs<smf::UnknownMidiInstrumentEvent>(), nullptr);
    ++it;
    ASSERT_NE(it, state->get().end());
    EXPECT_EQ(it->tryAs<bw_music::SelectInstrumentEvent>()->getInstrument(), reset->getInstrument());
    ++it;
    EXPECT_EQ(it, state->get().end());

    const auto* other = otherState->get().begin()->tryAs<smf::UnknownMidiInstrumentEvent>();
    ASSERT_NE(other, nullptr);
    EXPECT_NE(other->getInstrument(), first->getInstrument());
    EXPECT_TRUE(env.m_log.hasSubstring("Unknown MIDI instrument on channel 0"));
    EXPECT_TRUE(env.m_log.hasSubstring("spec NONE"));
    EXPECT_TRUE(env.m_log.hasSubstring("bank MSB unknown, bank LSB unknown, program 0"));
    EXPECT_TRUE(env.m_log.hasSubstring("bank MSB 5, bank LSB 7, program 127"));

    auto notes = sequence.getTrcks0().tryGetTrack(9);
    ASSERT_TRUE(notes);
    auto [pitched, pitchedEnd] = bw_music::iterateOver<bw_music::NoteOnEvent>(notes->get());
    ASSERT_NE(pitched, pitchedEnd);
    EXPECT_EQ(pitched->getPitch(), 60);
    EXPECT_EQ(++pitched, pitchedEnd);
    auto [drum, drumEnd] = bw_music::iterateOver<bw_music::PercussionOnEvent>(notes->get());
    ASSERT_NE(drum, drumEnd);
    EXPECT_EQ(drum->getInstrument(), "Bass1");
    EXPECT_EQ(++drum, drumEnd);
}

TEST(SmfInstrumentParserTest, pendingBanksCommitOnlyOnProgramChanges) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(1, 0, 96));
    auto track = consumer.onTrack(0);

    ASSERT_TRUE(track->onSysExEvent(at(0), std::nullopt, gm2Reset));
    ASSERT_TRUE(track->onProgramChange(at(0), 0, 0)); // Select Acoustic Grand Piano.
    ASSERT_TRUE(track->onNoteOn(at(1), 9, 36, 100));
    ASSERT_TRUE(track->onProgramChange(at(2), 2, 0)); // Select piano on a program-only channel.
    ASSERT_TRUE(track->onNoteOff(at(3), 9, 36, 0));
    ASSERT_TRUE(track->onControlChange(at(4), 0, 32, 1));
    ASSERT_TRUE(track->onControlChange(at(5), 9, 0, 121));
    ASSERT_TRUE(track->onNoteOn(at(6), 9, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(7), 9, 36, 0));
    ASSERT_TRUE(track->onNoteOn(at(8), 0, 60, 100));
    ASSERT_TRUE(track->onProgramChange(at(10), 9, 0)); // Commit bank 121 and switch to melodic piano.
    ASSERT_TRUE(track->onNoteOn(at(11), 9, 60, 100));
    ASSERT_TRUE(track->onNoteOff(at(12), 0, 60, 0));
    ASSERT_TRUE(track->onNoteOff(at(13), 9, 60, 0));
    ASSERT_TRUE(track->onControlChange(at(15), 9, 0, 120));
    ASSERT_TRUE(track->onProgramChange(at(16), 0, 0)); // Commit bank 121/1 and select wide piano.
    ASSERT_TRUE(track->onNoteOn(at(17), 9, 62, 100));
    ASSERT_TRUE(track->onNoteOff(at(19), 9, 62, 0));
    ASSERT_TRUE(track->onControlChange(at(20), 0, 32, 127));
    ASSERT_TRUE(track->onProgramChange(at(21), 9, 0)); // Commit bank 120 and switch back to percussion.
    ASSERT_TRUE(track->onNoteOn(at(22), 9, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(23), 9, 36, 0));
    ASSERT_TRUE(track->onProgramChange(at(24), 0, 127)); // Select an unmapped bank 121/127 address.
    ASSERT_TRUE(track->onControlChange(at(28), 0, 32, 0));
    ASSERT_TRUE(track->onProgramChange(at(32), 0, 127)); // Commit bank 121/0 and select Gunshot.
    ASSERT_TRUE(track->onControlChange(at(36), 0, 0, 120));
    ASSERT_TRUE(track->onSysExEvent(at(48), std::nullopt, gm2Reset));
    ASSERT_TRUE(track->onProgramChange(at(56), 0, 0)); // Select piano in the reset bank.
    ASSERT_TRUE(track->onEndOfTrack(at(64), std::nullopt));
    track.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};

    auto state = sequence.getInstSt().tryGetTrack(0);
    ASSERT_TRUE(state);
    auto it = state->get().begin();
    ASSERT_NE(it, state->get().end());
    EXPECT_EQ(it->tryAs<bw_music::SelectInstrumentEvent>()->getInstrument(),
              Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi));
    ++it;
    ASSERT_NE(it, state->get().end());
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 24));
    EXPECT_EQ(it->tryAs<bw_music::SelectInstrumentEvent>()->getInstrument(),
              Instrument::getIdentifierFromValue(Instrument::Value::AcGrPW));
    ++it;
    ASSERT_NE(it, state->get().end());
    const auto* unknown = it->tryAs<smf::UnknownMidiInstrumentEvent>();
    ASSERT_NE(unknown, nullptr);
    EXPECT_EQ(unknown->getSpec(), Spec::GM2);
    EXPECT_EQ(unknown->getBankMSB(), 121);
    EXPECT_EQ(unknown->getBankLSB(), 127);
    EXPECT_EQ(unknown->getProgram(), 127);
    ++it;
    ASSERT_NE(it, state->get().end());
    EXPECT_EQ(it->tryAs<bw_music::SelectInstrumentEvent>()->getInstrument(),
              Instrument::getIdentifierFromValue(Instrument::Value::Gunsho));
    ++it;
    ASSERT_NE(it, state->get().end());
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 24));
    EXPECT_EQ(it->tryAs<bw_music::SelectInstrumentEvent>()->getInstrument(),
              Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi));
    ++it;
    ASSERT_NE(it, state->get().end());
    EXPECT_EQ(it->tryAs<bw_music::SelectInstrumentEvent>()->getInstrument(),
              Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi));
    EXPECT_EQ(++it, state->get().end());

    auto programOnly = sequence.getTrcks0().tryGetTrack(2);
    ASSERT_TRUE(programOnly);
    EXPECT_EQ(programOnly->get().getNumEvents(), 0);
    auto unchanged = sequence.getInstSt().tryGetTrack(2);
    ASSERT_TRUE(unchanged);
    EXPECT_EQ(unchanged->get().getNumEvents(), 1);
    EXPECT_FALSE(sequence.getInstSt().tryGetTrack(3));
    auto drumTrack = sequence.getTrcks0().tryGetTrack(9);
    ASSERT_TRUE(drumTrack);
    int percussionCount = 0;
    for (const auto& event : bw_music::iterateOver<bw_music::PercussionOnEvent>(drumTrack->get())) {
        EXPECT_EQ(event.getInstrument(), "Bass1");
        ++percussionCount;
    }
    EXPECT_EQ(percussionCount, 3);
    int noteCount = 0;
    for (const auto& event : bw_music::iterateOver<bw_music::NoteOnEvent>(drumTrack->get())) {
        EXPECT_TRUE(event.getPitch() == 60 || event.getPitch() == 62);
        ++noteCount;
    }
    EXPECT_EQ(noteCount, 2);
}

TEST(SmfInstrumentParserTest, gm2ChannelElevenSwitchesBetweenMelodyAndPercussion) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(1, 0, 96));
    auto track = consumer.onTrack(0);

    ASSERT_TRUE(track->onSysExEvent(at(0), std::nullopt, gm2Reset));
    ASSERT_TRUE(track->onNoteOn(at(1), 10, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(2), 10, 36, 0));
    ASSERT_TRUE(track->onProgramChange(at(3), 10, 127)); // Select Gunshot in the default melodic bank.
    ASSERT_TRUE(track->onControlChange(at(4), 10, 0, 120));
    ASSERT_TRUE(track->onNoteOn(at(5), 10, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(6), 10, 36, 0));
    ASSERT_TRUE(track->onProgramChange(at(7), 10, 0)); // Commit bank 120 and switch to percussion.
    ASSERT_TRUE(track->onNoteOn(at(8), 10, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(9), 10, 36, 0));
    ASSERT_TRUE(track->onControlChange(at(10), 10, 0, 121));
    ASSERT_TRUE(track->onNoteOn(at(11), 10, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(12), 10, 36, 0));
    ASSERT_TRUE(track->onProgramChange(at(13), 10, 0)); // Commit bank 121 and switch back to piano.
    ASSERT_TRUE(track->onNoteOn(at(14), 10, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(15), 10, 36, 0));
    ASSERT_TRUE(track->onEndOfTrack(at(16), std::nullopt));
    track.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};

    const auto channel = sequence.getTrcks0().tryGetTrack(10);
    ASSERT_TRUE(channel);
    const std::array<ExpectedOnset, 5> onsets{{
        {1, false}, {5, false}, {8, true}, {11, true}, {14, false},
    }};
    expectChannelOnsets(channel->get(), onsets);
    const auto state = sequence.getInstSt().tryGetTrack(10);
    ASSERT_TRUE(state);
    EXPECT_EQ(state->get().getDuration(), babelwires::Rational(16, 384));
    ASSERT_EQ(state->get().getNumEvents(), 2);
    auto it = state->get().begin();
    const auto* first = it->tryAs<bw_music::SelectInstrumentEvent>();
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->getTimeSinceLastEvent(), babelwires::Rational(3, 384));
    EXPECT_EQ(first->getInstrument(), Instrument::getIdentifierFromValue(Instrument::Value::Gunsho));
    ++it;
    const auto* second = it->tryAs<bw_music::SelectInstrumentEvent>();
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(second->getTimeSinceLastEvent(), babelwires::Rational(10, 384));
    EXPECT_EQ(second->getInstrument(), Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi));
}

TEST(SmfInstrumentParserTest, gm2ResetRestoresChannelElevenFromPercussion) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(1, 0, 96));
    auto track = consumer.onTrack(0);

    ASSERT_TRUE(track->onSysExEvent(at(0), std::nullopt, gm2Reset));
    ASSERT_TRUE(track->onProgramChange(at(1), 10, 127)); // Select Gunshot in the default melodic bank.
    ASSERT_TRUE(track->onControlChange(at(2), 10, 0, 120));
    ASSERT_TRUE(track->onProgramChange(at(3), 10, 0)); // Commit bank 120 and switch to percussion.
    ASSERT_TRUE(track->onNoteOn(at(4), 10, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(5), 10, 36, 0));
    ASSERT_TRUE(track->onControlChange(at(6), 10, 32, 1));
    ASSERT_TRUE(track->onSysExEvent(at(8), std::nullopt, gm2Reset));
    ASSERT_TRUE(track->onNoteOn(at(9), 10, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(10), 10, 36, 0));
    ASSERT_TRUE(track->onProgramChange(at(11), 10, 0)); // Select piano using the reset bank 121/0.
    ASSERT_TRUE(track->onNoteOn(at(12), 10, 36, 100));
    ASSERT_TRUE(track->onNoteOff(at(13), 10, 36, 0));
    ASSERT_TRUE(track->onEndOfTrack(at(16), std::nullopt));
    track.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};

    const auto channel = sequence.getTrcks0().tryGetTrack(10);
    ASSERT_TRUE(channel);
    const std::array<ExpectedOnset, 3> onsets{{{4, true}, {9, false}, {12, false}}};
    expectChannelOnsets(channel->get(), onsets);
    const auto state = sequence.getInstSt().tryGetTrack(10);
    ASSERT_TRUE(state);
    EXPECT_EQ(state->get().getDuration(), babelwires::Rational(16, 384));
    ASSERT_EQ(state->get().getNumEvents(), 3);
    auto it = state->get().begin();
    const auto* first = it->tryAs<bw_music::SelectInstrumentEvent>();
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->getTimeSinceLastEvent(), babelwires::Rational(1, 384));
    EXPECT_EQ(first->getInstrument(), Instrument::getIdentifierFromValue(Instrument::Value::Gunsho));
    ++it;
    const auto* reset = it->tryAs<bw_music::SelectInstrumentEvent>();
    ASSERT_NE(reset, nullptr);
    EXPECT_EQ(reset->getTimeSinceLastEvent(), babelwires::Rational(7, 384));
    EXPECT_EQ(reset->getInstrument(), Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi));
    ++it;
    const auto* afterReset = it->tryAs<bw_music::SelectInstrumentEvent>();
    ASSERT_NE(afterReset, nullptr);
    EXPECT_EQ(afterReset->getTimeSinceLastEvent(), babelwires::Rational(3, 384));
    EXPECT_EQ(afterReset->getInstrument(), Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi));
}

TEST(SmfInstrumentParserTest, resetsInitializeStandardDefaultsAndKeepChannelNinePercussionOnProgramChange) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    struct Case {
        Spec m_spec;
        std::span<const std::uint8_t> m_reset;
    };
    const Case cases[]{{Spec::GM, gmReset}, {Spec::GM2, gm2Reset}, {Spec::GS, gsReset}, {Spec::XG, xgReset}};
    for (const auto& test : cases) {
        SCOPED_TRACE(static_cast<int>(test.m_spec));
        smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
        ASSERT_TRUE(consumer.onSequenceStart(1, 0, 96));
        auto track = consumer.onTrack(0);
        ASSERT_TRUE(track->onSysExEvent(at(0), std::nullopt, test.m_reset));
        ASSERT_TRUE(track->onProgramChange(at(1), 0, 127)); // Select Gunshot.
        ASSERT_TRUE(track->onProgramChange(at(2), 9, 0));   // Keep the default percussion kit.
        ASSERT_TRUE(track->onNoteOn(at(3), 9, 36, 100));
        ASSERT_TRUE(track->onNoteOff(at(4), 9, 36, 0));
        ASSERT_TRUE(track->onEndOfTrack(at(5), std::nullopt));
        track.reset();
        ASSERT_TRUE(consumer.finalize());
        auto result = consumer.getResult();
        smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};
        EXPECT_EQ(sequence.getMeta().getSpec().get(), test.m_spec);
        EXPECT_FALSE(sequence.getInstSt().tryGetTrack(3));
        EXPECT_FALSE(sequence.getInstSt().tryGetTrack(9));
        auto state = sequence.getInstSt().tryGetTrack(0);
        ASSERT_TRUE(state);
        ASSERT_EQ(state->get().getNumEvents(), 1);
        const auto* selection = state->get().begin()->tryAs<bw_music::SelectInstrumentEvent>();
        ASSERT_NE(selection, nullptr);
        EXPECT_EQ(selection->getInstrument(), Instrument::getIdentifierFromValue(Instrument::Value::Gunsho));
        auto channel9 = sequence.getTrcks0().tryGetTrack(9);
        ASSERT_TRUE(channel9);
        auto [drum, end] = bw_music::iterateOver<bw_music::PercussionOnEvent>(channel9->get());
        ASSERT_NE(drum, end);
        EXPECT_EQ(drum->getInstrument(), "Bass1");
        EXPECT_EQ(++drum, end);
    }
}

TEST(SmfInstrumentParserTest, gsRhythmModeUsesActiveProgramRatherThanPendingBank) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(1, 0, 96));
    auto track = consumer.onTrack(0);
    const std::array<std::uint8_t, 10> rhythmOn{0x41, 0x10, 0x42, 0x12, 0x40, 0x11, 0x15, 2, 0x18, 0xf7};
    ASSERT_TRUE(track->onSysExEvent(at(0), std::nullopt, gsReset));
    ASSERT_TRUE(track->onProgramChange(at(1), 0, 8)); // Select Celesta; program 8 selects the Room kit in rhythm mode.
    ASSERT_TRUE(track->onControlChange(at(2), 0, 0, 1));
    ASSERT_TRUE(track->onSysExEvent(at(3), std::nullopt, rhythmOn));
    ASSERT_TRUE(track->onNoteOn(at(4), 0, 41, 100));
    ASSERT_TRUE(track->onNoteOff(at(5), 0, 41, 0));
    ASSERT_TRUE(track->onEndOfTrack(at(6), std::nullopt));
    track.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};
    auto channel = sequence.getTrcks0().tryGetTrack(0);
    ASSERT_TRUE(channel);
    auto [event, end] = bw_music::iterateOver<bw_music::PercussionOnEvent>(channel->get());
    ASSERT_NE(event, end);
    EXPECT_EQ(event->getInstrument(), "RLwTm2");
    EXPECT_EQ(++event, end);
}

TEST(SmfInstrumentParserTest, sharedChannelResetAfterSourceTrackEndsAndEqualTimeSelections) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::SmfConsumer consumer(env.m_projectContext, env.m_log);
    ASSERT_TRUE(consumer.onSequenceStart(3, 1, 96));
    auto conductor = consumer.onTrack(0);
    auto first = consumer.onTrack(1);
    auto second = consumer.onTrack(2);
    ASSERT_TRUE(conductor->onSysExEvent(at(0), std::nullopt, gmReset));
    ASSERT_TRUE(first->onProgramChange(at(10), 0, 1)); // Select Bright Acoustic Piano, replaced at the same time.
    ASSERT_TRUE(second->onControlChange(at(10), 0, 0, 1));
    ASSERT_TRUE(second->onProgramChange(at(10), 0, 127)); // Unknown bank 1/0 selection wins the tie.
    ASSERT_TRUE(second->onControlChange(at(12), 0, 0, 0));
    ASSERT_TRUE(second->onProgramChange(at(12), 0, 127)); // Commit bank 0/0 and select Gunshot.
    ASSERT_TRUE(first->onEndOfTrack(at(20), std::nullopt));
    first.reset();
    ASSERT_TRUE(second->onEndOfTrack(at(30), std::nullopt));
    second.reset();
    ASSERT_TRUE(conductor->onSysExEvent(at(96), std::nullopt, gmReset));
    ASSERT_TRUE(conductor->onEndOfTrack(at(192), std::nullopt));
    conductor.reset();
    ASSERT_TRUE(consumer.finalize());
    auto result = consumer.getResult();
    smf::SmfSequence::ConstInstance sequence{result->getChild(0)->as<babelwires::ValueTreeNode>()};
    auto state = sequence.getInstSt().tryGetTrack(0);
    ASSERT_TRUE(state);
    EXPECT_EQ(state->get().getDuration(), babelwires::Rational(1, 4));
    auto it = state->get().begin();
    ASSERT_NE(it, state->get().end());
    const auto* unknown = it->tryAs<smf::UnknownMidiInstrumentEvent>();
    ASSERT_NE(unknown, nullptr);
    EXPECT_EQ(unknown->getProgram(), 127);
    EXPECT_EQ(unknown->getBankMSB(), 1);
    ++it;
    ASSERT_NE(it, state->get().end());
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(2, 384));
    EXPECT_EQ(it->tryAs<bw_music::SelectInstrumentEvent>()->getInstrument(),
              Instrument::getIdentifierFromValue(Instrument::Value::Gunsho));
    ++it;
    ASSERT_NE(it, state->get().end());
    EXPECT_EQ(it->tryAs<bw_music::SelectInstrumentEvent>()->getInstrument(),
              Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi));
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(84, 384));
    EXPECT_EQ(++it, state->get().end());
    EXPECT_FALSE(sequence.getTrcks1().getEntry(0).tryGetTrack(0));
    ASSERT_TRUE(sequence.getTrcks1().getEntry(1).tryGetTrack(0));
    ASSERT_TRUE(sequence.getTrcks1().getEntry(2).tryGetTrack(0));
}

TEST(SmfInstrumentParserTest, unknownSelectionEqualityHashAndTrackCloning) {
    testUtils::TestEnvironment env;
    const smf::UnknownMidiInstrumentEvent original(0, 0, Spec::NONE, 127, 5, std::nullopt);
    const smf::UnknownMidiInstrumentEvent same(0, 0, Spec::NONE, 127, 5, std::nullopt);
    const smf::UnknownMidiInstrumentEvent otherSpec(0, 0, Spec::GM, 127, 5, std::nullopt);
    const smf::UnknownMidiInstrumentEvent otherProgram(0, 0, Spec::NONE, 126, 5, std::nullopt);
    const smf::UnknownMidiInstrumentEvent otherMsb(0, 0, Spec::NONE, 127, 6, std::nullopt);
    const smf::UnknownMidiInstrumentEvent otherLsb(0, 0, Spec::NONE, 127, 5, 0);
    const smf::UnknownMidiInstrumentEvent otherPlaceholder(0, 15, Spec::NONE, 127, 5, std::nullopt);
    EXPECT_EQ(original.getInstrument(), bw_music::UnknownInstruments::getUnknownInstrument(0));
    EXPECT_EQ(otherPlaceholder.getInstrument(), bw_music::UnknownInstruments::getUnknownInstrument(15));
    EXPECT_EQ(original, same);
    EXPECT_EQ(original.getHash(), same.getHash());
    for (const auto* other : {&otherSpec, &otherProgram, &otherMsb, &otherLsb, &otherPlaceholder}) {
        EXPECT_NE(original, *other);
        EXPECT_NE(original.getHash(), other->getHash());
    }
    bw_music::TrackBuilder builder;
    builder.addEvent(original);
    const bw_music::Track track = builder.finishAndGetTrack();
    const bw_music::Track copy = track;
    ASSERT_EQ(track, copy);
    const auto* cloned = copy.begin()->tryAs<smf::UnknownMidiInstrumentEvent>();
    ASSERT_NE(cloned, nullptr);
    EXPECT_EQ(*cloned, original);
    EXPECT_FALSE(cloned->getBankLSB());

    const bw_music::SelectInstrumentEvent known(0, "AcGrPi");
    const auto checkLastWins = [](const bw_music::TrackEvent& first, const bw_music::TrackEvent& last) {
        bw_music::TrackBuilder builder;
        builder.addEvent(first);
        builder.addEvent(last);
        const bw_music::Track track = builder.finishAndGetTrack();
        ASSERT_EQ(track.getNumEvents(), 1);
        EXPECT_EQ(*track.begin(), last);
    };
    checkLastWins(known, original);
    checkLastWins(original, known);
    checkLastWins(original, otherLsb);
    checkLastWins(otherLsb, original);
}

TEST(SmfInstrumentParserTest, existingFixturesExerciseUnmarkedProgramsAndGm2SfxWireNumber) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    {
        auto file = babelwires::FileDataSource::open("test-all-gm-sounds-no-gm-reset.mid");
        ASSERT_TRUE(file);
        auto parsed = smf::parseSmfSequence(*file, env.m_projectContext, env.m_log);
        ASSERT_TRUE(parsed);
        ASSERT_TRUE(file->close());
        smf::SmfSequence::ConstInstance sequence{(*parsed)->getChild(0)->as<babelwires::ValueTreeNode>()};
        EXPECT_EQ(sequence.getMeta().getSpec().get(), Spec::NONE);
        auto state = sequence.getInstSt().tryGetTrack(0);
        ASSERT_TRUE(state);
        int program = 0;
        for (const auto& event : bw_music::iterateOver<smf::UnknownMidiInstrumentEvent>(state->get())) {
            EXPECT_EQ(event.getProgram(), program++);
            EXPECT_FALSE(event.getBankMSB());
            EXPECT_FALSE(event.getBankLSB());
        }
        EXPECT_EQ(program, 128);
    }
    {
        auto file = babelwires::FileDataSource::open("test-gm2-doggy-78-00-38-4c.mid");
        ASSERT_TRUE(file);
        auto parsed = smf::parseSmfSequence(*file, env.m_projectContext, env.m_log);
        ASSERT_TRUE(parsed);
        ASSERT_TRUE(file->close());
        smf::SmfSequence::ConstInstance sequence{(*parsed)->getChild(0)->as<babelwires::ValueTreeNode>()};
        auto channel = sequence.getTrcks0().tryGetTrack(0);
        ASSERT_TRUE(channel);
        auto [event, end] = bw_music::iterateOver<bw_music::PercussionOnEvent>(channel->get());
        ASSERT_NE(event, end);
        EXPECT_EQ(event->getInstrument(), "Gallop");
    }
}

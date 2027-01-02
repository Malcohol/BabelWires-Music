#include <gtest/gtest.h>

#include <Smf/Parsing/smfByteParser.hpp>
#include <Smf/Parsing/smfEventConsumer.hpp>
#include <Smf/libRegistration.hpp>
#include <Smf/smfCommon.hpp>
#include <Smf/smfFormat.hpp>
#include <Smf/smfParser.hpp>
#include <Smf/smfWriter.hpp>
#include <Smf/unknownMidiInstrumentEvent.hpp>

#include <MusicLib/Instruments/builtInInstruments.hpp>
#include <MusicLib/Types/Track/TrackEvents/expressionEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/instrumentEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/keySignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/metronomeIntervalEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/notePressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/notationRateEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/panEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/percussionEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/pitchBendEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/pressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/selectInstrumentEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/sustainEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/textEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/timeSignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/volumeEvent.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/Utilities/filteredTrackIterator.hpp>
#include <MusicLib/libRegistration.hpp>

#include <BabelWiresLib/Instance/arrayTypeInstance.hpp>
#include <BabelWiresLib/Types/File/fileTypeT.hpp>

#include <BaseLib/IO/bufferDataSource.hpp>
#include <BaseLib/IO/fileDataSource.hpp>

#include <Tests/TestUtils/seqTestUtils.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <Tests/TestUtils/tempFilePath.hpp>

#include <algorithm>
#include <array>
#include <iterator>
#include <memory>
#include <optional>
#include <sstream>
#include <vector>

using bw_music::operator""_mmv16;

TEST(SmfSaveLoadTest, cMajorScale) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    testUtils::TempFilePath tempFile("cMajor.mid");

    const std::vector<bw_music::Pitch> pitches{60, 62, 64, 65, 67, 69, 71, 72};
    {
        babelwires::ValueTreeRoot smfFeature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                             babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                 testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();

        babelwires::FileTypeT<smf::SmfSequence>::Instance smfSequence{smfFeature};
        smf::SmfSequence::Instance smfType = smfSequence.getConts();
        auto tracks = smfType.getTrcks0();
        auto track2 = tracks.activateAndGetTrack(2);

        bw_music::TrackBuilder track;
        testUtils::addSimpleNotes(pitches, track);
        track2.set(track.finishAndGetTrack());

        std::ofstream os = tempFile.openForWriting(std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, smfFeature, os);
        ASSERT_TRUE(os);
    }

    {
        auto midiFileResult = babelwires::FileDataSource::open(tempFile);
        ASSERT_TRUE(midiFileResult.has_value());
        auto midiFile = std::move(*midiFileResult);

        auto result = smf::parseSmfSequence(midiFile, testEnvironment.m_projectContext, testEnvironment.m_log);
        ASSERT_TRUE(midiFile.close().has_value());
        ASSERT_TRUE(result.has_value());
        const auto& feature = *result;
        smf::SmfSequence::ConstInstance smfSequence{feature->getChild(0)->as<babelwires::ValueTreeNode>()};
        ASSERT_EQ(smfSequence.getInstanceType().getIndexOfTag(smfSequence.getSelectedTag()), 0);

        auto tracks = smfSequence.getTrcks0();
        EXPECT_EQ(tracks->getNumChildren(), 1);

        auto track2 = tracks.tryGetTrack(2);
        ASSERT_TRUE(track2);

        testUtils::testSimpleNotes(pitches, track2->get());
    }
}

namespace {

    enum MetadataFlags { HAS_SEQUENCE_NAME = 0b001, HAS_COPYRIGHT = 0b010, HAS_TEMPO = 0b100 };

    void addMetadata(smf::SmfSequence::Instance& smfType, std::uint8_t flags) {
        auto metadata = smfType.getMeta();

        if (flags & HAS_SEQUENCE_NAME) {
            metadata.activateAndGetName().set(u8"Test Sequence Name");
        }
        if (flags & HAS_COPYRIGHT) {
            metadata.activateAndGetCopyR().set(u8"(C)2021 Test Copyright");
        }
        if (flags & HAS_TEMPO) {
            bw_music::TrackBuilder globalTrack;
            globalTrack.addEvent(bw_music::TempoEvent(0, 100.0));
            smfType.getGlobal().set(globalTrack.finishAndGetTrack());
        }
    }

    void checkMetadata(const smf::SmfSequence::ConstInstance& smfType, std::uint8_t flags) {
        const auto& metadata = smfType.getMeta();

        if (flags & HAS_SEQUENCE_NAME) {
            ASSERT_TRUE(metadata.tryGetName());
            EXPECT_EQ(metadata.tryGetName()->get(), u8"Test Sequence Name");
        }
        if (flags & HAS_COPYRIGHT) {
            ASSERT_TRUE(metadata.tryGetCopyR());
            EXPECT_EQ(metadata.tryGetCopyR()->get(), u8"(C)2021 Test Copyright");
        }
        if (flags & HAS_TEMPO) {
            ASSERT_TRUE(metadata.tryGetITempo());
            EXPECT_EQ(metadata.tryGetITempo()->get(), babelwires::Fixed(10000, 2));

            const auto& globalTrack = smfType.getGlobal().get();
            auto [tempoBegin, tempoEnd] = bw_music::iterateOver<bw_music::TempoEvent>(globalTrack);
            ASSERT_NE(tempoBegin, tempoEnd);
            EXPECT_DOUBLE_EQ(tempoBegin->getBpm(), 100.0);
            ++tempoBegin;
            EXPECT_EQ(tempoBegin, tempoEnd);
        }
    }
} // namespace

namespace {
    bw_music::Track makeChannelVoiceCoverageTrack() {
        bw_music::TrackBuilder track;
        track.addEvent(bw_music::NoteOnEvent(0, 60, bw_music::MinMaxValue16::assertFromUnsigned<7>(100u)));
        track.addEvent(bw_music::NotePressureEvent(babelwires::Rational(1, 16), 60,
                                                   bw_music::ControllerStorage::assertFromUnsigned<7>(96u)));
        track.addEvent(bw_music::PanEvent(babelwires::Rational(1, 16),
                                          bw_music::CentredControllerStorage::assertFromUnsigned<14>(0x2a55u)));
        track.addEvent(bw_music::VolumeEvent(babelwires::Rational(1, 16),
                                             bw_music::ControllerStorage::assertFromUnsigned<14>(0x3123u)));
        track.addEvent(bw_music::ExpressionEvent(babelwires::Rational(1, 16),
                                                 bw_music::ControllerStorage::assertFromUnsigned<7>(0u)));
        track.addEvent(bw_music::ExpressionEvent(babelwires::Rational(1, 16),
                                                 bw_music::ControllerStorage::assertFromUnsigned<14>(0x2000u)));
        track.addEvent(bw_music::ExpressionEvent(babelwires::Rational(1, 16),
                                                 bw_music::ControllerStorage::assertFromUnsigned<14>(0x1f7au)));
        track.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 16),
                                              bw_music::ControllerStorage::assertFromUnsigned<7>(127u)));
        track.addEvent(bw_music::PitchBendEvent(babelwires::Rational(1, 16),
                                                bw_music::CentredControllerStorage::assertFromUnsigned<14>(0u)));
        track.addEvent(bw_music::PressureEvent(babelwires::Rational(1, 16),
                                               bw_music::ControllerStorage::assertFromUnsigned<7>(127u)));
        track.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 16),
                                              bw_music::ControllerStorage::assertFromUnsigned<7>(0u)));
        track.addEvent(bw_music::PitchBendEvent(babelwires::Rational(1, 16),
                                                bw_music::CentredControllerStorage::assertFromUnsigned<14>(0x3fffu)));
        track.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 16), 60,
                                              bw_music::MinMaxValue16::assertFromUnsigned<7>(60u)));
        return track.finishAndGetTrack();
    }

    template <typename EVENT>
    void expectSameFilteredEvents(const bw_music::Track& expected, const bw_music::Track& actual) {
        auto [expectedIt, expectedEnd] = bw_music::iterateOver<EVENT>(expected);
        auto [actualIt, actualEnd] = bw_music::iterateOver<EVENT>(actual);
        while (expectedIt != expectedEnd) {
            ASSERT_NE(actualIt, actualEnd);
            EXPECT_TRUE(*expectedIt == *actualIt);
            ++expectedIt;
            ++actualIt;
        }
        EXPECT_EQ(actualIt, actualEnd);
    }

    void expectChannelVoiceSplit(const bw_music::Track& expected, const bw_music::Track& notes,
                                 const bw_music::Track& instrumentState) {
        EXPECT_EQ(notes.getNumEvents(), 3);
        EXPECT_EQ(instrumentState.getNumEvents(), 10);
        EXPECT_EQ(notes.getDuration(), expected.getDuration());
        EXPECT_EQ(instrumentState.getDuration(), expected.getDuration());
        expectSameFilteredEvents<bw_music::NoteEvent>(expected, notes);
        expectSameFilteredEvents<bw_music::InstrumentEvent>(expected, instrumentState);
    }

    struct RecordedControl {
        std::uint16_t m_track;
        /// The number of ticks since the start of the track.
        std::uint64_t m_ticks;
        std::uint8_t m_channel;
        std::uint8_t m_controller;
        std::uint8_t m_value;
    };

    struct RecordedTempo {
        std::uint16_t m_track;
        std::uint64_t m_ticks;
    };

    struct RecordedKeySignature {
        std::uint16_t m_track;
        std::uint64_t m_ticks;
        std::uint8_t m_accidentals;
        smf::SmfTrackEventConsumer::KeySignatureMode m_mode;
    };

    struct RecordedTimeSignature {
        std::uint16_t m_track;
        std::uint64_t m_ticks;
        std::uint8_t m_numerator;
        std::uint8_t m_denominatorPower;
        std::uint8_t m_clocksPerClick;
        std::uint8_t m_notesPerQuarter;
    };

    struct RecordedMidiEvent {
        enum class Kind { Control, Program, NoteOn, NoteOff, SysEx };
        Kind m_kind;
        std::uint16_t m_track;
        std::uint64_t m_ticks;
        std::uint8_t m_channel = 0;
        std::uint8_t m_data1 = 0;
        std::uint8_t m_data2 = 0;
        std::vector<std::uint8_t> m_sysex;
    };

    class SmfEventRecorder : public smf::SmfEventConsumer {
        class TrackConsumer : public smf::SmfTrackEventConsumer {
          public:
            TrackConsumer(SmfEventRecorder& owner, std::uint16_t track)
                : m_owner(owner)
                , m_track(track) {}

            babelwires::ResultT<EventHandlingResult> onControlChange(TimeInfo time, std::uint8_t channel,
                                                                     std::uint8_t controller,
                                                                     std::uint8_t value) override {
                m_owner.m_controls.push_back({m_track, time.m_ticksSinceTrackStart, channel, controller, value});
                m_owner.m_events.push_back({RecordedMidiEvent::Kind::Control, m_track, time.m_ticksSinceTrackStart,
                                            channel, controller, value});
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult> onProgramChange(TimeInfo time, std::uint8_t channel,
                                                                     std::uint8_t program) override {
                m_owner.m_events.push_back(
                    {RecordedMidiEvent::Kind::Program, m_track, time.m_ticksSinceTrackStart, channel, program});
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult> onNoteOn(TimeInfo time, std::uint8_t channel, std::uint8_t pitch,
                                                              std::uint8_t velocity) override {
                m_owner.m_events.push_back(
                    {RecordedMidiEvent::Kind::NoteOn, m_track, time.m_ticksSinceTrackStart, channel, pitch, velocity});
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult> onNoteOff(TimeInfo time, std::uint8_t channel, std::uint8_t pitch,
                                                               std::uint8_t velocity) override {
                m_owner.m_events.push_back(
                    {RecordedMidiEvent::Kind::NoteOff, m_track, time.m_ticksSinceTrackStart, channel, pitch, velocity});
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult> onSysExEvent(TimeInfo time,
                                                                  std::optional<std::uint8_t>,
                                                                  std::span<const std::uint8_t> data) override {
                RecordedMidiEvent event{RecordedMidiEvent::Kind::SysEx, m_track, time.m_ticksSinceTrackStart};
                event.m_sysex.assign(data.begin(), data.end());
                m_owner.m_events.push_back(std::move(event));
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult> onEndOfTrack(TimeInfo time, std::optional<std::uint8_t>) override {
                m_owner.m_endTicks[m_track] = time.m_ticksSinceTrackStart;
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult> onTempoEvent(TimeInfo time, std::optional<std::uint8_t>,
                                                                  std::uint32_t) override {
                m_owner.m_tempos.push_back({m_track, time.m_ticksSinceTrackStart});
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult> onKeySignature(TimeInfo time, std::optional<std::uint8_t>,
                                                                     std::uint8_t accidentals,
                                                                     KeySignatureMode mode) override {
                m_owner.m_keySignatures.push_back({m_track, time.m_ticksSinceTrackStart, accidentals, mode});
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult> onTimeSignature(TimeInfo time, std::optional<std::uint8_t>,
                                                                     std::uint8_t numerator,
                                                                     std::uint8_t denominatorPower,
                                                                     std::uint8_t clocksPerClick,
                                                                     std::uint8_t notesPerQuarter) override {
                m_owner.m_timeSignatures.push_back({m_track, time.m_ticksSinceTrackStart, numerator, denominatorPower,
                                                    clocksPerClick, notesPerQuarter});
                return EventHandlingResult::AccumulateTime;
            }

          private:
            SmfEventRecorder& m_owner;
            std::uint16_t m_track;
        };

      public:
        babelwires::Result onSequenceStart(std::uint16_t numTracks, std::uint16_t, std::uint16_t division) override {
            m_division = division;
            m_endTicks.resize(numTracks);
            return {};
        }

        std::unique_ptr<smf::SmfTrackEventConsumer> onTrack(std::uint16_t track) override {
            return std::make_unique<TrackConsumer>(*this, track);
        }

        bw_music::Duration timeOf(std::uint64_t ticks) const {
            return bw_music::Duration(ticks, m_division * 4);
        }

        std::uint16_t m_division = 0;
        std::vector<RecordedControl> m_controls;
        std::vector<RecordedTempo> m_tempos;
        std::vector<RecordedKeySignature> m_keySignatures;
        std::vector<RecordedTimeSignature> m_timeSignatures;
        std::vector<RecordedMidiEvent> m_events;
        std::vector<std::uint64_t> m_endTicks;
    };

    bw_music::Track makeAllPitchesTrack() {
        bw_music::TrackBuilder track;
        for (unsigned int pitch = 0; pitch < 128; ++pitch) {
            track.addEvent(bw_music::NoteOnEvent(pitch == 0 ? 1 : 0, pitch));
        }
        for (unsigned int pitch = 0; pitch < 128; ++pitch) {
            track.addEvent(bw_music::NoteOffEvent(pitch == 0 ? bw_music::Duration(1, 4) : bw_music::Duration(0), pitch));
        }
        return track.finishAndGetTrack();
    }
} // namespace

TEST(SmfSaveLoadTest, cMajorScaleWithMetadata) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    const std::vector<bw_music::Pitch> pitches{60, 62, 64, 65, 67, 69, 71, 72};

    for (std::uint8_t metadata = 0; metadata < 8; ++metadata) {
        testUtils::TempFilePath tempFile("cMajorWithMetadata.mid", metadata);
        {
            babelwires::ValueTreeRoot smfFeature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                                 babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                     testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
            smfFeature.setToDefault();

            smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};

            addMetadata(smfType, metadata);

            auto tracks = smfType.getTrcks0();
            auto track2 = tracks.activateAndGetTrack(2);

            bw_music::TrackBuilder track;
            testUtils::addSimpleNotes(pitches, track);
            track2.set(track.finishAndGetTrack());

            std::ofstream os = tempFile.openForWriting(std::ios_base::binary);
            smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, smfFeature, os);
            ASSERT_TRUE(os);
        }

        auto midiFileResult = babelwires::FileDataSource::open(tempFile);
        ASSERT_TRUE(midiFileResult.has_value());
        auto midiFile = std::move(*midiFileResult);

        auto result = smf::parseSmfSequence(midiFile, testEnvironment.m_projectContext, testEnvironment.m_log);
        ASSERT_TRUE(midiFile.close().has_value());
        ASSERT_TRUE(result.has_value());
        const auto& feature = *result;

        smf::SmfSequence::ConstInstance smfSequence{feature->getChild(0)->as<babelwires::ValueTreeNode>()};
        ASSERT_EQ(smfSequence.getInstanceType().getIndexOfTag(smfSequence.getSelectedTag()), 0);

        checkMetadata(smfSequence, metadata);

        auto tracks = smfSequence.getTrcks0();
        EXPECT_EQ(tracks->getNumChildren(), 1);

        auto track2 = tracks.tryGetTrack(2);
        ASSERT_TRUE(track2);

        testUtils::testSimpleNotes(pitches, track2->get());
    }
}

namespace {
    const std::vector<bw_music::Pitch> chordPitches[3] = {
        {60, 62, 64, 65, 67, 69, 71, 72}, {64, 65, 67, 69, 71, 72, 74, 76}, {67, 69, 71, 72, 74, 76, 77, 79}};
}

TEST(SmfSaveLoadTest, format0Chords) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));
    testUtils::TempFilePath tempFile("format0Chords.mid");

    {
        babelwires::ValueTreeRoot smfFeature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                             babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                 testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();

        smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};
        auto tracks = smfType.getTrcks0();

        for (int i = 0; i < 3; ++i) {
            auto trackI = tracks.activateAndGetTrack(i);
            bw_music::TrackBuilder track;
            testUtils::addSimpleNotes(chordPitches[i], track);
            trackI.set(track.finishAndGetTrack());
        }

        std::ofstream os = tempFile.openForWriting(std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, smfFeature, os);
        ASSERT_TRUE(os);
    }

    {
        auto midiFileResult = babelwires::FileDataSource::open(tempFile);
        ASSERT_TRUE(midiFileResult.has_value());
        auto midiFile = std::move(*midiFileResult);

        auto result = smf::parseSmfSequence(midiFile, testEnvironment.m_projectContext, testEnvironment.m_log);
        ASSERT_TRUE(midiFile.close().has_value());
        ASSERT_TRUE(result.has_value());
        const auto& feature = *result;

        smf::SmfSequence::ConstInstance smfSequence{feature->getChild(0)->as<babelwires::ValueTreeNode>()};
        ASSERT_EQ(smfSequence.getInstanceType().getIndexOfTag(smfSequence.getSelectedTag()), 0);

        auto tracks = smfSequence.getTrcks0();
        EXPECT_EQ(tracks->getNumChildren(), 3);

        for (int i = 0; i < 3; ++i) {
            auto trackI = tracks.tryGetTrack(i);
            ASSERT_TRUE(trackI);
            testUtils::testSimpleNotes(chordPitches[i], trackI->get());
        }
    }
}

TEST(SmfSaveLoadTest, format1Chords) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));
    testUtils::TempFilePath tempFile("format1Chords.mid");

    const char* trackName[3] = {"ch0", "ch1", "ch2"};

    {
        babelwires::ValueTreeRoot smfFeature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                             babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                 testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();

        smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};

        smfType.selectTag("SMF1");
        auto tracks = smfType.getTrcks1();
        ASSERT_TRUE(tracks.setSize(3));

        for (int i = 0; i < 3; ++i) {
            bw_music::TrackBuilder track;
            testUtils::addSimpleNotes(chordPitches[i], track);
            tracks.getEntry(i).activateAndGetTrack(i).set(track.finishAndGetTrack());
        }

        std::ofstream os = tempFile.openForWriting(std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, smfFeature, os);
        ASSERT_TRUE(os);
    }

    {
        auto midiFileResult = babelwires::FileDataSource::open(tempFile);
        ASSERT_TRUE(midiFileResult.has_value());
        auto midiFile = std::move(*midiFileResult);

        auto result = smf::parseSmfSequence(midiFile, testEnvironment.m_projectContext, testEnvironment.m_log);
        ASSERT_TRUE(midiFile.close().has_value());
        ASSERT_TRUE(result.has_value());
        const auto& feature = *result;

        smf::SmfSequence::ConstInstance smfSequence{feature->getChild(0)->as<babelwires::ValueTreeNode>()};
        ASSERT_EQ(smfSequence.getInstanceType().getIndexOfTag(smfSequence.getSelectedTag()), 1);

        auto tracks = smfSequence.getTrcks1();
        ASSERT_EQ(tracks.getSize(), 3);

        for (int i = 0; i < 3; ++i) {
            auto track = tracks.getEntry(i).tryGetTrack(i);
            ASSERT_TRUE(track);
            testUtils::testSimpleNotes(chordPitches[i], track->get());
        }
    }
}

TEST(SmfSaveLoadTest, keySignaturesRoundTripWithTempoInBothFormats) {
    using Accidentals = bw_music::KeySignatureAccidentalsEnum::Value;
    using Mode = bw_music::KeySignatureModeEnum::Value;
    using MidiMode = smf::SmfTrackEventConsumer::KeySignatureMode;
    const std::array accidentals{
        Accidentals::Flat7, Accidentals::Flat6, Accidentals::Flat5, Accidentals::Flat4, Accidentals::Flat3,
        Accidentals::Flat2, Accidentals::Flat1, Accidentals::Naturl, Accidentals::Sharp1, Accidentals::Sharp2,
        Accidentals::Sharp3, Accidentals::Sharp4, Accidentals::Sharp5, Accidentals::Sharp6, Accidentals::Sharp7};

    for (const int format : {0, 1}) {
        SCOPED_TRACE(format);
        testUtils::TestEnvironment env;
        bw_music::registerLib(env.m_projectContext);
        ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
        std::string bytes;
        bw_music::Track expectedGlobal;
        {
            babelwires::ValueTreeRoot feature(env.m_projectContext.get<babelwires::TypeSystem>(),
                                              babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                  env.m_projectContext.get<babelwires::TypeSystem>()));
            feature.setToDefault();
            smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
            if (format == 1) {
                sequence.selectTag("SMF1");
                ASSERT_TRUE(sequence.getTrcks1().setSize(1));
            }

            bw_music::TrackBuilder global;
            global.addEvent(bw_music::TempoEvent(0, 100.0));
            for (const auto mode : {Mode::Major, Mode::Minor}) {
                for (std::size_t i = 0; i < accidentals.size(); ++i) {
                    global.addEvent(bw_music::KeySignatureEvent(babelwires::Rational(1, 16), {accidentals[i], mode}));
                    if ((mode == Mode::Major) && (i == 7)) {
                        global.addEvent(bw_music::TempoEvent(babelwires::Rational(1, 32), 120.0));
                    }
                }
            }
            expectedGlobal = global.finishAndGetTrack();
            sequence.getGlobal().set(bw_music::Track(expectedGlobal));

            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
            ASSERT_TRUE(output);
            bytes = output.str();
        }

        babelwires::BufferDataSource rawSource(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser byteParser(rawSource, recorder, env.m_log);
        ASSERT_TRUE(byteParser.parse());
        ASSERT_EQ(recorder.m_keySignatures.size(), 30);
        for (std::size_t i = 0; i < recorder.m_keySignatures.size(); ++i) {
            const auto& key = recorder.m_keySignatures[i];
            EXPECT_EQ(key.m_track, 0);
            EXPECT_EQ(key.m_accidentals, static_cast<std::uint8_t>(static_cast<int>(i % 15) - 7));
            EXPECT_EQ(key.m_mode, (i < 15) ? MidiMode::Major : MidiMode::Minor);
            const auto expectedTime =
                babelwires::Rational(i + 1, 16) + ((i > 7) ? babelwires::Rational(1, 32) : babelwires::Rational(0));
            EXPECT_EQ(recorder.timeOf(key.m_ticks), expectedTime);
        }

        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
        ASSERT_TRUE(result) << result.error().toString();
        smf::SmfSequence::ConstInstance loaded{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
        EXPECT_EQ(loaded.getGlobal().get(), expectedGlobal);
    }
}

TEST(SmfSaveLoadTest, timeSignaturesRoundTripInBothFormats) {
    const std::array signatures{
        bw_music::TimeSignature{4, 2}, bw_music::TimeSignature{6, 3},
        bw_music::TimeSignature{255, 8}, bw_music::TimeSignature{3, 0}};
    const std::array notationRates{babelwires::Rational(1), babelwires::Rational(2),
                                   babelwires::Rational(255, 8), babelwires::Rational(1, 8)};
    const std::array intervals{babelwires::Rational(1, 4), babelwires::Rational(3, 8),
                               babelwires::Rational(1, 96), babelwires::Rational(255, 96)};
    const std::array<std::uint8_t, 4> notesPerQuarter{8, 16, 255, 1};
    const std::array<std::uint8_t, 4> clocksPerClick{24, 36, 1, 255};

    for (const int format : {0, 1}) {
        SCOPED_TRACE(format);
        testUtils::TestEnvironment env;
        bw_music::registerLib(env.m_projectContext);
        ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
        std::string bytes;
        bw_music::Track expectedGlobal;
        {
            babelwires::ValueTreeRoot feature(env.m_projectContext.get<babelwires::TypeSystem>(),
                                              babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                  env.m_projectContext.get<babelwires::TypeSystem>()));
            feature.setToDefault();
            smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
            if (format == 1) {
                sequence.selectTag("SMF1");
                ASSERT_TRUE(sequence.getTrcks1().setSize(1));
            }
            bw_music::TrackBuilder global;
            global.addEvent(bw_music::TempoEvent(0, 100.0));
            for (std::size_t i = 0; i < signatures.size(); ++i) {
                global.addEvent(bw_music::TimeSignatureEvent(babelwires::Rational(1, 16), signatures[i]));
                if (i > 0) {
                    global.addEvent(bw_music::NotationRateEvent(0, notationRates[i]));
                    global.addEvent(bw_music::MetronomeIntervalEvent(0, intervals[i]));
                }
            }
            expectedGlobal = global.finishAndGetTrack();
            sequence.getGlobal().set(bw_music::Track(expectedGlobal));

            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
            ASSERT_TRUE(output);
            bytes = output.str();
        }

        babelwires::BufferDataSource rawSource(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser byteParser(rawSource, recorder, env.m_log);
        ASSERT_TRUE(byteParser.parse());
        ASSERT_EQ(recorder.m_timeSignatures.size(), signatures.size());
        for (std::size_t i = 0; i < signatures.size(); ++i) {
            const auto& time = recorder.m_timeSignatures[i];
            EXPECT_EQ(time.m_track, 0);
            EXPECT_EQ(recorder.timeOf(time.m_ticks), babelwires::Rational(i + 1, 16));
            EXPECT_EQ(time.m_numerator, signatures[i].getNumerator());
            EXPECT_EQ(time.m_denominatorPower, signatures[i].getDenominatorPower());
            EXPECT_EQ(time.m_clocksPerClick, clocksPerClick[i]);
            EXPECT_EQ(time.m_notesPerQuarter, notesPerQuarter[i]);
        }

        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
        ASSERT_TRUE(result) << result.error().toString();
        smf::SmfSequence::ConstInstance loaded{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
        EXPECT_EQ(loaded.getGlobal().get(), expectedGlobal);
    }
}

TEST(SmfSaveLoadTest, independentNotationAndMetronomeChangesWriteCompleteSignatures) {
    for (const int format : {0, 1}) {
        SCOPED_TRACE(format);
        testUtils::TestEnvironment env;
        bw_music::registerLib(env.m_projectContext);
        ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
        std::string bytes;
        {
            babelwires::ValueTreeRoot feature(env.m_projectContext.get<babelwires::TypeSystem>(),
                                              babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                  env.m_projectContext.get<babelwires::TypeSystem>()));
            feature.setToDefault();
            smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
            if (format == 1) {
                sequence.selectTag("SMF1");
                ASSERT_TRUE(sequence.getTrcks1().setSize(1));
            }
            bw_music::TrackBuilder global;
            global.addEvent(bw_music::NotationRateEvent(babelwires::Rational(1, 16), 2));
            global.addEvent(bw_music::TempoEvent(0, 100.0));
            global.addEvent(bw_music::MetronomeIntervalEvent(0, babelwires::Rational(3, 8)));
            global.addEvent(bw_music::NotationRateEvent(babelwires::Rational(1, 16), 1));
            global.addEvent(bw_music::MetronomeIntervalEvent(babelwires::Rational(1, 16),
                                                             babelwires::Rational(1, 4)));
            global.addEvent(bw_music::TimeSignatureEvent(babelwires::Rational(1, 16), {6, 3}));
            sequence.getGlobal().set(global.finishAndGetTrack());

            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
            ASSERT_TRUE(output);
            bytes = output.str();
        }

        babelwires::BufferDataSource rawSource(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser byteParser(rawSource, recorder, env.m_log);
        ASSERT_TRUE(byteParser.parse());
        ASSERT_EQ(recorder.m_timeSignatures.size(), 4);
        const std::array<std::uint8_t, 4> expectedClocks{36, 36, 24, 24};
        const std::array<std::uint8_t, 4> expectedNotes{16, 8, 8, 8};
        for (std::size_t i = 0; i < recorder.m_timeSignatures.size(); ++i) {
            const auto& time = recorder.m_timeSignatures[i];
            EXPECT_EQ(time.m_track, 0);
            EXPECT_EQ(recorder.timeOf(time.m_ticks), babelwires::Rational(i + 1, 16));
            EXPECT_EQ(time.m_numerator, i == 3 ? 6 : 4);
            EXPECT_EQ(time.m_denominatorPower, i == 3 ? 3 : 2);
            EXPECT_EQ(time.m_clocksPerClick, expectedClocks[i]);
            EXPECT_EQ(time.m_notesPerQuarter, expectedNotes[i]);
        }

        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
        ASSERT_TRUE(result) << result.error().toString();
        smf::SmfSequence::ConstInstance loaded{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
        const auto& global = loaded.getGlobal().get();
        auto [rate, rateEnd] = bw_music::iterateOver<bw_music::NotationRateEvent>(global);
        ASSERT_NE(rate, rateEnd);
        EXPECT_EQ(rate->getRate(), 2);
        ASSERT_NE(++rate, rateEnd);
        EXPECT_EQ(rate->getRate(), 1);
        EXPECT_EQ(++rate, rateEnd);
        auto [interval, intervalEnd] = bw_music::iterateOver<bw_music::MetronomeIntervalEvent>(global);
        ASSERT_NE(interval, intervalEnd);
        EXPECT_EQ(interval->getInterval(), babelwires::Rational(3, 8));
        ASSERT_NE(++interval, intervalEnd);
        EXPECT_EQ(interval->getInterval(), babelwires::Rational(1, 4));
        EXPECT_EQ(++interval, intervalEnd);
    }
}

TEST(SmfSaveLoadTest, unrepresentableTimeSignatureFieldsUseDefaultsWhenWriting) {
    for (const int format : {0, 1}) {
        SCOPED_TRACE(format);
        testUtils::TestEnvironment env;
        bw_music::registerLib(env.m_projectContext);
        ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
        std::string bytes;
        {
            babelwires::ValueTreeRoot feature(env.m_projectContext.get<babelwires::TypeSystem>(),
                                              babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                  env.m_projectContext.get<babelwires::TypeSystem>()));
            feature.setToDefault();
            smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
            if (format == 1) {
                sequence.selectTag("SMF1");
                ASSERT_TRUE(sequence.getTrcks1().setSize(1));
            }
            bw_music::TrackBuilder global;
            global.addEvent(bw_music::TimeSignatureEvent(babelwires::Rational(1, 16), {5, 3}));
            global.addEvent(bw_music::NotationRateEvent(0, babelwires::Rational(2, 3)));
            global.addEvent(bw_music::MetronomeIntervalEvent(0, babelwires::Rational(3, 8)));
            global.addEvent(bw_music::TimeSignatureEvent(babelwires::Rational(1, 16), {4, 8}));
            global.addEvent(bw_music::NotationRateEvent(0, 64));
            global.addEvent(bw_music::NotationRateEvent(babelwires::Rational(1, 16), 2));
            global.addEvent(bw_music::MetronomeIntervalEvent(0, babelwires::Rational(1, 7)));
            global.addEvent(bw_music::MetronomeIntervalEvent(babelwires::Rational(1, 16), babelwires::Rational(8, 3)));
            global.addEvent(bw_music::NotationRateEvent(babelwires::Rational(1, 16), babelwires::Rational(2, 3)));
            global.addEvent(bw_music::MetronomeIntervalEvent(0, babelwires::Rational(1, 7)));
            global.addEvent(bw_music::NotationRateEvent(babelwires::Rational(1, 16), 2));
            global.addEvent(bw_music::MetronomeIntervalEvent(0, babelwires::Rational(3, 8)));
            global.addEvent(bw_music::TempoEvent(babelwires::Rational(1, 16), 100.0));
            sequence.getGlobal().set(global.finishAndGetTrack());

            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
            ASSERT_TRUE(output);
            bytes = output.str();
        }
        const auto log = env.m_log.getLogContents();
        const std::string warning = "cannot be represented in SMF; using default";
        std::size_t warningCount = 0;
        for (auto pos = log.find(warning); pos != std::string::npos; pos = log.find(warning, pos + warning.size())) {
            ++warningCount;
        }
        EXPECT_EQ(warningCount, 6);
        EXPECT_NE(log.find("notation rate 64"), std::string::npos);
        EXPECT_NE(log.find("metronome interval 1/7"), std::string::npos);
        EXPECT_NE(log.find("using default 1 at time"), std::string::npos);
        EXPECT_NE(log.find("using default 1/4 at time"), std::string::npos);

        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser byteParser(source, recorder, env.m_log);
        ASSERT_TRUE(byteParser.parse());
        ASSERT_EQ(recorder.m_timeSignatures.size(), 6);
        const std::array<std::uint8_t, 6> expectedClocks{36, 36, 24, 24, 24, 36};
        const std::array<std::uint8_t, 6> expectedNotes{8, 8, 16, 16, 8, 16};
        for (std::size_t i = 0; i < recorder.m_timeSignatures.size(); ++i) {
            const auto& time = recorder.m_timeSignatures[i];
            EXPECT_EQ(time.m_track, 0);
            EXPECT_EQ(recorder.timeOf(time.m_ticks), babelwires::Rational(i + 1, 16));
            EXPECT_EQ(time.m_numerator, i == 0 ? 5 : 4);
            EXPECT_EQ(time.m_denominatorPower, i == 0 ? 3 : 8);
            EXPECT_EQ(time.m_clocksPerClick, expectedClocks[i]);
            EXPECT_EQ(time.m_notesPerQuarter, expectedNotes[i]);
        }
        ASSERT_EQ(recorder.m_tempos.size(), 2);
        EXPECT_EQ(recorder.timeOf(recorder.m_tempos[0].m_ticks), 0);
        EXPECT_EQ(recorder.timeOf(recorder.m_tempos[1].m_ticks), babelwires::Rational(7, 16));
    }
}

TEST(SmfSaveLoadTest, invalidTimeSignatureFieldsAreHandledWhenReading) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_projectContext.get<babelwires::TypeSystem>(),
                                          babelwires::FileTypeT<smf::SmfSequence>::getType(
                                              env.m_projectContext.get<babelwires::TypeSystem>()));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        bw_music::TrackBuilder global;
        global.addEvent(bw_music::TempoEvent(0, 100.0));
        global.addEvent(bw_music::TimeSignatureEvent(babelwires::Rational(1, 16), {4, 2}));
        global.addEvent(bw_music::TimeSignatureEvent(babelwires::Rational(1, 16), {5, 3}));
        global.addEvent(bw_music::NotationRateEvent(0, 2));
        global.addEvent(bw_music::TempoEvent(babelwires::Rational(1, 16), 120.0));
        global.addEvent(bw_music::TimeSignatureEvent(babelwires::Rational(1, 16), {3, 2}));
        global.addEvent(bw_music::NotationRateEvent(0, 1));
        sequence.getGlobal().set(global.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        bytes = output.str();
    }
    const auto zeroNumerator = bytes.find(std::string("\xff\x58\x04\x04\x02\x18\x08", 7));
    const auto zeroNotes = bytes.find(std::string("\xff\x58\x04\x05\x03\x18\x10", 7));
    const auto zeroClocks = bytes.find(std::string("\xff\x58\x04\x03\x02\x18\x08", 7));
    ASSERT_NE(zeroNumerator, std::string::npos);
    ASSERT_NE(zeroNotes, std::string::npos);
    ASSERT_NE(zeroClocks, std::string::npos);
    bytes[zeroNumerator + 3] = 0;
    bytes[zeroNotes + 6] = 0;
    bytes[zeroClocks + 5] = 0;
    babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
    ASSERT_TRUE(result) << result.error().toString();
    smf::SmfSequence::ConstInstance loaded{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
    const auto& global = loaded.getGlobal().get();
    ASSERT_EQ(global.getNumEvents(), 3);
    auto it = global.begin();
    ASSERT_NE(it->tryAs<bw_music::TempoEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), 0);
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::TempoEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(3, 16));
    ASSERT_NE(++it, global.end());
    ASSERT_NE(it->tryAs<bw_music::TimeSignatureEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), babelwires::Rational(1, 16));
    const bw_music::TimeSignature threeFour{3, 2};
    EXPECT_EQ(it->as<bw_music::TimeSignatureEvent>().getTimeSignature(), threeFour);
    EXPECT_EQ(++it, global.end());
    const auto log = env.m_log.getLogContents();
    const std::string warning = "zero numerator or 32nd notes per MIDI quarter";
    const auto firstWarning = log.find(warning);
    ASSERT_NE(firstWarning, std::string::npos);
    EXPECT_NE(log.find(warning, firstWarning + warning.size()), std::string::npos);
    EXPECT_NE(log.find("zero metronome clocks per click"), std::string::npos);
}

TEST(SmfSaveLoadTest, format1ReadsGlobalEventsFromNonPrimaryTrack) {
    using Accidentals = bw_music::KeySignatureAccidentalsEnum::Value;
    using Mode = bw_music::KeySignatureModeEnum::Value;
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    bw_music::Track expectedGlobal;
    {
        babelwires::ValueTreeRoot feature(env.m_projectContext.get<babelwires::TypeSystem>(),
                                          babelwires::FileTypeT<smf::SmfSequence>::getType(
                                              env.m_projectContext.get<babelwires::TypeSystem>()));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.selectTag("SMF1");
        auto tracks = sequence.getTrcks1();
        ASSERT_TRUE(tracks.setSize(2));
        tracks.getEntry(1).activateAndGetTrack(0).set(testUtils::getTrackOfSimpleNotes({60, 62}));

        bw_music::TrackBuilder global;
        global.addEvent(bw_music::TempoEvent(0, 100.0));
        global.addEvent(bw_music::KeySignatureEvent(babelwires::Rational(1, 16), {Accidentals::Flat7, Mode::Minor}));
        global.addEvent(bw_music::TempoEvent(babelwires::Rational(1, 16), 120.0));
        global.addEvent(bw_music::KeySignatureEvent(babelwires::Rational(1, 16), {Accidentals::Sharp7, Mode::Major}));
        global.addEvent(bw_music::TimeSignatureEvent(babelwires::Rational(1, 16), {6, 3}));
        global.addEvent(bw_music::NotationRateEvent(0, 2));
        expectedGlobal = global.finishAndGetTrack();
        sequence.getGlobal().set(bw_music::Track(expectedGlobal));
        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        bytes = output.str();
    }

    // Swap the complete tracks written by the SMF writer to put the global events on track 1.
    constexpr std::size_t firstTrack = 14;
    ASSERT_GE(bytes.size(), firstTrack + 8);
    ASSERT_EQ(bytes.substr(firstTrack, 4), "MTrk");
    std::uint32_t firstTrackLength = 0;
    for (std::size_t i = firstTrack + 4; i < firstTrack + 8; ++i) {
        firstTrackLength = (firstTrackLength << 8) | static_cast<std::uint8_t>(bytes[i]);
    }
    const std::size_t secondTrack = firstTrack + 8 + firstTrackLength;
    ASSERT_LE(secondTrack + 8, bytes.size());
    ASSERT_EQ(bytes.substr(secondTrack, 4), "MTrk");
    std::rotate(bytes.begin() + firstTrack, bytes.begin() + secondTrack, bytes.end());

    babelwires::BufferDataSource rawSource(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    SmfEventRecorder recorder;
    smf::SmfByteParser byteParser(rawSource, recorder, env.m_log);
    ASSERT_TRUE(byteParser.parse());
    ASSERT_EQ(recorder.m_keySignatures.size(), 2);
    EXPECT_EQ(recorder.m_keySignatures[0].m_track, 1);
    EXPECT_EQ(recorder.m_keySignatures[1].m_track, 1);
    ASSERT_EQ(recorder.m_timeSignatures.size(), 1);
    EXPECT_EQ(recorder.m_timeSignatures[0].m_track, 1);

    babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
    ASSERT_TRUE(result) << result.error().toString();
    smf::SmfSequence::ConstInstance loaded{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
    EXPECT_EQ(loaded.getGlobal().get(), expectedGlobal);
    const auto tracks = loaded.getTrcks1();
    ASSERT_EQ(tracks.getSize(), 2);
    const auto channel = tracks.getEntry(0).tryGetTrack(0);
    ASSERT_TRUE(channel);
    testUtils::testSimpleNotes({60, 62}, channel->get());
}

TEST(SmfSaveLoadTest, format1TempoGlobalTrack) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));
    testUtils::TempFilePath tempFile("format1TempoGlobalTrack.mid");

    {
        babelwires::ValueTreeRoot smfFeature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                             babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                 testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();

        smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};
        smfType.selectTag("SMF1");

        bw_music::TrackBuilder globalTrack;
        globalTrack.addEvent(bw_music::TempoEvent(0, 100.0));
        smfType.getGlobal().set(globalTrack.finishAndGetTrack());

        auto tracks = smfType.getTrcks1();
        ASSERT_TRUE(tracks.setSize(1));

        bw_music::TrackBuilder track;
        testUtils::addSimpleNotes(chordPitches[0], track);
        tracks.getEntry(0).activateAndGetTrack(0).set(track.finishAndGetTrack());

        std::ofstream os = tempFile.openForWriting(std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, smfFeature, os);
        ASSERT_TRUE(os);
    }

    auto midiFileResult = babelwires::FileDataSource::open(tempFile);
    ASSERT_TRUE(midiFileResult.has_value());
    auto midiFile = std::move(*midiFileResult);

    auto result = smf::parseSmfSequence(midiFile, testEnvironment.m_projectContext, testEnvironment.m_log);
    ASSERT_TRUE(midiFile.close().has_value());
    ASSERT_TRUE(result.has_value());
    const auto& feature = *result;

    smf::SmfSequence::ConstInstance smfSequence{feature->getChild(0)->as<babelwires::ValueTreeNode>()};
    ASSERT_EQ(smfSequence.getInstanceType().getIndexOfTag(smfSequence.getSelectedTag()), 1);

    auto tracks = smfSequence.getTrcks1();
    EXPECT_EQ(tracks.getSize(), 1);
    const auto track = tracks.getEntry(0).tryGetTrack(0);
    ASSERT_TRUE(track);
    testUtils::testSimpleNotes(chordPitches[0], track->get());

    const auto& globalTrack = smfSequence.getGlobal().get();
    auto [tempoBegin, tempoEnd] = bw_music::iterateOver<bw_music::TempoEvent>(globalTrack);
    ASSERT_NE(tempoBegin, tempoEnd);
    EXPECT_DOUBLE_EQ(tempoBegin->getBpm(), 100.0);
    ++tempoBegin;
    EXPECT_EQ(tempoBegin, tempoEnd);
}

TEST(SmfSaveLoadTest, format1TempoGlobalTrackPreservesMidiTempoStorage) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));
    testUtils::TempFilePath tempFile("format1TempoGlobalTrackPreservesMidiTempoStorage.mid");

    const auto expectedTempoStorage = bw_music::Tempo::assertFromMicrosecondsPerQuaternote(500001u);

    {
        babelwires::ValueTreeRoot smfFeature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                             babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                 testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();

        smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};
        smfType.selectTag("SMF1");

        bw_music::TrackBuilder globalTrack;
        globalTrack.addEvent(bw_music::TempoEvent(0, expectedTempoStorage));
        smfType.getGlobal().set(globalTrack.finishAndGetTrack());

        auto tracks = smfType.getTrcks1();
        ASSERT_TRUE(tracks.setSize(1));

        bw_music::TrackBuilder track;
        testUtils::addSimpleNotes(chordPitches[0], track);
        tracks.getEntry(0).activateAndGetTrack(0).set(track.finishAndGetTrack());

        std::ofstream os = tempFile.openForWriting(std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, smfFeature, os);
        ASSERT_TRUE(os);
    }

    auto midiFileResult = babelwires::FileDataSource::open(tempFile);
    ASSERT_TRUE(midiFileResult.has_value());
    auto midiFile = std::move(*midiFileResult);

    auto result = smf::parseSmfSequence(midiFile, testEnvironment.m_projectContext, testEnvironment.m_log);
    ASSERT_TRUE(midiFile.close().has_value());
    ASSERT_TRUE(result.has_value());
    const auto& feature = *result;

    smf::SmfSequence::ConstInstance smfSequence{feature->getChild(0)->as<babelwires::ValueTreeNode>()};
    const auto& globalTrack = smfSequence.getGlobal().get();
    auto [tempoBegin, tempoEnd] = bw_music::iterateOver<bw_music::TempoEvent>(globalTrack);

    ASSERT_NE(tempoBegin, tempoEnd);
    EXPECT_EQ(tempoBegin->getTempoValue(), expectedTempoStorage);
    EXPECT_DOUBLE_EQ(tempoBegin->getBpm(), 60'000'000.0 / 500001.0);
    ++tempoBegin;
    EXPECT_EQ(tempoBegin, tempoEnd);
}

TEST(SmfSaveLoadTest, format1MultichannelTracksRoundTrip) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));
    std::string bytes;

    {
        babelwires::ValueTreeRoot smfFeature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                             babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                 testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();
        smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};
        smfType.selectTag("SMF1");
        smfType.getMeta().getSpec().set(smf::GMSpecType::Value::GM2);

        bw_music::TrackBuilder globalTrack;
        globalTrack.addEvent(bw_music::TempoEvent(0, 100.0));
        smfType.getGlobal().set(globalTrack.finishAndGetTrack());

        auto tracks = smfType.getTrcks1();
        ASSERT_TRUE(tracks.setSize(3));
        auto track0 = tracks.getEntry(0);
        auto track2 = tracks.getEntry(2);
        track0.activateAndGetTrack(0).set(testUtils::getTrackOfSimpleNotes({60, 62}));
        track0.activateAndGetTrack(1).set(testUtils::getTrackOfSimpleNotes({70}));
        track2.activateAndGetTrack(5).set(testUtils::getTrackOfSimpleNotes({72}));

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, smfFeature, output);
        ASSERT_TRUE(output);
        bytes = output.str();
    }
    babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    auto result = smf::parseSmfSequence(source, testEnvironment.m_projectContext, testEnvironment.m_log);
    ASSERT_TRUE(result) << result.error().toString();

    smf::SmfSequence::ConstInstance sequence{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
    const auto parsedTracks = sequence.getTrcks1();
    ASSERT_EQ(parsedTracks.getSize(), 3);
    const auto track0 = parsedTracks.getEntry(0);
    const auto track2 = parsedTracks.getEntry(2);
    EXPECT_EQ(track0->getNumChildren(), 2);
    EXPECT_EQ(track2->getNumChildren(), 1);
    const auto track0_0 = track0.tryGetTrack(0);
    const auto track0_1 = track0.tryGetTrack(1);
    const auto track2_5 = track2.tryGetTrack(5);
    ASSERT_TRUE(track0_0);
    ASSERT_TRUE(track0_1);
    ASSERT_TRUE(track2_5);
    testUtils::testSimpleNotes({60, 62}, track0_0->get());
    testUtils::testSimpleNotes({{70}}, track0_1->get());
    testUtils::testSimpleNotes({{72}}, track2_5->get());

    auto [tempo, tempoEnd] = bw_music::iterateOver<bw_music::TempoEvent>(sequence.getGlobal().get());
    ASSERT_NE(tempo, tempoEnd);
    EXPECT_DOUBLE_EQ(tempo->getBpm(), 100.0);
    ++tempo;
    EXPECT_EQ(tempo, tempoEnd);
}

TEST(SmfSaveLoadTest, format1GlobalOnlyHasEmptyTrackRecord) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot smfFeature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                             babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                 testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();
        smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};
        smfType.selectTag("SMF1");
        bw_music::TrackBuilder globalTrack;
        globalTrack.addEvent(bw_music::TempoEvent(0, 100.0));
        smfType.getGlobal().set(globalTrack.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, smfFeature, output);
        ASSERT_TRUE(output);
        bytes = output.str();
    }
    babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    auto result = smf::parseSmfSequence(source, testEnvironment.m_projectContext, testEnvironment.m_log);
    ASSERT_TRUE(result) << result.error().toString();

    smf::SmfSequence::ConstInstance sequence{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
    const auto tracks = sequence.getTrcks1();
    ASSERT_EQ(tracks.getSize(), 1);
    EXPECT_EQ(tracks.getEntry(0)->getNumChildren(), 0);
    auto [tempo, tempoEnd] = bw_music::iterateOver<bw_music::TempoEvent>(sequence.getGlobal().get());
    ASSERT_NE(tempo, tempoEnd);
    EXPECT_DOUBLE_EQ(tempo->getBpm(), 100.0);
    ++tempo;
    EXPECT_EQ(tempo, tempoEnd);
}

TEST(SmfSaveLoadTest, format0ChannelVoiceEvents) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));
    testUtils::TempFilePath tempFile("format0ChannelVoiceEvents.mid");

    const bw_music::Track expectedTrack = makeChannelVoiceCoverageTrack();

    {
        babelwires::ValueTreeRoot smfFeature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                             babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                 testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();

        smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};
        smfType.getTrcks0().activateAndGetTrack(3).set(makeChannelVoiceCoverageTrack());

        std::ofstream os = tempFile.openForWriting(std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, smfFeature, os);
        ASSERT_TRUE(os);
    }

    auto midiFileResult = babelwires::FileDataSource::open(tempFile);
    ASSERT_TRUE(midiFileResult.has_value());
    auto midiFile = std::move(*midiFileResult);

    auto result = smf::parseSmfSequence(midiFile, testEnvironment.m_projectContext, testEnvironment.m_log);
    ASSERT_TRUE(midiFile.close().has_value());
    ASSERT_TRUE(result.has_value());
    const auto& feature = *result;

    smf::SmfSequence::ConstInstance smfSequence{feature->getChild(0)->as<babelwires::ValueTreeNode>()};
    ASSERT_EQ(smfSequence.getInstanceType().getIndexOfTag(smfSequence.getSelectedTag()), 0);

    const auto track = smfSequence.getTrcks0().tryGetTrack(3);
    ASSERT_TRUE(track);
    const auto instrumentState = smfSequence.getInstSt().tryGetTrack(3);
    ASSERT_TRUE(instrumentState);
    expectChannelVoiceSplit(expectedTrack, track->get(), instrumentState->get());
}

TEST(SmfSaveLoadTest, format1ChannelVoiceEvents) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));
    testUtils::TempFilePath tempFile("format1ChannelVoiceEvents.mid");

    const bw_music::Track expectedTrack = makeChannelVoiceCoverageTrack();

    {
        babelwires::ValueTreeRoot smfFeature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                             babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                 testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();

        smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};
        smfType.selectTag("SMF1");

        auto tracks = smfType.getTrcks1();
        ASSERT_TRUE(tracks.setSize(1));
        tracks.getEntry(0).activateAndGetTrack(5).set(makeChannelVoiceCoverageTrack());

        std::ofstream os = tempFile.openForWriting(std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, smfFeature, os);
        ASSERT_TRUE(os);
    }

    auto midiFileResult = babelwires::FileDataSource::open(tempFile);
    ASSERT_TRUE(midiFileResult.has_value());
    auto midiFile = std::move(*midiFileResult);

    auto result = smf::parseSmfSequence(midiFile, testEnvironment.m_projectContext, testEnvironment.m_log);
    ASSERT_TRUE(midiFile.close().has_value());
    ASSERT_TRUE(result.has_value());
    const auto& feature = *result;

    smf::SmfSequence::ConstInstance smfSequence{feature->getChild(0)->as<babelwires::ValueTreeNode>()};
    ASSERT_EQ(smfSequence.getInstanceType().getIndexOfTag(smfSequence.getSelectedTag()), 1);

    auto tracks = smfSequence.getTrcks1();
    ASSERT_EQ(tracks.getSize(), 1);
    const auto track = tracks.getEntry(0).tryGetTrack(5);
    ASSERT_TRUE(track);
    const auto instrumentState = smfSequence.getInstSt().tryGetTrack(5);
    ASSERT_TRUE(instrumentState);
    expectChannelVoiceSplit(expectedTrack, track->get(), instrumentState->get());
}

TEST(SmfSaveLoadTest, expressionMsbUsesCachedLsbAfterFineModeEstablished) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));
    testUtils::TempFilePath tempFile("expressionMsbUsesCachedLsbAfterFineModeEstablished.mid");

    {
        std::ofstream os = tempFile.openForWriting(std::ios_base::binary);
        auto writeBytes = [&os](std::initializer_list<unsigned int> bytes) {
            for (const unsigned int byte : bytes) {
                os.put(static_cast<char>(byte));
            }
        };

        writeBytes({0x4d, 0x54, 0x68, 0x64, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x01, 0x00, 0x60});
        writeBytes({0x4d, 0x54, 0x72, 0x6b, 0x00, 0x00, 0x00, 0x10, 0x00, 0xb0, 0x0b, 0x20,
                    0x00, 0xb0, 0x2b, 0x01, 0x60, 0xb0, 0x0b, 0x40, 0x00, 0xff, 0x2f, 0x00});
    }

    auto midiFileResult = babelwires::FileDataSource::open(tempFile);
    ASSERT_TRUE(midiFileResult.has_value());
    auto midiFile = std::move(*midiFileResult);

    auto result = smf::parseSmfSequence(midiFile, testEnvironment.m_projectContext, testEnvironment.m_log);
    ASSERT_TRUE(midiFile.close().has_value());
    ASSERT_TRUE(result.has_value());
    const auto& feature = *result;

    smf::SmfSequence::ConstInstance smfSequence{feature->getChild(0)->as<babelwires::ValueTreeNode>()};
    ASSERT_EQ(smfSequence.getInstanceType().getIndexOfTag(smfSequence.getSelectedTag()), 0);

    EXPECT_TRUE(smfSequence.getTrcks0().tryGetTrack(0));
    EXPECT_EQ(smfSequence.getTrcks0().tryGetTrack(0)->get().getNumEvents(), 0);
    const auto track = smfSequence.getInstSt().tryGetTrack(0);
    ASSERT_TRUE(track);

    auto [expressionBegin, expressionEnd] = bw_music::iterateOver<bw_music::ExpressionEvent>(track->get());
    ASSERT_NE(expressionBegin, expressionEnd);
    EXPECT_EQ(expressionBegin->getExpressionStorage().getUnsigned<14>(), 0x1001u);
    ++expressionBegin;
    ASSERT_NE(expressionBegin, expressionEnd);
    EXPECT_EQ(expressionBegin->getExpressionStorage().getUnsigned<14>(), 0x2001u);
    ++expressionBegin;
    EXPECT_EQ(expressionBegin, expressionEnd);
}

// Verify SMF0 combines hosted instrument and channel tracks, including their duration, while ignoring unhosted state.
// Write mixed notes and controls on both tracks and inspect the raw events and reloaded sequence.
TEST(SmfSaveLoadTest, format0WritesInstrumentStateAndItsDuration) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                         babelwires::FileTypeT<smf::SmfSequence>::getType(
                                             testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};

        bw_music::TrackBuilder notes;
        notes.addEvent(bw_music::NoteOnEvent(0, 60));
        notes.addEvent(bw_music::VolumeEvent(babelwires::Rational(1, 4), 0.5));
        notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
        sequence.getTrcks0().activateAndGetTrack(3).set(notes.finishAndGetTrack());

        bw_music::TrackBuilder instrumentState;
        instrumentState.addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 7), 64));
        instrumentState.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 7), 64));
        instrumentState.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 21), 1.0));
        instrumentState.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 5), 0.0));
        sequence.getInstSt().activateAndGetTrack(3).set(instrumentState.finishAndGetTrack(babelwires::Rational(5, 7)));

        bw_music::TrackBuilder unhosted;
        unhosted.addEvent(bw_music::VolumeEvent(babelwires::Rational(1, 32771), 0.5));
        sequence.getInstSt().activateAndGetTrack(4).set(unhosted.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_TRUE(testEnvironment.m_log.hasSubstring("Instrument state on channel 4 has no output track"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource rawSource(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser byteParser(rawSource, recorder, testEnvironment.m_log);
        ASSERT_TRUE(byteParser.parse());
        ASSERT_GT(recorder.m_division, 0);
        ASSERT_EQ(recorder.m_endTicks.size(), 1);
        EXPECT_EQ(recorder.timeOf(recorder.m_endTicks[0]), babelwires::Rational(5, 7));
        ASSERT_EQ(recorder.m_controls.size(), 4);
        for (const auto& control : recorder.m_controls) {
            EXPECT_EQ(control.m_track, 0);
            EXPECT_EQ(control.m_channel, 3);
        }
        EXPECT_EQ(recorder.m_controls[0].m_controller, smf::c_volumeMsbController);
        EXPECT_EQ(recorder.timeOf(recorder.m_controls[0].m_ticks), babelwires::Rational(1, 4));
        EXPECT_EQ(recorder.m_controls[1].m_controller, smf::c_volumeLsbController);
        EXPECT_EQ(recorder.timeOf(recorder.m_controls[1].m_ticks), babelwires::Rational(1, 4));
        EXPECT_EQ(recorder.m_controls[2].m_controller, smf::c_sustainController);
        EXPECT_EQ(recorder.m_controls[2].m_value, 127);
        EXPECT_EQ(recorder.timeOf(recorder.m_controls[2].m_ticks), babelwires::Rational(1, 3));
        EXPECT_EQ(recorder.m_controls[3].m_controller, smf::c_sustainController);
        EXPECT_EQ(recorder.m_controls[3].m_value, 0);
        EXPECT_EQ(recorder.timeOf(recorder.m_controls[3].m_ticks), babelwires::Rational(8, 15));
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto parsed = smf::parseSmfSequence(source, testEnvironment.m_projectContext, testEnvironment.m_log);
        ASSERT_TRUE(parsed) << parsed.error().toString();
        smf::SmfSequence::ConstInstance loaded{(*parsed)->getChild(0)->as<babelwires::ValueTreeNode>()};
        EXPECT_FALSE(loaded.getInstSt().tryGetTrack(4));
        const auto loadedState = loaded.getInstSt().tryGetTrack(3);
        ASSERT_TRUE(loadedState);
        EXPECT_EQ(loadedState->get().getDuration(), babelwires::Rational(5, 7));
        EXPECT_EQ(loadedState->get().getNumEvents(), 3);
        ASSERT_NE(loadedState->get().begin()->tryAs<bw_music::VolumeEvent>(), nullptr);
        EXPECT_EQ(loadedState->get().begin()->tryAs<bw_music::VolumeEvent>()->getVolumeStorage().getUnsigned<14>(),
                bw_music::ControllerStorage::assertFromNormalizedDouble(0.5).getUnsigned<14>());
        const auto loadedNotes = loaded.getTrcks0().tryGetTrack(3);
        ASSERT_TRUE(loadedNotes);
        auto [note, noteEnd] = bw_music::iterateOver<bw_music::NoteOnEvent>(loadedNotes->get());
        ASSERT_NE(note, noteEnd);
        EXPECT_EQ(note->getPitch(), 60);
        ++note;
        ASSERT_NE(note, noteEnd);
        EXPECT_EQ(note->getPitch(), 64);
        EXPECT_EQ(note->getTimeSinceLastEvent(), babelwires::Rational(1, 7));
        ++note;
        EXPECT_EQ(note, noteEnd);
    }
}

// Verify SMF1 writes channel state only on its first active track, even if that host is empty.
// Export shared and unhosted channels, then check track placement, timing, warnings, and the reloaded sequence.
TEST(SmfSaveLoadTest, format1WritesInstrumentStateOnlyOnFirstActiveTrack) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                         babelwires::FileTypeT<smf::SmfSequence>::getType(
                                             testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.selectTag("SMF1");
        auto tracks = sequence.getTrcks1();
        ASSERT_TRUE(tracks.setSize(3));
        tracks.getEntry(0).activateAndGetTrack(2);
        tracks.getEntry(1).activateAndGetTrack(2).set(testUtils::getTrackOfSimpleNotes({60}));
        tracks.getEntry(2).activateAndGetTrack(2).set(testUtils::getTrackOfSimpleNotes({64}));
        tracks.getEntry(2).activateAndGetTrack(5);

        bw_music::TrackBuilder global;
        global.addEvent(bw_music::TempoEvent(babelwires::Rational(1, 11), 100.0));
        sequence.getGlobal().set(global.finishAndGetTrack());

        bw_music::TrackBuilder instrumentState;
        instrumentState.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 3), 0.0));
        instrumentState.addEvent(bw_music::SustainEvent(0, 1.0));
        instrumentState.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 6), 0.0));
        sequence.getInstSt().activateAndGetTrack(2).set(instrumentState.finishAndGetTrack(babelwires::Rational(5, 6)));

        bw_music::TrackBuilder otherState;
        otherState.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 4), 1.0));
        sequence.getInstSt().activateAndGetTrack(5).set(otherState.finishAndGetTrack(babelwires::Rational(1, 2)));

        bw_music::TrackBuilder unhosted;
        unhosted.addEvent(bw_music::SustainEvent(0, 1.0));
        sequence.getInstSt().activateAndGetTrack(6).set(unhosted.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_TRUE(testEnvironment.m_log.hasSubstring("Instrument state on channel 6 has no output track"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource rawSource(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser byteParser(rawSource, recorder, testEnvironment.m_log);
        ASSERT_TRUE(byteParser.parse());
        ASSERT_GT(recorder.m_division, 0);
        ASSERT_EQ(recorder.m_endTicks.size(), 3);
        EXPECT_EQ(recorder.timeOf(recorder.m_endTicks[0]), babelwires::Rational(5, 6));
        EXPECT_EQ(recorder.timeOf(recorder.m_endTicks[2]), babelwires::Rational(1, 2));
        const auto globalTempo = std::find_if(recorder.m_tempos.begin(), recorder.m_tempos.end(), [&recorder](const auto& t) {
            return (t.m_track == 0) && (recorder.timeOf(t.m_ticks) == babelwires::Rational(1, 11));
        });
        EXPECT_NE(globalTempo, recorder.m_tempos.end());
        ASSERT_EQ(recorder.m_controls.size(), 4);
        EXPECT_EQ(recorder.m_controls[0].m_track, 2);
        EXPECT_EQ(recorder.m_controls[0].m_channel, 5);
        EXPECT_EQ(recorder.m_controls[0].m_controller, smf::c_sustainController);
        EXPECT_EQ(recorder.m_controls[0].m_value, 127);
        EXPECT_EQ(recorder.timeOf(recorder.m_controls[0].m_ticks), babelwires::Rational(1, 4));
        for (std::size_t i = 1; i < recorder.m_controls.size(); ++i) {
            const auto& control = recorder.m_controls[i];
            EXPECT_EQ(control.m_track, 0);
            EXPECT_EQ(control.m_channel, 2);
            EXPECT_EQ(control.m_controller, smf::c_sustainController);
        }
        EXPECT_EQ(recorder.m_controls[1].m_value, 0);
        EXPECT_EQ(recorder.timeOf(recorder.m_controls[1].m_ticks), babelwires::Rational(1, 3));
        EXPECT_EQ(recorder.m_controls[2].m_value, 127);
        EXPECT_EQ(recorder.timeOf(recorder.m_controls[2].m_ticks), babelwires::Rational(1, 3));
        EXPECT_EQ(recorder.m_controls[3].m_value, 0);
        EXPECT_EQ(recorder.timeOf(recorder.m_controls[3].m_ticks), babelwires::Rational(1, 2));
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto parsed = smf::parseSmfSequence(source, testEnvironment.m_projectContext, testEnvironment.m_log);
        ASSERT_TRUE(parsed) << parsed.error().toString();
        smf::SmfSequence::ConstInstance loaded{(*parsed)->getChild(0)->as<babelwires::ValueTreeNode>()};
        ASSERT_EQ(loaded.getTrcks1().getSize(), 3);
        // This track has no events because all its events were moved into the instrument state tracks.
        ASSERT_TRUE(loaded.getTrcks1().getEntry(0).tryGetTrack(2));
        EXPECT_EQ(loaded.getTrcks1().getEntry(0).tryGetTrack(2)->get().getNumEvents(), 0);
        ASSERT_TRUE(loaded.getTrcks1().getEntry(1).tryGetTrack(2));
        ASSERT_TRUE(loaded.getTrcks1().getEntry(2).tryGetTrack(2));
        const auto loadedState = loaded.getInstSt().tryGetTrack(2);
        ASSERT_TRUE(loadedState);
        EXPECT_EQ(loadedState->get().getDuration(), babelwires::Rational(5, 6));
        EXPECT_EQ(loadedState->get().getNumEvents(), 3);
        const auto loadedOtherState = loaded.getInstSt().tryGetTrack(5);
        ASSERT_TRUE(loadedOtherState);
        EXPECT_EQ(loadedOtherState->get().getDuration(), babelwires::Rational(1, 2));
        EXPECT_EQ(loadedOtherState->get().getNumEvents(), 1);
        EXPECT_FALSE(loaded.getInstSt().tryGetTrack(6));
    }
}

// Verify event timing is preserved or approximated at MIDI resolution and delta limits.
// Round-trip sustain events at boundary durations and check their loaded times.
TEST(SmfSaveLoadTest, instrumentStateTimingLimits) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    struct TestCase {
        bw_music::Duration m_time;
        bw_music::Duration m_expectedTime;
    };
    const std::array<TestCase, 8> cases{{
        {babelwires::Rational(1, 131068), babelwires::Rational(1, 131068)},
        {babelwires::Rational(1, 262136), babelwires::Rational(1, 131068)},
        {babelwires::Rational(1, 300000), babelwires::Rational(0)},
        {babelwires::Rational(1, 131072), babelwires::Rational(1, 131068)},
        {babelwires::Rational(4096), babelwires::Rational(4096)},
        {babelwires::Rational(524288), babelwires::Rational(524288)},
        {babelwires::Rational(67108863), babelwires::Rational(67108863)},
        {babelwires::Rational(268435455, 4), babelwires::Rational(268435455, 4)},
    }};

    for (const auto& testCase : cases) {
        SCOPED_TRACE(testCase.m_time.toString());
        std::string bytes;
        {
            babelwires::ValueTreeRoot feature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                             babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                 testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
            feature.setToDefault();
            smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
            sequence.getTrcks0().activateAndGetTrack(2);
            bw_music::TrackBuilder state;
            state.addEvent(bw_music::SustainEvent(testCase.m_time, 1.0));
            sequence.getInstSt().activateAndGetTrack(2).set(state.finishAndGetTrack());

            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, feature, output);
            ASSERT_TRUE(output);
            bytes = output.str();
        }
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto parsed = smf::parseSmfSequence(source, testEnvironment.m_projectContext, testEnvironment.m_log);
        ASSERT_TRUE(parsed) << parsed.error().toString();
        smf::SmfSequence::ConstInstance loaded{(*parsed)->getChild(0)->as<babelwires::ValueTreeNode>()};
        const auto loadedState = loaded.getInstSt().tryGetTrack(2);
        ASSERT_TRUE(loadedState);
        ASSERT_EQ(loadedState->get().getNumEvents(), 1);
        EXPECT_EQ(loadedState->get().begin()->getTimeSinceLastEvent(), testCase.m_expectedTime);
    }
}

// Verify the output division is the smallest that represents all contributing tracks exactly.
// Combine events with different denominators and a long gap, then check the division and resulting event ticks.
TEST(SmfSaveLoadTest, usesMinimumDivisionForContributingTracks) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                         babelwires::FileTypeT<smf::SmfSequence>::getType(
                                             testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};

        bw_music::TrackBuilder channel;
        channel.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 16), 0.0));
        sequence.getTrcks0().activateAndGetTrack(2).set(channel.finishAndGetTrack());
        bw_music::TrackBuilder state;
        state.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 6), 1.0));
        state.addEvent(bw_music::SustainEvent(2000000, 0.0));
        sequence.getInstSt().activateAndGetTrack(2).set(state.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_FALSE(testEnvironment.m_log.hasSubstring("delta exceeded the maximum"));
        bytes = output.str();
    }
    babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    SmfEventRecorder recorder;
    smf::SmfByteParser parser(source, recorder, testEnvironment.m_log);
    ASSERT_TRUE(parser.parse());
    ASSERT_EQ(recorder.m_division, 12);
    ASSERT_EQ(recorder.m_controls.size(), 3);
    EXPECT_EQ(recorder.m_controls[0].m_ticks, 3);
    EXPECT_EQ(recorder.m_controls[1].m_ticks, 8);
    EXPECT_EQ(recorder.m_controls[2].m_ticks, 96000008);
    ASSERT_EQ(recorder.m_endTicks.size(), 1);
    EXPECT_EQ(recorder.m_endTicks[0], 96000008);
}

// Verify rounding absolute times avoids drift and preserves the order of events that reach the same tick.
// Write sustain events with 1.5- and 0.5-tick gaps, then check their rounded ticks, values, and track end.
TEST(SmfSaveLoadTest, roundsAbsoluteEventTimes) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                         babelwires::FileTypeT<smf::SmfSequence>::getType(
                                             testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.getTrcks0().activateAndGetTrack(2);

        bw_music::TrackBuilder state;
        for (int i = 0; i < 4; ++i) {
            state.addEvent(bw_music::SustainEvent(babelwires::Rational(3, 262136), (i % 2 == 0) ? 0.0 : 1.0));
        }
        state.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 262136), 0.0));
        state.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 262136), 1.0));
        sequence.getInstSt().activateAndGetTrack(2).set(state.finishAndGetTrack(babelwires::Rational(15, 262136)));

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_TRUE(testEnvironment.m_log.hasSubstring("rounded to the nearest tick"));
        bytes = output.str();
    }
    babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    SmfEventRecorder recorder;
    smf::SmfByteParser parser(source, recorder, testEnvironment.m_log);
    ASSERT_TRUE(parser.parse());
    ASSERT_EQ(recorder.m_division, 32767);
    const std::array<std::uint64_t, 6> expectedTicks{{2, 3, 5, 6, 7, 7}};
    ASSERT_EQ(recorder.m_controls.size(), expectedTicks.size());
    for (std::size_t i = 0; i < expectedTicks.size(); ++i) {
        EXPECT_EQ(recorder.m_controls[i].m_ticks, expectedTicks[i]);
        EXPECT_EQ(recorder.m_controls[i].m_value, (i % 2 == 0) ? 0 : 127);
    }
    ASSERT_EQ(recorder.m_endTicks.size(), 1);
    EXPECT_EQ(recorder.m_endTicks[0], 8);
}

// Verify incompatible track resolutions are rounded when their combined division exceeds the MIDI limit.
// Write events at 1/1009 and 1/1013 whole notes on separate tracks and check the division and output ticks.
TEST(SmfSaveLoadTest, roundsIncompatibleContributingTrackDivisions) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                         babelwires::FileTypeT<smf::SmfSequence>::getType(
                                             testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};

        bw_music::TrackBuilder channel;
        channel.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 1013), 0.0));
        sequence.getTrcks0().activateAndGetTrack(2).set(channel.finishAndGetTrack());
        bw_music::TrackBuilder state;
        state.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 1009), 1.0));
        sequence.getInstSt().activateAndGetTrack(2).set(state.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_TRUE(testEnvironment.m_log.hasSubstring("rounded to the nearest tick"));
        bytes = output.str();
    }
    babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    SmfEventRecorder recorder;
    smf::SmfByteParser parser(source, recorder, testEnvironment.m_log);
    ASSERT_TRUE(parser.parse());
    ASSERT_EQ(recorder.m_division, 32767);
    ASSERT_EQ(recorder.m_controls.size(), 2);
    EXPECT_EQ(recorder.m_controls[0].m_ticks, 129);
    EXPECT_EQ(recorder.m_controls[0].m_value, 0);
    EXPECT_EQ(recorder.m_controls[1].m_ticks, 130);
    EXPECT_EQ(recorder.m_controls[1].m_value, 127);
}

TEST(SmfSaveLoadTest, preservesOverlongEventAndEndDeltas) {
    constexpr int maxDelta = 0x0fffffff;
    struct Case {
        int m_ticks;
        int m_paddingEvents;
    };
    const std::array<Case, 3> cases{{{maxDelta, 0}, {maxDelta + 1, 1}, {2 * maxDelta + 2, 2}}};
    for (const bool longEventDelta : {true, false}) {
        for (const auto& test : cases) {
            SCOPED_TRACE(longEventDelta ? "event delta" : "end-of-track delta");
            SCOPED_TRACE(test.m_ticks);
            testUtils::TestEnvironment testEnvironment;
            bw_music::registerLib(testEnvironment.m_projectContext);
            ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));
            const bw_music::Duration duration(test.m_ticks, 4);
            std::string bytes;
            {
                babelwires::ValueTreeRoot feature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                                 babelwires::FileTypeT<smf::SmfSequence>::getType(
                                                     testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
                feature.setToDefault();
                smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
                sequence.getTrcks0().activateAndGetTrack(2);

                bw_music::TrackBuilder state;
                state.addEvent(bw_music::SustainEvent(longEventDelta ? duration : bw_music::Duration(0), 1.0));
                sequence.getInstSt().activateAndGetTrack(2).set(state.finishAndGetTrack(duration));

                std::ostringstream output(std::ios_base::out | std::ios_base::binary);
                smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, feature, output);
                ASSERT_TRUE(output);
                bytes = output.str();
            }
            EXPECT_FALSE(testEnvironment.m_log.hasSubstring("A MIDI no-op may stop a note"));
            babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
            SmfEventRecorder recorder;
            smf::SmfByteParser parser(source, recorder, testEnvironment.m_log);
            ASSERT_TRUE(parser.parse());
            ASSERT_EQ(recorder.m_division, 1);
            ASSERT_EQ(recorder.m_controls.size(), 1);
            EXPECT_EQ(recorder.m_controls.front().m_ticks, longEventDelta ? test.m_ticks : 0);
            ASSERT_EQ(recorder.m_endTicks.size(), 1);
            EXPECT_EQ(recorder.m_endTicks.front(), test.m_ticks);
            int paddingEvents = 0;
            for (const auto& event : recorder.m_events) {
                if (event.m_kind == RecordedMidiEvent::Kind::NoteOff) {
                    ++paddingEvents;
                    EXPECT_EQ(event.m_channel, 2);
                    EXPECT_EQ(event.m_data1, 0);
                    EXPECT_EQ(event.m_ticks, static_cast<std::uint64_t>(paddingEvents) * maxDelta);
                }
            }
            EXPECT_EQ(paddingEvents, test.m_paddingEvents);
        }
    }
}

// Verify cumulative MIDI tick counts beyond the signed 32-bit range round-trip correctly.
// Use individually valid long deltas at division 4, then compare the parsed times, events, and track duration.
TEST(SmfSaveLoadTest, largeCumulativeTicks) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    std::string bytes;
    bw_music::Track expectedTrack;
    {
        babelwires::ValueTreeRoot feature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                         babelwires::FileTypeT<smf::SmfSequence>::getType(
                                             testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.getTrcks0().activateAndGetTrack(2);

        // Require division 4 without making the long instrument-track times unrepresentable as Rational.
        bw_music::TrackBuilder global;
        global.addEvent(bw_music::TempoEvent(babelwires::Rational(1, 16), 100.0));
        sequence.getGlobal().set(global.finishAndGetTrack());

        bw_music::TrackBuilder state;
        state.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 4), 0.0));
        for (int i = 0; i < 8; ++i) {
            state.addEvent(bw_music::SustainEvent(16777215, (i % 2 == 0) ? 1.0 : 0.0));
        }
        state.addEvent(bw_music::SustainEvent(16, 1.0));
        sequence.getInstSt().activateAndGetTrack(2).set(state.finishAndGetTrack());
        const auto expected = sequence.getInstSt().tryGetTrack(2);
        ASSERT_TRUE(expected);
        expectedTrack = expected->get();

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, feature, output);
        ASSERT_TRUE(output);
        bytes = output.str();
    }

    babelwires::BufferDataSource rawSource(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    SmfEventRecorder recorder;
    smf::SmfByteParser byteParser(rawSource, recorder, testEnvironment.m_log);
    ASSERT_TRUE(byteParser.parse());
    ASSERT_EQ(recorder.m_division, 4);
    ASSERT_EQ(recorder.m_endTicks.size(), 1);
    EXPECT_EQ(recorder.m_endTicks[0], std::uint64_t{2147483780});
    EXPECT_EQ(recorder.timeOf(recorder.m_endTicks[0]), expectedTrack.getDuration());

    babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    auto parsed = smf::parseSmfSequence(source, testEnvironment.m_projectContext, testEnvironment.m_log);
    ASSERT_TRUE(parsed) << parsed.error().toString();
    smf::SmfSequence::ConstInstance loaded{(*parsed)->getChild(0)->as<babelwires::ValueTreeNode>()};
    const auto loadedState = loaded.getInstSt().tryGetTrack(2);
    ASSERT_TRUE(loadedState);
    EXPECT_EQ(loadedState->get().getDuration(), expectedTrack.getDuration());
    expectSameFilteredEvents<bw_music::SustainEvent>(expectedTrack, loadedState->get());
}

// Verify skipped events do not shift the timing of later supported instrument events.
// Write a tempo event on an instrument-state track before sustain, then check the warning and loaded sustain time.
TEST(SmfSaveLoadTest, unsupportedEventsDoNotShiftInstrumentState) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                         babelwires::FileTypeT<smf::SmfSequence>::getType(
                                             testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.getTrcks0().activateAndGetTrack(2);
        bw_music::TrackBuilder state;
        state.addEvent(bw_music::TempoEvent(babelwires::Rational(1, 4), 100.0));
        state.addEvent(bw_music::SustainEvent(babelwires::Rational(1, 4), 1.0));
        sequence.getInstSt().activateAndGetTrack(2).set(state.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_TRUE(testEnvironment.m_log.hasSubstring("Event could not be written"));
        bytes = output.str();
    }
    babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
    auto parsed = smf::parseSmfSequence(source, testEnvironment.m_projectContext, testEnvironment.m_log);
    ASSERT_TRUE(parsed) << parsed.error().toString();
    smf::SmfSequence::ConstInstance loaded{(*parsed)->getChild(0)->as<babelwires::ValueTreeNode>()};
    const auto loadedState = loaded.getInstSt().tryGetTrack(2);
    ASSERT_TRUE(loadedState);
    ASSERT_EQ(loadedState->get().getNumEvents(), 1);
    EXPECT_EQ(loadedState->get().begin()->getTimeSinceLastEvent(), babelwires::Rational(1, 2));
}

TEST(SmfSaveLoadTest, writesMappedInstrumentSelectionsFromBothTrackKinds) {
    using Spec = smf::GMSpecType::Value;
    using Instrument = bw_music::BuiltInInstruments;
    using Kind = RecordedMidiEvent::Kind;
    struct Case {
        Spec m_spec;
        Instrument::Value m_instrument;
        std::uint8_t m_bankMSB;
        std::uint8_t m_bankLSB;
        std::uint8_t m_program;
    };
    const Case cases[]{
        {Spec::GM, Instrument::Value::Gunsho, 0, 0, 127},
        {Spec::GM2, Instrument::Value::AcGrPW, 121, 1, 0},
        {Spec::XG, Instrument::Value::AcGrPW, 0, 1, 0},
        {Spec::GM2, Instrument::Value::AcGrPD, 121, 2, 0},
        {Spec::XG, Instrument::Value::AcGrPD, 0, 2, 0},
        {Spec::GM2, Instrument::Value::BrAcPW, 121, 1, 1},
        {Spec::XG, Instrument::Value::BrAcPW, 0, 1, 1},
        {Spec::GS, Instrument::Value::EurPia, 16, 0, 0},
        {Spec::XG, Instrument::Value::EurPia, 0, 18, 0},
        {Spec::GS, Instrument::Value::UprPia, 1, 0, 0},
        {Spec::XG, Instrument::Value::Dog, 64, 0, 48},
        {Spec::GM2, Instrument::Value::Hit6th, 121, 2, 55},
        {Spec::GS, Instrument::Value::Hit6th, 2, 0, 55},
        {Spec::XG, Instrument::Value::Hit6th, 0, 70, 55},
        {Spec::GM2, Instrument::Value::PulClv, 121, 1, 7},
        {Spec::GS, Instrument::Value::PulClv, 39, 0, 7},
        {Spec::GS, Instrument::Value::LogDru, 24, 0, 12},
        {Spec::XG, Instrument::Value::LogDru, 0, 98, 12},
        {Spec::GS, Instrument::Value::Suona, 32, 0, 111},
        {Spec::XG, Instrument::Value::Suona, 0, 98, 111},
        {Spec::GM2, Instrument::Value::HorseG, 121, 2, 123},
        {Spec::GS, Instrument::Value::HorseG, 2, 0, 123},
        {Spec::XG, Instrument::Value::HorseG, 64, 0, 49},
    };
    for (const auto& test : cases) {
        SCOPED_TRACE(static_cast<int>(test.m_spec));
        testUtils::TestEnvironment env;
        bw_music::registerLib(env.m_projectContext);
        ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
        std::string bytes;
        {
            babelwires::ValueTreeRoot valueTreeRoot(env.m_typeSystem,
                babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
            valueTreeRoot.setToDefault();
            smf::SmfSequence::Instance sequence{valueTreeRoot.getChild(0)->as<babelwires::ValueTreeNode>()};
            sequence.getMeta().getSpec().set(test.m_spec);

            bw_music::TrackBuilder channel;
            channel.addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 8), 60));
            channel.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 60));
            channel.addEvent(bw_music::SelectInstrumentEvent(
                babelwires::Rational(1, 4), Instrument::getIdentifierFromValue(test.m_instrument)));
            sequence.getTrcks0().activateAndGetTrack(2).set(channel.finishAndGetTrack(babelwires::Rational(3, 4)));
            bw_music::TrackBuilder state;
            state.addEvent(bw_music::SelectInstrumentEvent(
                babelwires::Rational(1, 4), Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi)));
            sequence.getInstSt().activateAndGetTrack(2).set(state.finishAndGetTrack());

            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(env.m_projectContext, env.m_log, valueTreeRoot, output);
            ASSERT_TRUE(output);
            bytes = output.str();
        }
        {
            babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
            SmfEventRecorder recorder;
            smf::SmfByteParser parser(source, recorder, env.m_log);
            ASSERT_TRUE(parser.parse());
            std::vector<RecordedMidiEvent> events;
            std::copy_if(recorder.m_events.begin(), recorder.m_events.end(), std::back_inserter(events),
                         [](const auto& e) { return e.m_kind != Kind::SysEx; });
            const std::size_t perSelection = (test.m_spec == Spec::GM) ? 1 : 3;
            ASSERT_EQ(events.size(), 2 + 2 * perSelection);
            EXPECT_EQ(events[0].m_kind, Kind::NoteOn);
            EXPECT_EQ(recorder.timeOf(events[0].m_ticks), babelwires::Rational(1, 8));
            const auto checkSelection = [&](std::size_t index, bw_music::Duration time, std::uint8_t msb,
                                            std::uint8_t lsb, std::uint8_t program) {
                if (test.m_spec != Spec::GM) {
                    EXPECT_EQ(events[index].m_kind, Kind::Control);
                    EXPECT_EQ(events[index].m_data1, 0);
                    EXPECT_EQ(events[index].m_data2, msb);
                    EXPECT_EQ(recorder.timeOf(events[index++].m_ticks), time);
                    EXPECT_EQ(events[index].m_kind, Kind::Control);
                    EXPECT_EQ(events[index].m_data1, 32);
                    EXPECT_EQ(events[index].m_data2, lsb);
                    EXPECT_EQ(recorder.timeOf(events[index++].m_ticks), time);
                }
                EXPECT_EQ(events[index].m_kind, Kind::Program);
                EXPECT_EQ(events[index].m_data1, program);
                EXPECT_EQ(recorder.timeOf(events[index].m_ticks), time);
            };
            const std::uint8_t pianoMSB = (test.m_spec == Spec::GM2) ? 121 : 0;
            checkSelection(1, babelwires::Rational(1, 4), pianoMSB, 0, 0);
            EXPECT_EQ(events[1 + perSelection].m_kind, Kind::NoteOff);
            checkSelection(2 + perSelection, babelwires::Rational(1, 2), test.m_bankMSB,
                           test.m_bankLSB, test.m_program);
            for (const auto& event : events) {
                EXPECT_EQ(event.m_channel, 2);
                EXPECT_EQ(event.m_track, 0);
            }
            EXPECT_EQ(recorder.timeOf(recorder.m_endTicks[0]), babelwires::Rational(3, 4));
        }
        {
            babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
            auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
            ASSERT_TRUE(result);
            smf::SmfSequence::ConstInstance loaded{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
            const auto state = loaded.getInstSt().tryGetTrack(2);
            ASSERT_TRUE(state);
            auto [it, end] = bw_music::iterateOver<bw_music::SelectInstrumentEvent>(state->get());
            ASSERT_NE(it, end);
            EXPECT_EQ(it->getInstrument(), Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi));
            ASSERT_NE(++it, end);
            EXPECT_EQ(it->getInstrument(), Instrument::getIdentifierFromValue(test.m_instrument));
            EXPECT_EQ(++it, end);
        }
    }
}

TEST(SmfSaveLoadTest, writesCompatibleUnknownAddressesWithoutInventingBanks) {
    using Spec = smf::GMSpecType::Value;
    using Kind = RecordedMidiEvent::Kind;
    struct Case {
        Spec m_target;
        Spec m_source;
        std::optional<babelwires::Byte> m_msb;
        std::optional<babelwires::Byte> m_lsb;
        babelwires::Byte m_program;
        bool m_written;
        const char* m_warning;
    };
    const Case cases[]{
        {Spec::NONE, Spec::NONE, std::nullopt, std::nullopt, 0, true, "unknown bank state"},
        {Spec::NONE, Spec::GS, 5, std::nullopt, 127, true, "unknown bank state"},
        {Spec::NONE, Spec::XG, std::nullopt, 7, 42, true, "unknown bank state"},
        {Spec::NONE, Spec::XG, 64, 127, 42, true, nullptr},
        {Spec::GM, Spec::GM, 5, 7, 127, true, nullptr},
        {Spec::GM, Spec::GM, 5, 7, 128, false, "Invalid MIDI instrument address"},
        {Spec::GM2, Spec::GM2, 121, 127, 127, true, nullptr},
        {Spec::XG, Spec::XG, 64, 127, 42, true, nullptr},
        {Spec::GS, Spec::GM2, 121, 127, 127, false, "cannot be written to spec"},
        {Spec::NONE, Spec::NONE, 128, 0, 0, false, "Invalid MIDI instrument address"},
        {Spec::NONE, Spec::NONE, 0, 0, 128, false, "Invalid MIDI instrument address"},
    };
    for (const auto& test : cases) {
        SCOPED_TRACE(static_cast<int>(test.m_target));
        SCOPED_TRACE(static_cast<int>(test.m_program));
        testUtils::TestEnvironment env;
        bw_music::registerLib(env.m_projectContext);
        ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
        std::string bytes;
        {
            babelwires::ValueTreeRoot valueTreeRoot(env.m_typeSystem,
                babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
            valueTreeRoot.setToDefault();
            smf::SmfSequence::Instance sequence{valueTreeRoot.getChild(0)->as<babelwires::ValueTreeNode>()};
            sequence.getMeta().getSpec().set(test.m_target);
            bw_music::TrackBuilder channel;
            channel.addEvent(bw_music::NoteOnEvent(babelwires::Rational(3, 4), 60));
            channel.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
            sequence.getTrcks0().activateAndGetTrack(3).set(channel.finishAndGetTrack(babelwires::Rational(5, 4)));
            bw_music::TrackBuilder state;
            state.addEvent(smf::UnknownMidiInstrumentEvent(babelwires::Rational(1, 4), 3, test.m_source,
                                                           test.m_program, test.m_msb, test.m_lsb));
            state.addEvent(bw_music::SelectInstrumentEvent(
                babelwires::Rational(1, 4),
                bw_music::BuiltInInstruments::getIdentifierFromValue(bw_music::BuiltInInstruments::Value::AcGrPi)));
            sequence.getInstSt().activateAndGetTrack(3).set(state.finishAndGetTrack());
            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(env.m_projectContext, env.m_log, valueTreeRoot, output);
            ASSERT_TRUE(output);
            if (test.m_warning) {
                EXPECT_TRUE(env.m_log.hasSubstring(test.m_warning));
            }
            if (test.m_target == Spec::NONE) {
                EXPECT_TRUE(env.m_log.hasSubstring("has no MIDI address in the"));
            }
            bytes = output.str();
        }
        {
            babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
            SmfEventRecorder recorder;
            smf::SmfByteParser parser(source, recorder, env.m_log);
            ASSERT_TRUE(parser.parse());
            std::vector<RecordedMidiEvent> rawSelection;
            for (const auto& event : recorder.m_events) {
                if (event.m_kind != Kind::SysEx &&
                    recorder.timeOf(event.m_ticks) == babelwires::Rational(1, 4)) {
                    rawSelection.push_back(event);
                }
            }
            const std::size_t expectedSize =
                test.m_written ? 1 + test.m_msb.has_value() + test.m_lsb.has_value() : 0;
            ASSERT_EQ(rawSelection.size(), expectedSize);
            std::size_t index = 0;
            if (test.m_written) {
                if (test.m_msb) {
                    EXPECT_EQ(rawSelection[index].m_kind, Kind::Control);
                    EXPECT_EQ(rawSelection[index].m_data1, 0);
                    EXPECT_EQ(rawSelection[index++].m_data2, *test.m_msb);
                }
                if (test.m_lsb) {
                    EXPECT_EQ(rawSelection[index].m_kind, Kind::Control);
                    EXPECT_EQ(rawSelection[index].m_data1, 32);
                    EXPECT_EQ(rawSelection[index++].m_data2, *test.m_lsb);
                }
                EXPECT_EQ(rawSelection[index].m_kind, Kind::Program);
                EXPECT_EQ(rawSelection[index].m_data1, test.m_program);
                for (const auto& event : rawSelection) {
                    EXPECT_EQ(event.m_channel, 3);
                }
            }
            const auto note = std::find_if(recorder.m_events.begin(), recorder.m_events.end(),
                [](const auto& event) { return event.m_kind == Kind::NoteOn; });
            ASSERT_NE(note, recorder.m_events.end());
            EXPECT_EQ(recorder.timeOf(note->m_ticks), babelwires::Rational(3, 4));
            EXPECT_EQ(recorder.timeOf(recorder.m_endTicks[0]), babelwires::Rational(5, 4));
            if (test.m_target != Spec::NONE) {
                const auto known = std::find_if(recorder.m_events.begin(), recorder.m_events.end(),
                    [&recorder](const auto& event) {
                        return event.m_kind == Kind::Program &&
                               recorder.timeOf(event.m_ticks) == babelwires::Rational(1, 2);
                    });
                ASSERT_NE(known, recorder.m_events.end());
                EXPECT_EQ(known->m_data1, 0);
                if ((test.m_target == Spec::GM) && !test.m_written) {
                    EXPECT_TRUE(recorder.m_controls.empty());
                }
            }
        }
        if (test.m_target != Spec::NONE) {
            babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
            auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
            ASSERT_TRUE(result);
            smf::SmfSequence::ConstInstance loaded{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
            const auto state = loaded.getInstSt().tryGetTrack(3);
            ASSERT_TRUE(state);
            auto [it, end] = bw_music::iterateOver<bw_music::SelectInstrumentEvent>(state->get());
            if (test.m_written) {
                ASSERT_NE(it, end);
                const auto* unknown = it->tryAs<smf::UnknownMidiInstrumentEvent>();
                ASSERT_NE(unknown, nullptr);
                EXPECT_EQ(unknown->getBankMSB(), test.m_msb);
                EXPECT_EQ(unknown->getBankLSB(), test.m_lsb);
                EXPECT_EQ(unknown->getProgram(), test.m_program);
                ++it;
            }
            ASSERT_NE(it, end);
            EXPECT_EQ(it->tryAs<smf::UnknownMidiInstrumentEvent>(), nullptr);
            EXPECT_EQ(it->getInstrument(), bw_music::BuiltInInstruments::getIdentifierFromValue(
                                                bw_music::BuiltInInstruments::Value::AcGrPi));
            EXPECT_EQ(++it, end);
        }
    }
}

TEST(SmfSaveLoadTest, selectsMelodicVoicesOnDefaultRhythmChannelsWhenSupported) {
    using Spec = smf::GMSpecType::Value;
    using Kind = RecordedMidiEvent::Kind;
    for (const Spec spec : {Spec::GM, Spec::GM2, Spec::GS, Spec::XG}) {
        SCOPED_TRACE(static_cast<int>(spec));
        testUtils::TestEnvironment env;
        bw_music::registerLib(env.m_projectContext);
        ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
        std::string bytes;
        {
            babelwires::ValueTreeRoot valueTreeRoot(env.m_typeSystem,
                babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
            valueTreeRoot.setToDefault();
            smf::SmfSequence::Instance sequence{valueTreeRoot.getChild(0)->as<babelwires::ValueTreeNode>()};
            sequence.getMeta().getSpec().set(spec);
            for (int channel : {9, 10}) {
                bw_music::TrackBuilder notes;
                notes.addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 2), 60));
                notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
                sequence.getTrcks0().activateAndGetTrack(channel).set(notes.finishAndGetTrack());
                bw_music::TrackBuilder state;
                state.addEvent(bw_music::SelectInstrumentEvent(
                    babelwires::Rational(1, 4),
                    bw_music::BuiltInInstruments::getIdentifierFromValue(bw_music::BuiltInInstruments::Value::AcGrPi)));
                sequence.getInstSt().activateAndGetTrack(channel).set(state.finishAndGetTrack());
            }
            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(env.m_projectContext, env.m_log, valueTreeRoot, output);
            ASSERT_TRUE(output);
            if (spec == Spec::GM) {
                EXPECT_TRUE(env.m_log.hasSubstring("cannot be represented in GM"));
            }
            bytes = output.str();
        }
        {
            babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
            SmfEventRecorder recorder;
            smf::SmfByteParser parser(source, recorder, env.m_log);
            ASSERT_TRUE(parser.parse());
            for (int channel : {9, 10}) {
                const auto program = std::find_if(recorder.m_events.begin(), recorder.m_events.end(),
                    [channel](const auto& event) { return event.m_kind == Kind::Program && event.m_channel == channel; });
                if ((spec == Spec::GM) && (channel == 9)) {
                    EXPECT_EQ(program, recorder.m_events.end());
                } else {
                    ASSERT_NE(program, recorder.m_events.end());
                    EXPECT_EQ(program->m_data1, 0);
                    EXPECT_EQ(recorder.timeOf(program->m_ticks), babelwires::Rational(1, 4));
                }
            }
            const std::vector<std::uint8_t> gsMelodicMode{0x41, 0x10, 0x42, 0x12, 0x40, 0x10, 0x15, 0, 0x1b, 0xf7};
            const auto mode = std::find_if(recorder.m_events.begin(), recorder.m_events.end(),
                [&gsMelodicMode](const auto& event) { return event.m_sysex == gsMelodicMode; });
            if (spec == Spec::GS) {
                ASSERT_NE(mode, recorder.m_events.end());
                EXPECT_EQ(recorder.timeOf(mode->m_ticks), babelwires::Rational(1, 4));
                const auto program = std::find_if(mode, recorder.m_events.end(),
                    [](const auto& event) { return event.m_kind == Kind::Program && event.m_channel == 9; });
                ASSERT_NE(program, recorder.m_events.end());
                EXPECT_EQ(program->m_ticks, mode->m_ticks);
            } else {
                EXPECT_EQ(mode, recorder.m_events.end());
            }
        }
        if (spec != Spec::GM) {
            babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
            auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
            ASSERT_TRUE(result);
            smf::SmfSequence::ConstInstance loaded{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
            for (int channel : {9, 10}) {
                const auto notes = loaded.getTrcks0().tryGetTrack(channel);
                ASSERT_TRUE(notes);
                auto [it, end] = bw_music::iterateOver<bw_music::NoteOnEvent>(notes->get());
                ASSERT_NE(it, end);
                EXPECT_EQ(it->getPitch(), 60);
                const auto state = loaded.getInstSt().tryGetTrack(channel);
                ASSERT_TRUE(state);
                ASSERT_NE(state->get().begin()->tryAs<bw_music::SelectInstrumentEvent>(), nullptr);
            }
        }
    }
}

TEST(SmfSaveLoadTest, percussionKitTakesPriorityOverMelodicSelection) {
    using Kind = RecordedMidiEvent::Kind;
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot valueTreeRoot(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        valueTreeRoot.setToDefault();
        smf::SmfSequence::Instance sequence{valueTreeRoot.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.getMeta().getSpec().set(smf::GMSpecType::Value::GM2);
        bw_music::TrackBuilder drums;
        drums.addEvent(bw_music::PercussionOnEvent(babelwires::Rational(1, 2), "Bass1"));
        drums.addEvent(bw_music::PercussionOffEvent(babelwires::Rational(1, 4), "Bass1"));
        sequence.getTrcks0().activateAndGetTrack(9).set(drums.finishAndGetTrack(1));
        bw_music::TrackBuilder state;
        state.addEvent(bw_music::SelectInstrumentEvent(
            babelwires::Rational(1, 4),
            bw_music::BuiltInInstruments::getIdentifierFromValue(bw_music::BuiltInInstruments::Value::Gunsho)));
        state.addEvent(smf::UnknownMidiInstrumentEvent(
            babelwires::Rational(1, 4), 9, smf::GMSpecType::Value::GM2, 127, 121, 127));
        sequence.getInstSt().activateAndGetTrack(9).set(state.finishAndGetTrack());
        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, valueTreeRoot, output);
        ASSERT_TRUE(output);
        EXPECT_TRUE(env.m_log.hasSubstring("channel uses a percussion kit"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        const auto programs = std::count_if(recorder.m_events.begin(), recorder.m_events.end(),
            [](const auto& event) { return event.m_kind == Kind::Program; });
        EXPECT_EQ(programs, 1);
        ASSERT_GE(recorder.m_controls.size(), 2);
        EXPECT_EQ(recorder.m_controls[0].m_value, 120);
        const auto note = std::find_if(recorder.m_events.begin(), recorder.m_events.end(),
            [](const auto& event) { return event.m_kind == Kind::NoteOn; });
        ASSERT_NE(note, recorder.m_events.end());
        EXPECT_EQ(recorder.timeOf(note->m_ticks), babelwires::Rational(1, 2));
        EXPECT_EQ(recorder.timeOf(recorder.m_endTicks[0]), 1);
    }
}

TEST(SmfSaveLoadTest, smf1SelectionsUseFirstHostAndKeepSourceTrackEvents) {
    using Spec = smf::GMSpecType::Value;
    using Instrument = bw_music::BuiltInInstruments;
    using Kind = RecordedMidiEvent::Kind;
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot valueTreeRoot(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        valueTreeRoot.setToDefault();
        smf::SmfSequence::Instance sequence{valueTreeRoot.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.getMeta().getSpec().set(Spec::GM);
        sequence.selectTag("SMF1");
        auto tracks = sequence.getTrcks1();
        ASSERT_TRUE(tracks.setSize(2));
        tracks.getEntry(0).activateAndGetTrack(2);
        bw_music::TrackBuilder channel;
        channel.addEvent(smf::UnknownMidiInstrumentEvent(babelwires::Rational(1, 8), 2, Spec::GM, 127, 5, 7));
        channel.addEvent(bw_music::SelectInstrumentEvent(
            babelwires::Rational(3, 8), Instrument::getIdentifierFromValue(Instrument::Value::Gunsho)));
        channel.addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 4), 60));
        channel.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
        tracks.getEntry(1).activateAndGetTrack(2).set(channel.finishAndGetTrack());
        bw_music::TrackBuilder state;
        state.addEvent(bw_music::SelectInstrumentEvent(
            babelwires::Rational(1, 4), Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi)));
        sequence.getInstSt().activateAndGetTrack(2).set(state.finishAndGetTrack(babelwires::Rational(3, 4)));
        bw_music::TrackBuilder unhosted;
        unhosted.addEvent(bw_music::SelectInstrumentEvent(0, Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi)));
        sequence.getInstSt().activateAndGetTrack(5).set(unhosted.finishAndGetTrack());
        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, valueTreeRoot, output);
        ASSERT_TRUE(output);
        EXPECT_TRUE(env.m_log.hasSubstring("Instrument state on channel 5 has no output track"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        std::vector<RecordedMidiEvent> programs;
        std::copy_if(recorder.m_events.begin(), recorder.m_events.end(), std::back_inserter(programs),
                     [](const auto& event) { return event.m_kind == Kind::Program; });
        ASSERT_EQ(programs.size(), 3);
        EXPECT_EQ(programs[0].m_track, 1);
        EXPECT_EQ(programs[0].m_data1, 127);
        EXPECT_EQ(recorder.timeOf(programs[0].m_ticks), babelwires::Rational(1, 8));
        EXPECT_EQ(programs[1].m_track, 0);
        EXPECT_EQ(programs[1].m_data1, 0);
        EXPECT_EQ(recorder.timeOf(programs[1].m_ticks), babelwires::Rational(1, 4));
        EXPECT_EQ(programs[2].m_track, 1);
        EXPECT_EQ(programs[2].m_data1, 127);
        EXPECT_EQ(recorder.timeOf(programs[2].m_ticks), babelwires::Rational(1, 2));
        ASSERT_EQ(recorder.m_endTicks.size(), 2);
        EXPECT_EQ(recorder.timeOf(recorder.m_endTicks[0]), babelwires::Rational(3, 4));
        EXPECT_EQ(recorder.timeOf(recorder.m_endTicks[1]), 1);
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
        ASSERT_TRUE(result);
        smf::SmfSequence::ConstInstance loaded{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
        const auto state = loaded.getInstSt().tryGetTrack(2);
        ASSERT_TRUE(state);
        auto [it, end] = bw_music::iterateOver<bw_music::SelectInstrumentEvent>(state->get());
        ASSERT_NE(it, end);
        ASSERT_NE(it->tryAs<smf::UnknownMidiInstrumentEvent>(), nullptr);
        ASSERT_NE(++it, end);
        EXPECT_EQ(it->getInstrument(), Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi));
        EXPECT_EQ(it->tryAs<smf::UnknownMidiInstrumentEvent>(), nullptr);
        ASSERT_NE(++it, end);
        EXPECT_EQ(it->getInstrument(), Instrument::getIdentifierFromValue(Instrument::Value::Gunsho));
        EXPECT_EQ(++it, end);
        EXPECT_FALSE(loaded.getInstSt().tryGetTrack(5));
    }
}

TEST(SmfSaveLoadTest, unknownGsSelectionSwitchesDefaultRhythmChannelToMelody) {
    using Kind = RecordedMidiEvent::Kind;
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot valueTreeRoot(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        valueTreeRoot.setToDefault();
        smf::SmfSequence::Instance sequence{valueTreeRoot.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.getMeta().getSpec().set(smf::GMSpecType::Value::GS);
        bw_music::TrackBuilder notes;
        notes.addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 2), 60));
        notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 60));
        sequence.getTrcks0().activateAndGetTrack(9).set(notes.finishAndGetTrack());
        bw_music::TrackBuilder state;
        state.addEvent(smf::UnknownMidiInstrumentEvent(
            babelwires::Rational(1, 4), 9, smf::GMSpecType::Value::GS, 99, 1, 1));
        sequence.getInstSt().activateAndGetTrack(9).set(state.finishAndGetTrack());
        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, valueTreeRoot, output);
        ASSERT_TRUE(output);
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        const std::vector<std::uint8_t> gsMelodicMode{0x41, 0x10, 0x42, 0x12, 0x40, 0x10, 0x15, 0, 0x1b, 0xf7};
        const auto mode = std::find_if(recorder.m_events.begin(), recorder.m_events.end(),
            [&gsMelodicMode](const auto& event) { return event.m_sysex == gsMelodicMode; });
        ASSERT_NE(mode, recorder.m_events.end());
        const auto msb = std::next(mode);
        ASSERT_NE(msb, recorder.m_events.end());
        EXPECT_EQ(msb->m_kind, Kind::Control);
        EXPECT_EQ(msb->m_data1, 0);
        EXPECT_EQ(msb->m_data2, 1);
        const auto lsb = std::next(msb);
        ASSERT_NE(lsb, recorder.m_events.end());
        EXPECT_EQ(lsb->m_kind, Kind::Control);
        EXPECT_EQ(lsb->m_data1, 32);
        EXPECT_EQ(lsb->m_data2, 1);
        const auto program = std::next(lsb);
        ASSERT_NE(program, recorder.m_events.end());
        EXPECT_EQ(program->m_kind, Kind::Program);
        EXPECT_EQ(program->m_data1, 99);
        EXPECT_EQ(mode->m_ticks, program->m_ticks);
        EXPECT_EQ(recorder.timeOf(program->m_ticks), babelwires::Rational(1, 4));
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
        ASSERT_TRUE(result);
        smf::SmfSequence::ConstInstance loaded{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
        const auto state = loaded.getInstSt().tryGetTrack(9);
        ASSERT_TRUE(state);
        const auto* unknown = state->get().begin()->tryAs<smf::UnknownMidiInstrumentEvent>();
        ASSERT_NE(unknown, nullptr);
        EXPECT_EQ(unknown->getBankMSB(), 1);
        EXPECT_EQ(unknown->getBankLSB(), 1);
        EXPECT_EQ(unknown->getProgram(), 99);
        const auto notes = loaded.getTrcks0().tryGetTrack(9);
        ASSERT_TRUE(notes);
        auto [it, end] = bw_music::iterateOver<bw_music::NoteOnEvent>(notes->get());
        ASSERT_NE(it, end);
        EXPECT_EQ(it->getPitch(), 60);
    }
}

TEST(SmfSaveLoadTest, unmappedSelectionsAreSkippedWithoutShiftingLaterNotes) {
    using Instrument = bw_music::BuiltInInstruments;
    using Kind = RecordedMidiEvent::Kind;
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot valueTreeRoot(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        valueTreeRoot.setToDefault();
        smf::SmfSequence::Instance sequence{valueTreeRoot.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.getMeta().getSpec().set(smf::GMSpecType::Value::GM);
        bw_music::TrackBuilder notes;
        notes.addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 2), 60));
        notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 2), 60));
        sequence.getTrcks0().activateAndGetTrack(2).set(notes.finishAndGetTrack(babelwires::Rational(5, 4)));
        bw_music::TrackBuilder state;
        // Note: This is not an UnknownMidiInstrumentEvent. The SmfWriter doesn't have any information
        // that would let it write a proper MIDI event for this unknown instrument.
        state.addEvent(bw_music::SelectInstrumentEvent(
            babelwires::Rational(1, 4), bw_music::UnknownInstruments::getUnknownInstrument(2)));
        state.addEvent(bw_music::SelectInstrumentEvent(
            babelwires::Rational(1, 4), Instrument::getIdentifierFromValue(Instrument::Value::AcGrPW)));
        state.addEvent(bw_music::SelectInstrumentEvent(
            babelwires::Rational(1, 4), Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi)));
        sequence.getInstSt().activateAndGetTrack(2).set(state.finishAndGetTrack());
        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, valueTreeRoot, output);
        ASSERT_TRUE(output);
        EXPECT_TRUE(env.m_log.hasSubstring("Unk03"));
        EXPECT_TRUE(env.m_log.hasSubstring("AcGrPW"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        const auto program = std::find_if(recorder.m_events.begin(), recorder.m_events.end(),
            [](const auto& event) { return event.m_kind == Kind::Program; });
        ASSERT_NE(program, recorder.m_events.end());
        EXPECT_EQ(program->m_data1, 0);
        EXPECT_EQ(recorder.timeOf(program->m_ticks), babelwires::Rational(3, 4));
        EXPECT_EQ(std::count_if(recorder.m_events.begin(), recorder.m_events.end(),
            [](const auto& event) { return event.m_kind == Kind::Program; }), 1);
        const auto note = std::find_if(recorder.m_events.begin(), recorder.m_events.end(),
            [](const auto& event) { return event.m_kind == Kind::NoteOn; });
        ASSERT_NE(note, recorder.m_events.end());
        EXPECT_EQ(recorder.timeOf(note->m_ticks), babelwires::Rational(1, 2));
        EXPECT_EQ(recorder.timeOf(recorder.m_endTicks[0]), babelwires::Rational(5, 4));
    }
}

TEST(SmfSaveLoadTest, unmappedCustomInstrumentSelectionIsWarnedAndSkipped) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot valueTreeRoot(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        valueTreeRoot.setToDefault();
        smf::SmfSequence::Instance sequence{valueTreeRoot.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.getMeta().getSpec().set(smf::GMSpecType::Value::GM);
        const auto custom = BW_SHORT_ID("Custom", "Custom Instrument", "45e4a449-dfb4-40d3-9972-4ee1586a508b");
        bw_music::TrackBuilder customState;
        customState.addEvent(bw_music::SelectInstrumentEvent(babelwires::Rational(1, 8), custom));
        sequence.getTrcks0().activateAndGetTrack(4);
        sequence.getInstSt().activateAndGetTrack(4).set(customState.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, valueTreeRoot, output);
        ASSERT_TRUE(output);
        EXPECT_TRUE(env.m_log.hasSubstring("Instrument Custom on channel 4 has no MIDI address"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        EXPECT_EQ(std::count_if(recorder.m_events.begin(), recorder.m_events.end(), [](const auto& event) {
            return event.m_kind == RecordedMidiEvent::Kind::Program;
        }), 0);
    }
}

TEST(SmfSaveLoadTest, textAndLyricsRoundTripWithChannelPrefixes) {
    for (const bool format1 : {false, true}) {
        testUtils::TestEnvironment env;
        bw_music::registerLib(env.m_projectContext);
        ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
        std::string bytes;
        {
            babelwires::ValueTreeRoot feature(env.m_typeSystem,
                babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
            feature.setToDefault();
            smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
            if (format1) {
                sequence.selectTag("SMF1");
                ASSERT_TRUE(sequence.getTrcks1().setSize(2));
            }
            auto tracks = format1 ? sequence.getTrcks1().getEntry(1) : sequence.getTrcks0();

            bw_music::TrackBuilder other;
            other.addEvent(bw_music::GenericTextEvent(0, u8"intro"));
            other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 4), u8"café\n"));
            other.addEvent(bw_music::LyricEvent(0, u8"line"));
            other.addEvent(bw_music::GenericTextEvent(0, u8""));
            tracks.activateAndGetOther().set(other.finishAndGetTrack(babelwires::Rational(3, 4)));

            bw_music::TrackBuilder channel2;
            channel2.addEvent(bw_music::NoteOnEvent(0, 0));
            channel2.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 16), u8"channel text"));
            channel2.addEvent(bw_music::LyricEvent(0, u8"lyric"));
            channel2.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 2), u8"later"));
            tracks.activateAndGetTrack(2).set(channel2.finishAndGetTrack());

            bw_music::TrackBuilder channel15;
            channel15.addEvent(bw_music::NoteOnEvent(0, 0));
            channel15.addEvent(bw_music::LyricEvent(babelwires::Rational(1, 8), u8"voice"));
            channel15.addEvent(bw_music::NoteOffEvent(babelwires::Rational(3, 8), 0));
            tracks.activateAndGetTrack(15).set(channel15.finishAndGetTrack());

            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
            ASSERT_TRUE(output);
            bytes = output.str();
        }
        {
            babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
            SmfEventRecorder recorder;
            smf::SmfByteParser parser(source, recorder, env.m_log);
            ASSERT_TRUE(parser.parse());
            const auto reset = std::find_if(recorder.m_events.begin(), recorder.m_events.end(), [](const auto& event) {
                return (event.m_kind == RecordedMidiEvent::Kind::NoteOff) &&
                       (event.m_channel == 2) && (event.m_data1 == 1);
            });
            ASSERT_NE(reset, recorder.m_events.end());
            EXPECT_EQ(recorder.timeOf(reset->m_ticks), babelwires::Rational(1, 4));
        }
        {
            babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
            auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
            ASSERT_TRUE(result) << result.error().toString();
            smf::SmfSequence::ConstInstance sequence{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
            const auto tracks = format1 ? sequence.getTrcks1().getEntry(1) : sequence.getTrcks0();
            if (format1) {
                EXPECT_FALSE(sequence.getTrcks1().getEntry(0).tryGetOther());
            }
            const auto other = tracks.tryGetOther();
            ASSERT_TRUE(other);
            EXPECT_EQ(other->get().getDuration(), babelwires::Rational(3, 4));
            ASSERT_EQ(other->get().getNumEvents(), 4);
            auto event = other->get().begin();
            EXPECT_EQ(event->as<bw_music::GenericTextEvent>().getText(), u8"intro");
            ++event;
            EXPECT_EQ(event->as<bw_music::GenericTextEvent>().getText(), u8"caf???");
            EXPECT_EQ(event->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
            ++event;
            EXPECT_EQ(event->as<bw_music::LyricEvent>().getText(), u8"line");
            ++event;
            EXPECT_EQ(event->as<bw_music::GenericTextEvent>().getText(), u8"");

            const auto channel2 = tracks.tryGetTrack(2);
            ASSERT_TRUE(channel2);
            ASSERT_EQ(channel2->get().getNumEvents(), 5);
            auto channelEvent = channel2->get().begin();
            EXPECT_EQ(channelEvent->as<bw_music::NoteOnEvent>().getPitch(), 0);
            ++channelEvent;
            EXPECT_EQ(channelEvent->as<bw_music::GenericTextEvent>().getText(), u8"channel text");
            EXPECT_EQ(channelEvent->getTimeSinceLastEvent(), babelwires::Rational(1, 16));
            ++channelEvent;
            EXPECT_EQ(channelEvent->as<bw_music::LyricEvent>().getText(), u8"lyric");
            ++channelEvent;
            EXPECT_EQ(channelEvent->as<bw_music::GenericTextEvent>().getText(), u8"later");

            const auto channel15 = tracks.tryGetTrack(15);
            ASSERT_TRUE(channel15);
            ASSERT_EQ(channel15->get().getNumEvents(), 3);
            auto voice = channel15->get().begin();
            EXPECT_NE(voice->tryAs<bw_music::NoteOnEvent>(), nullptr);
            ++voice;
            EXPECT_EQ(voice->as<bw_music::LyricEvent>().getText(), u8"voice");
            ++voice;
            EXPECT_NE(voice->tryAs<bw_music::NoteOffEvent>(), nullptr);
        }
    }
}

TEST(SmfSaveLoadTest, channelPrefixResetWarnsWhenAllPitchesAreActive) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    testUtils::TempFilePath path("prefix-reset-warning.mid");
    const std::string warning = "A MIDI no-op may stop a note on channel 0, pitch 0";
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        auto tracks = sequence.getTrcks0();

        bw_music::TrackBuilder channel;
        for (unsigned int pitch = 0; pitch < 128; ++pitch) {
            channel.addEvent(bw_music::NoteOnEvent(0, pitch));
        }
        channel.addEvent(bw_music::LyricEvent(babelwires::Rational(1, 8), u8"channel text"));
        for (unsigned int pitch = 0; pitch < 128; ++pitch) {
            channel.addEvent(bw_music::NoteOffEvent(pitch == 0 ? babelwires::Rational(3, 8) : 0, pitch));
        }
        tracks.activateAndGetTrack(0).set(channel.finishAndGetTrack());

        bw_music::TrackBuilder other;
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 4), u8"non-channel text"));
        other.addEvent(bw_music::LyricEvent(babelwires::Rational(1, 8), u8"unscoped lyric"));
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 4), u8"after reset"));
        tracks.activateAndGetOther().set(other.finishAndGetTrack());

        env.m_log.clear();
        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        bytes = output.str();
        const auto log = env.m_log.getLogContents();
        const auto firstWarning = log.find("Warning: " + warning);
        ASSERT_NE(firstWarning, std::string::npos);
        EXPECT_EQ(log.find("Warning: " + warning, firstWarning + warning.size()), std::string::npos);

        env.m_log.clear();
        const smf::SmfTargetFormat format;
        ASSERT_TRUE(format.writeToFile(env.m_projectContext, env.m_log, feature, path));
        EXPECT_TRUE(env.m_log.hasSubstring(warning));
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        int originalNoteOffs = 0;
        int resetNoteOffs = 0;
        for (const auto& event : recorder.m_events) {
            if (event.m_kind == RecordedMidiEvent::Kind::NoteOff) {
                if (recorder.timeOf(event.m_ticks) == babelwires::Rational(1, 4)) {
                    ++resetNoteOffs;
                    EXPECT_EQ(event.m_data1, 0);
                } else {
                    ++originalNoteOffs;
                    EXPECT_EQ(recorder.timeOf(event.m_ticks), babelwires::Rational(1, 2));
                }
            }
        }
        EXPECT_EQ(resetNoteOffs, 1);
        EXPECT_EQ(originalNoteOffs, 128);
    }
    {
        auto fileResult = babelwires::FileDataSource::open(path);
        ASSERT_TRUE(fileResult);
        auto source = std::move(*fileResult);
        auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
        ASSERT_TRUE(source.close());
        ASSERT_TRUE(result) << result.error().toString();
        smf::SmfSequence::ConstInstance sequence{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
        const auto tracks = sequence.getTrcks0();
        const auto channel = tracks.tryGetTrack(0);
        const auto other = tracks.tryGetOther();
        ASSERT_TRUE(channel);
        ASSERT_TRUE(other);
        int lyricCount = 0;
        bw_music::Duration time = 0;
        for (const auto& event : channel->get()) {
            time += event.getTimeSinceLastEvent();
            if (const auto* noteOff = event.tryAs<bw_music::NoteOffEvent>(); noteOff && noteOff->getPitch() == 0) {
                EXPECT_EQ(time, babelwires::Rational(1, 4));
            } else if (const auto* lyric = event.tryAs<bw_music::LyricEvent>()) {
                ++lyricCount;
                EXPECT_EQ(lyric->getText(), u8"channel text");
                EXPECT_EQ(time, babelwires::Rational(1, 8));
            }
        }
        EXPECT_EQ(lyricCount, 1);
        ASSERT_EQ(other->get().getNumEvents(), 3);
        auto text = other->get().begin();
        EXPECT_EQ(text->as<bw_music::GenericTextEvent>().getText(), u8"non-channel text");
        EXPECT_EQ(text->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
        ++text;
        EXPECT_EQ(text->as<bw_music::LyricEvent>().getText(), u8"unscoped lyric");
        EXPECT_EQ(text->getTimeSinceLastEvent(), babelwires::Rational(1, 8));
        ++text;
        EXPECT_EQ(text->as<bw_music::GenericTextEvent>().getText(), u8"after reset");
        EXPECT_EQ(text->getTimeSinceLastEvent(), babelwires::Rational(1, 4));
    }
}

TEST(SmfSaveLoadTest, prefixResetDoesNotReorderSimultaneousChannelEvents) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        auto tracks = sequence.getTrcks0();

        bw_music::TrackBuilder channel;
        for (unsigned int pitch = 0; pitch < 128; ++pitch) {
            channel.addEvent(bw_music::NoteOnEvent(0, pitch));
        }

        channel.addEvent(bw_music::LyricEvent(babelwires::Rational(1, 8), u8"first"));
        channel.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 0));
        channel.addEvent(bw_music::LyricEvent(0, u8"second"));
        for (unsigned int pitch = 1; pitch < 128; ++pitch) {
            channel.addEvent(bw_music::NoteOffEvent(pitch == 1 ? babelwires::Rational(1, 4) : 0, pitch));
        }
        tracks.activateAndGetTrack(0).set(channel.finishAndGetTrack());

        bw_music::TrackBuilder other;
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 4), u8"non-channel text"));
        tracks.activateAndGetOther().set(other.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_TRUE(env.m_log.hasSubstring("A MIDI no-op may stop a note on channel 0, pitch 0"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        EXPECT_EQ(std::count_if(recorder.m_events.begin(), recorder.m_events.end(), [&recorder](const auto& event) {
            return (event.m_kind == RecordedMidiEvent::Kind::NoteOff) && (event.m_channel == 0) &&
                   (event.m_data1 == 0) && (recorder.timeOf(event.m_ticks) == babelwires::Rational(1, 4));
        }), 2);
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
        ASSERT_TRUE(result) << result.error().toString();
        smf::SmfSequence::ConstInstance sequence{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
        const auto tracks = sequence.getTrcks0();
        const auto other = tracks.tryGetOther();
        const auto channel = tracks.tryGetTrack(0);
        ASSERT_TRUE(other);
        ASSERT_TRUE(channel);
        ASSERT_EQ(other->get().getNumEvents(), 1);
        EXPECT_EQ(other->get().begin()->as<bw_music::GenericTextEvent>().getText(), u8"non-channel text");
        auto lyrics = bw_music::iterateOver<bw_music::LyricEvent>(channel->get());
        auto it = lyrics.begin();
        ASSERT_NE(it, lyrics.end());
        EXPECT_EQ(it->getText(), u8"first");
        ASSERT_NE(++it, lyrics.end());
        EXPECT_EQ(it->getText(), u8"second");
        EXPECT_EQ(++it, lyrics.end());
    }
}

TEST(SmfSaveLoadTest, prefixResetAvoidsNotesInOtherSourceTracks) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.selectTag("SMF1");
        auto tracks = sequence.getTrcks1();
        ASSERT_TRUE(tracks.setSize(3));
        tracks.getEntry(2).activateAndGetTrack(4).set(makeAllPitchesTrack());

        bw_music::TrackBuilder notes;
        notes.addEvent(bw_music::NoteOnEvent(0, 0));
        notes.addEvent(bw_music::NoteOnEvent(babelwires::Rational(3, 8), 1));
        notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 0));
        notes.addEvent(bw_music::NoteOffEvent(0, 1));
        tracks.getEntry(0).activateAndGetTrack(4).set(notes.finishAndGetTrack());

        bw_music::TrackBuilder lyrics;
        lyrics.addEvent(bw_music::LyricEvent(babelwires::Rational(1, 8), u8"channel text"));
        tracks.getEntry(1).activateAndGetTrack(4).set(lyrics.finishAndGetTrack());
        bw_music::TrackBuilder other;
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 4), u8"non-channel text"));
        tracks.getEntry(1).activateAndGetOther().set(other.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        const auto reset = std::find_if(recorder.m_events.begin(), recorder.m_events.end(), [](const auto& event) {
            return (event.m_kind == RecordedMidiEvent::Kind::NoteOff) && (event.m_track == 1) &&
                   (event.m_channel == 4);
        });
        ASSERT_NE(reset, recorder.m_events.end());
        EXPECT_EQ(reset->m_data1, 1);
        EXPECT_EQ(recorder.timeOf(reset->m_ticks), babelwires::Rational(1, 4));
    }
}

TEST(SmfSaveLoadTest, prefixResetPreservesLongGapAndFutureNote) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    constexpr int maxDelta = 0x0fffffff;
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.selectTag("SMF1");
        auto tracks = sequence.getTrcks1();
        ASSERT_TRUE(tracks.setSize(2));

        bw_music::TrackBuilder notes;
        notes.addEvent(bw_music::NoteOnEvent(0, 0));
        notes.addEvent(bw_music::NoteOnEvent(babelwires::Rational(maxDelta + 1, 4), 1));
        notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 0));
        notes.addEvent(bw_music::NoteOffEvent(0, 1));
        tracks.getEntry(0).activateAndGetTrack(4).set(notes.finishAndGetTrack());

        bw_music::TrackBuilder lyrics;
        lyrics.addEvent(bw_music::LyricEvent(babelwires::Rational(maxDelta - 1, 4), u8"channel text"));
        tracks.getEntry(1).activateAndGetTrack(4).set(lyrics.finishAndGetTrack());
        bw_music::TrackBuilder other;
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(maxDelta, 4), u8"non-channel text"));
        tracks.getEntry(1).activateAndGetOther().set(other.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        const auto reset = std::find_if(recorder.m_events.begin(), recorder.m_events.end(), [](const auto& event) {
            return (event.m_kind == RecordedMidiEvent::Kind::NoteOff) && (event.m_track == 1) &&
                   (event.m_channel == 4);
        });
        ASSERT_NE(reset, recorder.m_events.end());
        EXPECT_EQ(reset->m_data1, 2);
        const auto note = std::find_if(recorder.m_events.begin(), recorder.m_events.end(), [](const auto& event) {
            return (event.m_kind == RecordedMidiEvent::Kind::NoteOn) && (event.m_track == 0) &&
                   (event.m_channel == 4) && (event.m_data1 == 1);
        });
        ASSERT_NE(note, recorder.m_events.end());
        EXPECT_EQ(reset->m_ticks, maxDelta);
        EXPECT_EQ(note->m_ticks, maxDelta + 1);
    }
}

TEST(SmfSaveLoadTest, prefixResetPrefersLowestNeverActivePitch) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.selectTag("SMF1");
        auto tracks = sequence.getTrcks1();
        ASSERT_TRUE(tracks.setSize(2));

        bw_music::TrackBuilder notes;
        notes.addEvent(bw_music::NoteOnEvent(0, 0));
        notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 0));
        notes.addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 2), 1));
        notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 1));
        tracks.getEntry(0).activateAndGetTrack(4).set(notes.finishAndGetTrack());

        bw_music::TrackBuilder lyrics;
        lyrics.addEvent(bw_music::LyricEvent(babelwires::Rational(1, 8), u8"channel text"));
        tracks.getEntry(1).activateAndGetTrack(4).set(lyrics.finishAndGetTrack());
        bw_music::TrackBuilder other;
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 2), u8"non-channel text"));
        tracks.getEntry(1).activateAndGetOther().set(other.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_FALSE(env.m_log.hasSubstring("A MIDI no-op may stop a note"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        const auto reset = std::find_if(recorder.m_events.begin(), recorder.m_events.end(), [](const auto& event) {
            return (event.m_kind == RecordedMidiEvent::Kind::NoteOff) && (event.m_track == 1) &&
                   (event.m_channel == 4);
        });
        ASSERT_NE(reset, recorder.m_events.end());
        EXPECT_EQ(reset->m_data1, 2);
        EXPECT_EQ(recorder.timeOf(reset->m_ticks), babelwires::Rational(1, 2));
    }
}

TEST(SmfSaveLoadTest, prefixResetReusesPitchBeforeFirstNote) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.selectTag("SMF1");
        auto tracks = sequence.getTrcks1();
        ASSERT_TRUE(tracks.setSize(2));
        tracks.getEntry(0).activateAndGetTrack(4).set(makeAllPitchesTrack());

        bw_music::TrackBuilder lyrics;
        lyrics.addEvent(bw_music::LyricEvent(0, u8"channel text"));
        tracks.getEntry(1).activateAndGetTrack(4).set(lyrics.finishAndGetTrack());
        bw_music::TrackBuilder other;
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 4), u8"non-channel text"));
        tracks.getEntry(1).activateAndGetOther().set(other.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_FALSE(env.m_log.hasSubstring("A MIDI no-op may stop a note"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        const auto reset = std::find_if(recorder.m_events.begin(), recorder.m_events.end(), [](const auto& event) {
            return (event.m_kind == RecordedMidiEvent::Kind::NoteOff) && (event.m_track == 1) &&
                   (event.m_channel == 4);
        });
        ASSERT_NE(reset, recorder.m_events.end());
        EXPECT_EQ(reset->m_data1, 0);
        EXPECT_EQ(recorder.timeOf(reset->m_ticks), babelwires::Rational(1, 4));
    }
}

TEST(SmfSaveLoadTest, prefixResetReusesPitchesAcrossTracks) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.selectTag("SMF1");
        auto tracks = sequence.getTrcks1();
        ASSERT_TRUE(tracks.setSize(4));
        tracks.getEntry(3).activateAndGetTrack(4).set(makeAllPitchesTrack());

        bw_music::TrackBuilder first;
        first.addEvent(bw_music::NoteOnEvent(0, 0));
        first.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 0));
        tracks.getEntry(0).activateAndGetTrack(4).set(first.finishAndGetTrack());

        bw_music::TrackBuilder second;
        second.addEvent(bw_music::NoteOnEvent(0, 0));
        second.addEvent(bw_music::NoteOnEvent(0, 1));
        second.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 1));
        second.addEvent(bw_music::NoteOffEvent(babelwires::Rational(3, 8), 0));
        tracks.getEntry(1).activateAndGetTrack(4).set(second.finishAndGetTrack());

        bw_music::TrackBuilder lyrics;
        lyrics.addEvent(bw_music::LyricEvent(babelwires::Rational(1, 8), u8"first"));
        lyrics.addEvent(bw_music::LyricEvent(babelwires::Rational(3, 8), u8"second"));
        lyrics.addEvent(bw_music::LyricEvent(babelwires::Rational(3, 8), u8"third"));
        tracks.getEntry(2).activateAndGetTrack(4).set(lyrics.finishAndGetTrack());
        bw_music::TrackBuilder other;
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(3, 8), u8"first"));
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 4), u8"second"));
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(3, 4), u8"third"));
        tracks.getEntry(2).activateAndGetOther().set(other.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_FALSE(env.m_log.hasSubstring("A MIDI no-op may stop a note"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        std::vector<RecordedMidiEvent> resets;
        for (const auto& event : recorder.m_events) {
            if ((event.m_kind == RecordedMidiEvent::Kind::NoteOff) && (event.m_track == 2) &&
                (event.m_channel == 4)) {
                resets.push_back(event);
            }
        }
        ASSERT_EQ(resets.size(), 3);
        EXPECT_EQ(resets[0].m_data1, 1);
        EXPECT_EQ(recorder.timeOf(resets[0].m_ticks), babelwires::Rational(3, 8));
        EXPECT_EQ(resets[1].m_data1, 0);
        EXPECT_EQ(recorder.timeOf(resets[1].m_ticks), babelwires::Rational(5, 8));
        EXPECT_EQ(resets[2].m_data1, 0);
        EXPECT_EQ(recorder.timeOf(resets[2].m_ticks), babelwires::Rational(11, 8));
    }
}

TEST(SmfSaveLoadTest, prefixResetProtectsNotesAtSameOutputTick) {
    for (const bool rounded : {false, true}) {
        SCOPED_TRACE(rounded);
        testUtils::TestEnvironment env;
        bw_music::registerLib(env.m_projectContext);
        ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
        std::string bytes;
        {
            babelwires::ValueTreeRoot feature(env.m_typeSystem,
                babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
            feature.setToDefault();
            smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
            sequence.selectTag("SMF1");
            auto tracks = sequence.getTrcks1();
            ASSERT_TRUE(tracks.setSize(3));
            tracks.getEntry(2).activateAndGetTrack(4).set(makeAllPitchesTrack());

            bw_music::TrackBuilder notes;
            if (rounded) {
                notes.addEvent(bw_music::NoteOnEvent(babelwires::Rational(5, 524272), 0));
                notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 131068), 0));
            } else {
                notes.addEvent(bw_music::NoteOnEvent(0, 0));
                notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 0));
                notes.addEvent(bw_music::NoteOnEvent(0, 1));
                notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 1));
            }
            tracks.getEntry(0).activateAndGetTrack(4).set(notes.finishAndGetTrack());

            bw_music::TrackBuilder lyrics;
            lyrics.addEvent(bw_music::LyricEvent(
                rounded ? babelwires::Rational(1, 262136) : babelwires::Rational(1, 8), u8"channel text"));
            tracks.getEntry(1).activateAndGetTrack(4).set(lyrics.finishAndGetTrack());
            bw_music::TrackBuilder other;
            other.addEvent(bw_music::GenericTextEvent(
                rounded ? babelwires::Rational(1, 131068) : babelwires::Rational(1, 4), u8"non-channel text"));
            tracks.getEntry(1).activateAndGetOther().set(other.finishAndGetTrack());

            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
            ASSERT_TRUE(output);
            EXPECT_FALSE(env.m_log.hasSubstring("A MIDI no-op may stop a note"));
            bytes = output.str();
        }
        {
            babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
            SmfEventRecorder recorder;
            smf::SmfByteParser parser(source, recorder, env.m_log);
            ASSERT_TRUE(parser.parse());
            const auto reset = std::find_if(recorder.m_events.begin(), recorder.m_events.end(), [](const auto& event) {
                return (event.m_kind == RecordedMidiEvent::Kind::NoteOff) && (event.m_track == 1) &&
                       (event.m_channel == 4);
            });
            ASSERT_NE(reset, recorder.m_events.end());
            EXPECT_EQ(reset->m_data1, rounded ? 1 : 2);
            if (rounded) {
                EXPECT_EQ(recorder.m_division, 32767);
                EXPECT_EQ(reset->m_ticks, 1);
            } else {
                EXPECT_EQ(recorder.timeOf(reset->m_ticks), babelwires::Rational(1, 4));
            }
        }
    }
}

TEST(SmfSaveLoadTest, prefixResetReusesPitchOnTickAfterNoteEnds) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.selectTag("SMF1");
        auto tracks = sequence.getTrcks1();
        ASSERT_TRUE(tracks.setSize(3));
        tracks.getEntry(2).activateAndGetTrack(4).set(makeAllPitchesTrack());

        bw_music::TrackBuilder notes;
        notes.addEvent(bw_music::NoteOnEvent(0, 0));
        notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 4), 0));
        notes.addEvent(bw_music::NoteOnEvent(babelwires::Rational(1, 16), 1));
        notes.addEvent(bw_music::NoteOffEvent(babelwires::Rational(1, 8), 1));
        tracks.getEntry(0).activateAndGetTrack(4).set(notes.finishAndGetTrack());

        bw_music::TrackBuilder lyrics;
        lyrics.addEvent(bw_music::LyricEvent(babelwires::Rational(1, 8), u8"first"));
        lyrics.addEvent(bw_music::LyricEvent(babelwires::Rational(1, 8), u8"second"));
        tracks.getEntry(1).activateAndGetTrack(4).set(lyrics.finishAndGetTrack());
        bw_music::TrackBuilder other;
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 4), u8"first"));
        other.addEvent(bw_music::GenericTextEvent(babelwires::Rational(1, 16), u8"second"));
        tracks.getEntry(1).activateAndGetOther().set(other.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_FALSE(env.m_log.hasSubstring("A MIDI no-op may stop a note"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        ASSERT_EQ(recorder.m_division, 4);
        std::vector<RecordedMidiEvent> resets;
        for (const auto& event : recorder.m_events) {
            if ((event.m_kind == RecordedMidiEvent::Kind::NoteOff) && (event.m_track == 1) &&
                (event.m_channel == 4)) {
                resets.push_back(event);
            }
        }
        ASSERT_EQ(resets.size(), 2);
        EXPECT_EQ(resets[0].m_ticks, 4);
        EXPECT_EQ(resets[0].m_data1, 1);
        EXPECT_EQ(resets[1].m_ticks, 5);
        EXPECT_EQ(resets[1].m_data1, 0);
    }
}

TEST(SmfSaveLoadTest, longGapPaddingRestoresChannelPrefix) {
    constexpr int maxDelta = 0x0fffffff;
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        bw_music::TrackBuilder lyrics;
        lyrics.addEvent(bw_music::LyricEvent(0, u8"first"));
        lyrics.addEvent(bw_music::LyricEvent(babelwires::Rational(maxDelta + 1, 4), u8"second"));
        sequence.getTrcks0().activateAndGetTrack(4).set(lyrics.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_FALSE(env.m_log.hasSubstring("A MIDI no-op may stop a note"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        const auto padding = std::find_if(recorder.m_events.begin(), recorder.m_events.end(), [](const auto& event) {
            return (event.m_kind == RecordedMidiEvent::Kind::NoteOff) && (event.m_channel == 4);
        });
        ASSERT_NE(padding, recorder.m_events.end());
        EXPECT_EQ(padding->m_ticks, maxDelta);
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
        ASSERT_TRUE(result) << result.error().toString();
        smf::SmfSequence::ConstInstance sequence{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
        const auto tracks = sequence.getTrcks0();
        EXPECT_FALSE(tracks.tryGetOther());
        const auto channel = tracks.tryGetTrack(4);
        ASSERT_TRUE(channel);
        ASSERT_EQ(channel->get().getNumEvents(), 2);
        auto lyric = channel->get().begin();
        EXPECT_EQ(lyric->as<bw_music::LyricEvent>().getText(), u8"first");
        ++lyric;
        EXPECT_EQ(lyric->as<bw_music::LyricEvent>().getText(), u8"second");
        EXPECT_EQ(lyric->getTimeSinceLastEvent(), babelwires::Rational(maxDelta + 1, 4));
    }
}

TEST(SmfSaveLoadTest, longGapPaddingWithNoChannelTracks) {
    constexpr int maxDelta = 0x0fffffff;
    const bw_music::Duration duration(2 * maxDelta + 2, 4);
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    std::string bytes;
    {
        babelwires::ValueTreeRoot feature(env.m_typeSystem,
            babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_typeSystem));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        bw_music::TrackBuilder other;
        other.addEvent(bw_music::GenericTextEvent(duration, u8"after gap"));
        sequence.getTrcks0().activateAndGetOther().set(other.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(env.m_projectContext, env.m_log, feature, output);
        ASSERT_TRUE(output);
        EXPECT_FALSE(env.m_log.hasSubstring("A MIDI no-op may stop a note"));
        bytes = output.str();
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        SmfEventRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        int padding = 0;
        for (const auto& event : recorder.m_events) {
            if (event.m_kind == RecordedMidiEvent::Kind::NoteOff) {
                ++padding;
                EXPECT_EQ(event.m_channel, 0);
                EXPECT_EQ(event.m_ticks, static_cast<std::uint64_t>(padding) * maxDelta);
            }
        }
        EXPECT_EQ(padding, 2);
        ASSERT_EQ(recorder.m_endTicks.size(), 1);
        EXPECT_EQ(recorder.m_endTicks.front(), 2 * maxDelta + 2);
    }
    {
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto result = smf::parseSmfSequence(source, env.m_projectContext, env.m_log);
        ASSERT_TRUE(result) << result.error().toString();
        smf::SmfSequence::ConstInstance sequence{(*result)->getChild(0)->as<babelwires::ValueTreeNode>()};
        const auto tracks = sequence.getTrcks0();
        const auto channel = tracks.tryGetTrack(0);
        const auto other = tracks.tryGetOther();
        ASSERT_TRUE(channel);
        ASSERT_TRUE(other);
        // Channel 0 was added because there was nowhere to put events. However, it is empty.
        EXPECT_EQ(channel->get().getNumEvents(), 0);
        ASSERT_EQ(other->get().getNumEvents(), 1);
        EXPECT_EQ(other->get().begin()->as<bw_music::GenericTextEvent>().getText(), u8"after gap");
        EXPECT_EQ(other->get().begin()->getTimeSinceLastEvent(), duration);
        EXPECT_EQ(other->get().getDuration(), duration);
    }
}

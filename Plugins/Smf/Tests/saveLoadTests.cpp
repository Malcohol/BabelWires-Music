#include <gtest/gtest.h>

#include <Smf/libRegistration.hpp>
#include <Smf/smfParser.hpp>
#include <Smf/smfWriter.hpp>

#include <MusicLib/Types/Track/TrackEvents/expressionEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/instrumentEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/notePressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/panEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/percussionEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/pitchBendEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/pressureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/sustainEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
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

#include <array>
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

    const auto expectedTempoStorage = bw_music::TempoValue::assertFromMicrosecondsPerQuaternote(500001u);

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

    EXPECT_FALSE(smfSequence.getTrcks0().tryGetTrack(0));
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

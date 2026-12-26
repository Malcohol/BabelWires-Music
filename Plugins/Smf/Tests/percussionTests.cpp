#include <gtest/gtest.h>

#include <Smf/Parsing/smfByteParser.hpp>
#include <Smf/Percussion/gm2AnalogPercussionSet.hpp>
#include <Smf/Percussion/gm2BrushPercussionSet.hpp>
#include <Smf/Percussion/gm2ElectronicPercussionSet.hpp>
#include <Smf/Percussion/gm2JazzPercussionSet.hpp>
#include <Smf/Percussion/gm2OrchestraPercussionSet.hpp>
#include <Smf/Percussion/gm2PowerPercussionSet.hpp>
#include <Smf/Percussion/gm2RoomPercussionSet.hpp>
#include <Smf/Percussion/gm2SFXPercussionSet.hpp>
#include <Smf/Percussion/gm2StandardPercussionSet.hpp>
#include <Smf/Percussion/gs808909PercussionSet.hpp>
#include <Smf/Percussion/gsBrushPercussionSet.hpp>
#include <Smf/Percussion/gsElectronicPercussionSet.hpp>
#include <Smf/Percussion/gsJazzPercussionSet.hpp>
#include <Smf/Percussion/gsOrchestraPercussionSet.hpp>
#include <Smf/Percussion/gsPowerPercussionSet.hpp>
#include <Smf/Percussion/gsRoomPercussionSet.hpp>
#include <Smf/Percussion/gsSFXPercussionSet.hpp>
#include <Smf/Percussion/gsStandard1PercussionSet.hpp>
#include <Smf/Percussion/xgAnalogPercussionSet.hpp>
#include <Smf/Percussion/xgBrushPercussionSet.hpp>
#include <Smf/Percussion/xgClassicPercussionSet.hpp>
#include <Smf/Percussion/xgElectroPercussionSet.hpp>
#include <Smf/Percussion/xgJazzPercussionSet.hpp>
#include <Smf/Percussion/xgRockPercussionSet.hpp>
#include <Smf/Percussion/xgRoomPercussionSet.hpp>
#include <Smf/Percussion/xgSFX1PercussionSet.hpp>
#include <Smf/Percussion/xgSFX2PercussionSet.hpp>
#include <Smf/Percussion/xgStandard1PercussionSet.hpp>
#include <Smf/gmSpec.hpp>
#include <Smf/libRegistration.hpp>
#include <Smf/smfParser.hpp>
#include <Smf/smfWriter.hpp>

#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/percussionEvents.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/Utilities/filteredTrackIterator.hpp>
#include <MusicLib/libRegistration.hpp>

#include <BabelWiresLib/Types/File/fileTypeT.hpp>

#include <BaseLib/IO/bufferDataSource.hpp>
#include <BaseLib/IO/fileDataSource.hpp>

#include <Tests/TestUtils/seqTestUtils.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <Tests/TestUtils/equalSets.hpp>
#include <Tests/TestUtils/tempFilePath.hpp>

#include <sstream>

namespace {
    class ProgramRecorder : public smf::SmfEventConsumer {
        class TrackConsumer : public smf::SmfTrackEventConsumer {
          public:
            explicit TrackConsumer(ProgramRecorder& owner) : m_owner(owner) {}

            babelwires::ResultT<EventHandlingResult> onProgramChange(TimeInfo, std::uint8_t channel,
                                                                     std::uint8_t program) override {
                m_owner.m_programs.emplace_back(channel, program);
                return EventHandlingResult::AccumulateTime;
            }

          private:
            ProgramRecorder& m_owner;
        };

      public:
        std::unique_ptr<smf::SmfTrackEventConsumer> onTrack(std::uint16_t) override {
            return std::make_unique<TrackConsumer>(*this);
        }

        std::vector<std::pair<std::uint8_t, std::uint8_t>> m_programs;
    };

    struct PercussionTestData {
        smf::GMSpecType::Value m_specificationId;
        babelwires::ShortId m_instrumentId0;
        babelwires::ShortId m_instrumentId1;
        babelwires::ShortId m_instrumentId2;
    };
} // namespace

TEST(SmfPercussionTest, percussionKitAddressesUseZeroBasedPrograms) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    smf::StandardPercussionSets sets(env.m_projectContext);
    using Spec = smf::GMSpecType::Value;
    struct Case {
        Spec m_spec;
        const bw_music::PercussionSetWithPitchMap* m_set;
        babelwires::Byte m_bank;
        babelwires::Byte m_program;
    };
    const auto& types = env.m_typeSystem;
    const Case cases[]{
        {Spec::GM2, types.getRegisteredType<smf::GM2StandardPercussionSet>().get(), 120, 0},
        {Spec::GM2, types.getRegisteredType<smf::GM2RoomPercussionSet>().get(), 120, 8},
        {Spec::GM2, types.getRegisteredType<smf::GM2PowerPercussionSet>().get(), 120, 16},
        {Spec::GM2, types.getRegisteredType<smf::GM2ElectronicPercussionSet>().get(), 120, 24},
        {Spec::GM2, types.getRegisteredType<smf::GM2AnalogPercussionSet>().get(), 120, 25},
        {Spec::GM2, types.getRegisteredType<smf::GM2JazzPercussionSet>().get(), 120, 32},
        {Spec::GM2, types.getRegisteredType<smf::GM2BrushPercussionSet>().get(), 120, 40},
        {Spec::GM2, types.getRegisteredType<smf::GM2OrchestraPercussionSet>().get(), 120, 48},
        {Spec::GM2, types.getRegisteredType<smf::GM2SFXPercussionSet>().get(), 120, 56},
        {Spec::GS, types.getRegisteredType<smf::GsStandard1PercussionSet>().get(), 2, 0},
        {Spec::GS, types.getRegisteredType<smf::GsRoomPercussionSet>().get(), 2, 8},
        {Spec::GS, types.getRegisteredType<smf::GsPowerPercussionSet>().get(), 2, 16},
        {Spec::GS, types.getRegisteredType<smf::GsElectronicPercussionSet>().get(), 2, 24},
        {Spec::GS, types.getRegisteredType<smf::Gs808909PercussionSet>().get(), 2, 25},
        {Spec::GS, types.getRegisteredType<smf::GsJazzPercussionSet>().get(), 2, 32},
        {Spec::GS, types.getRegisteredType<smf::GsBrushPercussionSet>().get(), 2, 40},
        {Spec::GS, types.getRegisteredType<smf::GsOrchestraPercussionSet>().get(), 2, 48},
        {Spec::GS, types.getRegisteredType<smf::GsSFXPercussionSet>().get(), 2, 56},
        {Spec::XG, types.getRegisteredType<smf::XgStandard1PercussionSet>().get(), 127, 0},
        {Spec::XG, types.getRegisteredType<smf::XgRoomPercussionSet>().get(), 127, 8},
        {Spec::XG, types.getRegisteredType<smf::XgRockPercussionSet>().get(), 127, 16},
        {Spec::XG, types.getRegisteredType<smf::XgElectroPercussionSet>().get(), 127, 24},
        {Spec::XG, types.getRegisteredType<smf::XgAnalogPercussionSet>().get(), 127, 25},
        {Spec::XG, types.getRegisteredType<smf::XgJazzPercussionSet>().get(), 127, 32},
        {Spec::XG, types.getRegisteredType<smf::XgBrushPercussionSet>().get(), 127, 40},
        {Spec::XG, types.getRegisteredType<smf::XgClassicPercussionSet>().get(), 127, 48},
        {Spec::XG, types.getRegisteredType<smf::XgSFX1PercussionSet>().get(), 126, 0},
        {Spec::XG, types.getRegisteredType<smf::XgSFX2PercussionSet>().get(), 126, 1},
    };
    for (const auto& test : cases) {
        SCOPED_TRACE(static_cast<int>(test.m_program));
        ASSERT_NE(test.m_set, nullptr);
        const auto setup = sets.getChannelSetupInfoFromPercussionSet(test.m_set, 9);
        ASSERT_TRUE(setup);
        EXPECT_EQ(setup->m_bankMSB, test.m_bank);
        EXPECT_EQ(setup->m_bankLSB, 0);
        EXPECT_EQ(setup->m_program, test.m_program);
        EXPECT_EQ(sets.getPercussionSetFromChannelSetupInfo(test.m_spec, *setup), test.m_set);
    }
    const auto* gsElectronic = types.getRegisteredType<smf::GsElectronicPercussionSet>().get();
    EXPECT_EQ(sets.getPercussionSetFromChannelSetupInfo(Spec::GS, {0, 0, 26, 1}), gsElectronic);
}

TEST(SmfPercussionTest, writesRawPercussionProgramBytes) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    ASSERT_TRUE(smf::registerLib(env.m_projectContext, env.m_log));
    using Spec = smf::GMSpecType::Value;
    struct Case {
        Spec m_spec;
        std::array<babelwires::ShortId, 3> m_instruments;
        std::uint8_t m_program;
    };
    const Case cases[]{
        {Spec::GM2, {"GFret", "Bubble", "Dog"}, 56},
        {Spec::GM2, {"AcBass", "RLwTm2", "RHiTm1"}, 8},
        {Spec::GS, {"SnrRll", "ELwTm2", "RevCym"}, 24},
        {Spec::GS, {"Bs909", "ELwTm2", "Bs808"}, 25},
        {Spec::XG, {"PckScr", "Thnder", "XgMaou"}, 0},
        {Spec::XG, {"DoorCr", "Aplaus", "XgCstr"}, 1},
    };
    for (const auto& test : cases) {
        SCOPED_TRACE(static_cast<int>(test.m_program));
        std::string bytes;
        {
            babelwires::ValueTreeRoot valueTreeNode(env.m_projectContext.get<babelwires::TypeSystem>(),
                babelwires::FileTypeT<smf::SmfSequence>::getType(env.m_projectContext.get<babelwires::TypeSystem>()));
            valueTreeNode.setToDefault();
            smf::SmfSequence::Instance sequence{valueTreeNode.getChild(0)->as<babelwires::ValueTreeNode>()};
            sequence.getMeta().getSpec().set(test.m_spec);
            bw_music::TrackBuilder builder;
            for (const auto instrument : test.m_instruments) {
                builder.addEvent(bw_music::PercussionOnEvent(0, instrument));
                builder.addEvent(bw_music::PercussionOffEvent(babelwires::Rational(1, 4), instrument));
            }
            sequence.getTrcks0().activateAndGetTrack(9).set(builder.finishAndGetTrack());
            std::ostringstream output(std::ios_base::out | std::ios_base::binary);
            smf::writeToSmf(env.m_projectContext, env.m_log, valueTreeNode, output);
            ASSERT_TRUE(output);
            bytes = output.str();
        }
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        ProgramRecorder recorder;
        smf::SmfByteParser parser(source, recorder, env.m_log);
        ASSERT_TRUE(parser.parse());
        ASSERT_EQ(recorder.m_programs.size(), 1);
        EXPECT_EQ(recorder.m_programs.front().first, 9);
        EXPECT_EQ(recorder.m_programs.front().second, test.m_program);
    }
}

class SmfStandardPercussionTest : public testing::TestWithParam<PercussionTestData> {};

TEST_P(SmfStandardPercussionTest, saveLoad) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    const PercussionTestData& testData = GetParam();

    testUtils::TempFilePath tempFile("standardPercussion.mid",
                                     smf::GMSpecType::getIdentifierFromValue(testData.m_specificationId).toString());

    {
        babelwires::ValueTreeRoot smfFeature(
            testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
            babelwires::FileTypeT<smf::SmfSequence>::getType(testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();

        smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};
        smfType.getMeta().getSpec().set(testData.m_specificationId);

        auto track9 = smfType.getTrcks0().activateAndGetTrack(9);

        bw_music::TrackBuilder track;

        track.addEvent(bw_music::PercussionOnEvent{0, testData.m_instrumentId0});
        track.addEvent(bw_music::PercussionOffEvent{babelwires::Rational(1, 4), testData.m_instrumentId0});
        track.addEvent(bw_music::PercussionOnEvent{0, testData.m_instrumentId1});
        track.addEvent(bw_music::PercussionOffEvent{babelwires::Rational(1, 4), testData.m_instrumentId1});
        track.addEvent(bw_music::PercussionOnEvent{0, testData.m_instrumentId2});
        track.addEvent(bw_music::PercussionOffEvent{babelwires::Rational(1, 4), testData.m_instrumentId2});

        track9.set(track.finishAndGetTrack());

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

        auto track9 = tracks.tryGetTrack(9);
        ASSERT_TRUE(track9);

        const auto& track = track9->get();

        auto categoryMap = track.getNumEventGroupsByCategory();
        EXPECT_EQ(categoryMap.find(bw_music::NoteEvent::getNoteEventCategory()), categoryMap.end());
        EXPECT_NE(categoryMap.find(bw_music::PercussionEvent::getPercussionEventCategory()), categoryMap.end());

        auto span = bw_music::iterateOver<bw_music::PercussionEvent>(track);

        auto it = span.begin();
        ASSERT_NE(it, span.end());
        EXPECT_EQ(it->tryAs<bw_music::PercussionOnEvent>()->getInstrument(), testData.m_instrumentId0);
        ++it;
        ASSERT_NE(it, span.end());
        EXPECT_EQ(it->tryAs<bw_music::PercussionOffEvent>()->getInstrument(), testData.m_instrumentId0);
        ++it;
        ASSERT_NE(it, span.end());
        EXPECT_EQ(it->tryAs<bw_music::PercussionOnEvent>()->getInstrument(), testData.m_instrumentId1);
        ++it;
        ASSERT_NE(it, span.end());
        EXPECT_EQ(it->tryAs<bw_music::PercussionOffEvent>()->getInstrument(), testData.m_instrumentId1);
        ++it;
        ASSERT_NE(it, span.end());
        EXPECT_EQ(it->tryAs<bw_music::PercussionOnEvent>()->getInstrument(), testData.m_instrumentId2);
        ++it;
        ASSERT_NE(it, span.end());
        EXPECT_EQ(it->tryAs<bw_music::PercussionOffEvent>()->getInstrument(), testData.m_instrumentId2);
        ++it;
        EXPECT_EQ(it, span.end());
    }
}

TEST(SmfPercussionTest, instrumentStateContributesToKitSelection) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    for (const bool format1 : {false, true}) {
        SCOPED_TRACE(format1);
        babelwires::ValueTreeRoot feature(testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
                                         babelwires::FileTypeT<smf::SmfSequence>::getType(
                                             testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        feature.setToDefault();
        smf::SmfSequence::Instance sequence{feature.getChild(0)->as<babelwires::ValueTreeNode>()};
        sequence.getMeta().getSpec().set(smf::GMSpecType::Value::GM2);
        if (format1) {
            sequence.selectTag("SMF1");
            auto tracks = sequence.getTrcks1();
            ASSERT_TRUE(tracks.setSize(2));
            tracks.getEntry(1).activateAndGetTrack(9);
        } else {
            sequence.getTrcks0().activateAndGetTrack(9);
        }

        bw_music::TrackBuilder state;
        state.addEvent(bw_music::PercussionOnEvent(0, "BrTap"));
        state.addEvent(bw_music::PercussionOffEvent(babelwires::Rational(1, 4), "BrTap"));
        sequence.getInstSt().activateAndGetTrack(9).set(state.finishAndGetTrack());

        std::ostringstream output(std::ios_base::out | std::ios_base::binary);
        smf::writeToSmf(testEnvironment.m_projectContext, testEnvironment.m_log, feature, output);
        ASSERT_TRUE(output);
        const std::string bytes = output.str();
        babelwires::BufferDataSource source(std::vector<babelwires::Byte>(bytes.begin(), bytes.end()));
        auto parsed = smf::parseSmfSequence(source, testEnvironment.m_projectContext, testEnvironment.m_log);
        ASSERT_TRUE(parsed) << parsed.error().toString();
        smf::SmfSequence::ConstInstance loaded{(*parsed)->getChild(0)->as<babelwires::ValueTreeNode>()};
        EXPECT_EQ(loaded.getMeta().getSpec().get(), smf::GMSpecType::Value::GM2);

        const bw_music::Track* loadedTrack = nullptr;
        if (format1) {
            ASSERT_EQ(loaded.getTrcks1().getSize(), 2);
            auto track = loaded.getTrcks1().getEntry(1).tryGetTrack(9);
            ASSERT_TRUE(track);
            loadedTrack = &track->get();
        } else {
            auto track = loaded.getTrcks0().tryGetTrack(9);
            ASSERT_TRUE(track);
            loadedTrack = &track->get();
        }
        auto [event, end] = bw_music::iterateOver<bw_music::PercussionOnEvent>(*loadedTrack);
        ASSERT_NE(event, end);
        EXPECT_EQ(event->getInstrument(), "BrTap");
        ++event;
        EXPECT_EQ(event, end);
    }
}

// The set should be automatically selected based on the standard and instruments.
INSTANTIATE_TEST_SUITE_P(
    PercussionTest, SmfStandardPercussionTest,
    testing::Values(PercussionTestData{smf::GMSpecType::Value::GM, "AcBass", "HMTom", "OTrian"}, // GM Percussion
                    PercussionTestData{smf::GMSpecType::Value::GM2, "HighQ", "HMTom", "OSurdo"}, // Standard percussion
                    PercussionTestData{smf::GMSpecType::Value::GM2, "AcBass", "RLwTm2", "RHiTm1"}, // Room set
                    PercussionTestData{smf::GMSpecType::Value::GM2, "PKick", "PLwTm2", "PHiTm1"},  // Power set
                    PercussionTestData{smf::GMSpecType::Value::GM2, "ElBass", "ElSnr2", "RevCym"}, // Electronic set
                    PercussionTestData{smf::GMSpecType::Value::GM2, "ARmSht", "Tamb", "AClavs"},   // Analog set
                    PercussionTestData{smf::GMSpecType::Value::GM2, "JKick2", "HMTom", "OTrian"},  // Jazz set
                    PercussionTestData{smf::GMSpecType::Value::GM2, "BrTap", "BrSlap", "BrSwrL"},  // Brush set
                    PercussionTestData{smf::GMSpecType::Value::GM2, "TimpF", "Timpc", "Aplaus"},   // Orchestra set
                    PercussionTestData{smf::GMSpecType::Value::GM2, "GFret", "Bubble", "Dog"},     // SFX set
                    PercussionTestData{smf::GMSpecType::Value::GS, "SnrRll", "FngSnp", "AcBass"},  // GS Standard 1 set
                    PercussionTestData{smf::GMSpecType::Value::GS, "SnrRll", "RLwTm2", "RHiTm1"},  // GS Room set
                    PercussionTestData{smf::GMSpecType::Value::GS, "SnrRll", "PLwTm2", "PHiTm1"},  // GS Power set
                    PercussionTestData{smf::GMSpecType::Value::GS, "SnrRll", "ELwTm2", "RevCym"},  // GS Electronic set
                    PercussionTestData{smf::GMSpecType::Value::GS, "Bs909", "ELwTm2", "Bs808"},    // GS 808/909 set
                    PercussionTestData{smf::GMSpecType::Value::GS, "SnrRll", "JKick1", "JKick2"},  // GS Jazz set
                    PercussionTestData{smf::GMSpecType::Value::GS, "SnrRll", "JKick2", "BrTap"},   // GS Jazz set
                    PercussionTestData{smf::GMSpecType::Value::GS, "TimpF", "Timpc", "Aplaus"},    // GS Orchestra set
                    PercussionTestData{smf::GMSpecType::Value::GS, "Laugh", "Jetpln", "Aplaus"},   // GS SFX set
                    PercussionTestData{smf::GMSpecType::Value::XG, "SnrRll", "RimSht", "BeepLo"},  // XG Standard 1 set
                    PercussionTestData{smf::GMSpecType::Value::XG, "SnrRll", "RLwTm2", "BeepLo"},  // XG Room set
                    PercussionTestData{smf::GMSpecType::Value::XG, "PKick", "PLwTm1", "BeepLo"},   // XG Rock set
                    PercussionTestData{smf::GMSpecType::Value::XG, "PKick", "ELwTm1", "RevCym"},   // XG Electro set
                    PercussionTestData{smf::GMSpecType::Value::XG, "AnBass", "AMdTm2", "RevCym"},  // XG Analog set
                    PercussionTestData{smf::GMSpecType::Value::XG, "JKick1", "ClHHat", "OpHHat"},  // XG Jazz set
                    PercussionTestData{smf::GMSpecType::Value::XG, "JKick2", "BrTap", "BrSlap"},   // XG Brush set
                    PercussionTestData{smf::GMSpecType::Value::XG, "CnBD1", "CnCym2", "CnBD2"},    // XG Classic set
                    PercussionTestData{smf::GMSpecType::Value::XG, "PckScr", "Thnder", "XgMaou"},  // XG SFX1 set
                    PercussionTestData{smf::GMSpecType::Value::XG, "DoorCr", "Aplaus", "XgCstr"}   // XG SFX2 set
                    ));

namespace {
    struct TrackAllocationTestData {
        smf::GMSpecType::Value m_specificationId;
        std::vector<babelwires::ShortId> m_instrumentsInChannel[3];
        bool m_hasNotes[3];
        // The events expected to appear in channels 8, 9 and 10.
        std::vector<babelwires::ShortId> m_expectedInChannel[3];
    };
} // namespace

class SmfTrackAllocationPercussionTest : public testing::TestWithParam<TrackAllocationTestData> {};

TEST_P(SmfTrackAllocationPercussionTest, trackAllocation) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(testEnvironment.m_projectContext, testEnvironment.m_log));

    const TrackAllocationTestData& testData = GetParam();

    testUtils::TempFilePath tempFile("smfPercussionTrackAllocation.mid",
                                     smf::GMSpecType::getIdentifierFromValue(testData.m_specificationId).toString());

    {
        babelwires::ValueTreeRoot smfFeature(
            testEnvironment.m_projectContext.get<babelwires::TypeSystem>(),
            babelwires::FileTypeT<smf::SmfSequence>::getType(testEnvironment.m_projectContext.get<babelwires::TypeSystem>()));
        smfFeature.setToDefault();

        smf::SmfSequence::Instance smfType{smfFeature.getChild(0)->as<babelwires::ValueTreeNode>()};
        smfType.getMeta().getSpec().set(testData.m_specificationId);
        auto tracks = smfType.getTrcks0();

        for (int i = 0; i < 3; ++i) {
            auto trackI = tracks.activateAndGetTrack(8 + i);

            bw_music::TrackBuilder track;

            track.addEvent(bw_music::NoteOnEvent{0, 65});
            track.addEvent(bw_music::NoteOffEvent{babelwires::Rational(1, 4), 65});

            for (auto instrument : testData.m_instrumentsInChannel[i]) {
                track.addEvent(bw_music::PercussionOnEvent{0, instrument});
                track.addEvent(bw_music::PercussionOffEvent{babelwires::Rational(1, 4), instrument});
            }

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

        const auto& metadata = smfSequence.getMeta();
        EXPECT_EQ(metadata.getSpec().get(), testData.m_specificationId);

        for (int i = 0; i < 3; ++i) {
            auto trackI = tracks.tryGetTrack(8 + i);
            ASSERT_TRUE(trackI);

            const auto& track = trackI->get();
            auto categoryMap = track.getNumEventGroupsByCategory();

            if (testData.m_hasNotes[i]) {
                ASSERT_NE(categoryMap.find(bw_music::NoteEvent::getNoteEventCategory()), categoryMap.end());
                EXPECT_EQ(categoryMap.find(bw_music::NoteEvent::getNoteEventCategory())->second, 1);
                EXPECT_EQ(categoryMap.find(bw_music::PercussionEvent::getPercussionEventCategory()), categoryMap.end());
            } else {
                EXPECT_EQ(categoryMap.find(bw_music::NoteEvent::getNoteEventCategory()), categoryMap.end());
                ASSERT_NE(categoryMap.find(bw_music::PercussionEvent::getPercussionEventCategory()), categoryMap.end());

                std::vector<babelwires::ShortId> instrumentsInTrack;
                for (auto event : bw_music::iterateOver<bw_music::PercussionOnEvent>(track)) {
                    instrumentsInTrack.emplace_back(event.getInstrument());
                }

                EXPECT_TRUE(testUtils::areEqualSets(instrumentsInTrack, testData.m_expectedInChannel[i]));
            }
        }
    }
}

// Test how tracks get assigned in the various standards (the GS implementation in BabelWires-Music is not as flexible
// as the full standard)
INSTANTIATE_TEST_SUITE_P(
    PercussionTest, SmfTrackAllocationPercussionTest,
    testing::Values(TrackAllocationTestData{smf::GMSpecType::Value::GM,
                                            {{"AcBass", "HMTom", "OTrian"},
                                             {"AcBass", "HMTom", "OTrian"},
                                             {"AcBass", "HMTom", "OTrian"}},
                                            {true, false, true},
                                            {{}, {"AcBass", "HMTom", "OTrian"}, {}}},
                    TrackAllocationTestData{
                        smf::GMSpecType::Value::GM2,
                        {{"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}},
                        {true, false, false},
                        {{}, {"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}}},
                    TrackAllocationTestData{smf::GMSpecType::Value::GM2,
                                            {{"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}, {}},
                                            {true, false, true},
                                            {{}, {"AcBass", "HMTom", "OTrian"}, {}}},
                    TrackAllocationTestData{
                        smf::GMSpecType::Value::GS,
                        {{"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}},
                        {true, false, false},
                        {{}, {"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}}},
                    TrackAllocationTestData{smf::GMSpecType::Value::GS,
                                            {{"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}, {}},
                                            {true, false, true},
                                            {{}, {"AcBass", "HMTom", "OTrian"}, {}}},
                    TrackAllocationTestData{
                        smf::GMSpecType::Value::XG,
                        {{"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}},
                        {false, false, false},
                        {{"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}}},
                    TrackAllocationTestData{smf::GMSpecType::Value::XG,
                                            {{"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}, {}},
                                            {false, false, true},
                                            {{"AcBass", "HMTom", "OTrian"}, {"AcBass", "HMTom", "OTrian"}, {}}}));
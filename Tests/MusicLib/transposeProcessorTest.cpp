#include <gtest/gtest.h>

#include <BabelWiresLib/ValueTree/valueTreeRoot.hpp>

#include <MusicLib/Functions/transposeFunction.hpp>
#include <MusicLib/Processors/transposeProcessor.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/Types/Track/trackInstance.hpp>
#include <MusicLib/Utilities/trackValidator.hpp>
#include <MusicLib/libRegistration.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <Tests/TestUtils/seqTestUtils.hpp>
#include <Tests/TestUtils/resultTestUtils.hpp>

TEST(TransposeProcessorTest, funcSimpleZero) {
    testUtils::TestLog log;

    bw_music::TrackBuilder trackIn;

    testUtils::addSimpleNotes(std::vector<bw_music::Pitch>{60, 62, 64, 65}, trackIn);

    BW_ASSERT_RESULT_ASSIGN(auto trackOut, bw_music::transposeTrack(trackIn.finishAndGetTrack(), 0));

    testUtils::testSimpleNotes(std::vector<bw_music::Pitch>{60, 62, 64, 65}, trackOut);
}

TEST(TransposeProcessorTest, funcSimplePositive) {
    testUtils::TestLog log;

    bw_music::TrackBuilder trackIn;

    testUtils::addSimpleNotes(std::vector<bw_music::Pitch>{60, 62, 64, 65}, trackIn);

    BW_ASSERT_RESULT_ASSIGN(auto trackOut, bw_music::transposeTrack(trackIn.finishAndGetTrack(), 1));

    testUtils::testSimpleNotes(std::vector<bw_music::Pitch>{61, 63, 65, 66}, trackOut);
}

TEST(TransposeProcessorTest, funcSimpleNegative) {
    testUtils::TestLog log;

    bw_music::TrackBuilder trackIn;

    testUtils::addSimpleNotes(std::vector<bw_music::Pitch>{60, 62, 64, 65}, trackIn);

    BW_ASSERT_RESULT_ASSIGN(auto trackOut, bw_music::transposeTrack(trackIn.finishAndGetTrack(), -1));

    testUtils::testSimpleNotes(std::vector<bw_music::Pitch>{59, 61, 63, 64}, trackOut);
}

TEST(TransposeProcessorTest, funcSimplePositiveLimitDiscard) {
    testUtils::TestLog log;

    bw_music::TrackBuilder trackIn;

    testUtils::addSimpleNotes(std::vector<bw_music::Pitch>{120, 122, 124, 125, 124, 122, 120}, trackIn);

    BW_ASSERT_RESULT_ASSIGN(auto trackOut, bw_music::transposeTrack(trackIn.finishAndGetTrack(), 5));

    testUtils::testNotes({{125}, {127}, {127, babelwires::Rational(1, 4), babelwires::Rational(3, 4)}, {125}}, trackOut);
}

TEST(TransposeProcessorTest, funcSimplePositiveLimitMap) {
    testUtils::TestLog log;

    bw_music::TrackBuilder trackIn;

    testUtils::addSimpleNotes(std::vector<bw_music::Pitch>{120, 122, 124, 125, 124, 122, 120}, trackIn);

    BW_ASSERT_RESULT_ASSIGN(auto trackOut, bw_music::transposeTrack(trackIn.finishAndGetTrack(), 5,
                                             bw_music::TransposeOutOfRangePolicy::MapToNearestOctave));

    testUtils::testSimpleNotes(std::vector<bw_music::Pitch>{125, 127, 117, 118, 117, 127, 125}, trackOut);
}

TEST(TransposeProcessorTest, funcSimpleNegativeLimitDiscard) {
    testUtils::TestLog log;

    bw_music::TrackBuilder trackIn;

    testUtils::addSimpleNotes(std::vector<bw_music::Pitch>{17, 16, 14, 12, 14, 16, 17}, trackIn);

    BW_ASSERT_RESULT_ASSIGN(auto trackOut, bw_music::transposeTrack(trackIn.finishAndGetTrack(), -15));

    testUtils::testNotes({{2}, {1}, {1, babelwires::Rational(1, 4), babelwires::Rational(3, 4)}, {2}}, trackOut);
}

TEST(TransposeProcessorTest, funcSimpleNegativeLimitMap) {
    testUtils::TestLog log;

    bw_music::TrackBuilder trackIn;

    testUtils::addSimpleNotes(std::vector<bw_music::Pitch>{17, 16, 14, 12, 14, 16, 17}, trackIn);

    BW_ASSERT_RESULT_ASSIGN(auto trackOut, bw_music::transposeTrack(trackIn.finishAndGetTrack(), -15,
                                             bw_music::TransposeOutOfRangePolicy::MapToNearestOctave));

    testUtils::testSimpleNotes(std::vector<bw_music::Pitch>{2, 1, 11, 9, 11, 1, 2}, trackOut);
}

TEST(TransposeProcessorTest, funcSimpleChordsZero) {
    testUtils::TestLog log;

    // Some random chords.
    auto trackIn = testUtils::getTrackOfChords({
        {bw_music::PitchClass::PitchClass::Value::C, bw_music::ChordTypeEnum::ChordTypeEnum::Value::M},
        {bw_music::PitchClass::PitchClass::Value::E, bw_music::ChordTypeEnum::ChordTypeEnum::Value::m},
        {bw_music::PitchClass::PitchClass::Value::Gsh, bw_music::ChordTypeEnum::ChordTypeEnum::Value::dim},
        {bw_music::PitchClass::PitchClass::Value::A, bw_music::ChordTypeEnum::ChordTypeEnum::Value::aug},
    });

    BW_ASSERT_RESULT_ASSIGN(auto trackOut, bw_music::transposeTrack(trackIn, 0));

    testUtils::testChords(
        {
            {bw_music::PitchClass::PitchClass::Value::C, bw_music::ChordTypeEnum::ChordTypeEnum::Value::M},
            {bw_music::PitchClass::PitchClass::Value::E, bw_music::ChordTypeEnum::ChordTypeEnum::Value::m},
            {bw_music::PitchClass::PitchClass::Value::Gsh, bw_music::ChordTypeEnum::ChordTypeEnum::Value::dim},
            {bw_music::PitchClass::PitchClass::Value::A, bw_music::ChordTypeEnum::ChordTypeEnum::Value::aug},
        },
        trackOut);
}

TEST(TransposeProcessorTest, funcSimpleChordsPositive) {
    testUtils::TestLog log;

    // Some random chords.
    auto trackIn = testUtils::getTrackOfChords({
        {bw_music::PitchClass::PitchClass::Value::C, bw_music::ChordTypeEnum::ChordTypeEnum::Value::M},
        {bw_music::PitchClass::PitchClass::Value::E, bw_music::ChordTypeEnum::ChordTypeEnum::Value::m},
        {bw_music::PitchClass::PitchClass::Value::Gsh, bw_music::ChordTypeEnum::ChordTypeEnum::Value::dim},
        {bw_music::PitchClass::PitchClass::Value::B, bw_music::ChordTypeEnum::ChordTypeEnum::Value::aug},
    });

    BW_ASSERT_RESULT_ASSIGN(auto trackOut, bw_music::transposeTrack(trackIn, 1));

    testUtils::testChords(
        {
            {bw_music::PitchClass::PitchClass::Value::Csh, bw_music::ChordTypeEnum::ChordTypeEnum::Value::M},
            {bw_music::PitchClass::PitchClass::Value::F, bw_music::ChordTypeEnum::ChordTypeEnum::Value::m},
            {bw_music::PitchClass::PitchClass::Value::A, bw_music::ChordTypeEnum::ChordTypeEnum::Value::dim},
            {bw_music::PitchClass::PitchClass::Value::C, bw_music::ChordTypeEnum::ChordTypeEnum::Value::aug},
        },
        trackOut);
}

TEST(TransposeProcessorTest, funcSimpleChordsNegative) {
    testUtils::TestLog log;

    // Some random chords.
    auto trackIn = testUtils::getTrackOfChords({
        {bw_music::PitchClass::PitchClass::Value::C, bw_music::ChordTypeEnum::ChordTypeEnum::Value::M},
        {bw_music::PitchClass::PitchClass::Value::E, bw_music::ChordTypeEnum::ChordTypeEnum::Value::m},
        {bw_music::PitchClass::PitchClass::Value::Gsh, bw_music::ChordTypeEnum::ChordTypeEnum::Value::dim},
        {bw_music::PitchClass::PitchClass::Value::B, bw_music::ChordTypeEnum::ChordTypeEnum::Value::aug},
    });

    BW_ASSERT_RESULT_ASSIGN(auto trackOut, bw_music::transposeTrack(trackIn, -1));

    testUtils::testChords(
        {
            {bw_music::PitchClass::PitchClass::Value::B, bw_music::ChordTypeEnum::ChordTypeEnum::Value::M},
            {bw_music::PitchClass::PitchClass::Value::Dsh, bw_music::ChordTypeEnum::ChordTypeEnum::Value::m},
            {bw_music::PitchClass::PitchClass::Value::G, bw_music::ChordTypeEnum::ChordTypeEnum::Value::dim},
            {bw_music::PitchClass::PitchClass::Value::Ash, bw_music::ChordTypeEnum::ChordTypeEnum::Value::aug},
        },
        trackOut);
}

TEST(TransposeProcessorTest, processor) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);

    bw_music::TransposeProcessor processor(testEnvironment.m_projectContext);

    processor.getInput().setToDefault();
    processor.getOutput().setToDefault();

    babelwires::ValueTreeNode& input = processor.getInput();
    const babelwires::ValueTreeNode& output = processor.getOutput();

    babelwires::ValueTreeNode& inputArray =
        input.assertGetChildFromStep(bw_music::TransposeProcessor::getCommonArrayId());
    const babelwires::ValueTreeNode& outputArray =
        output.assertGetChildFromStep(bw_music::TransposeProcessor::getCommonArrayId());

    babelwires::ArrayInstanceImpl<babelwires::ValueTreeNode, bw_music::TrackType> inArray(inputArray);
    const babelwires::ArrayInstanceImpl<const babelwires::ValueTreeNode, bw_music::TrackType> outArray(outputArray);

    bw_music::TransposeProcessorInput::Instance in(input);

    EXPECT_EQ(in.getOffset().get(), 0);

    EXPECT_EQ(inArray.getSize(), 1);
    EXPECT_EQ(outArray.getSize(), 1);

    EXPECT_EQ(inArray.getEntry(0).get().getDuration(), 0);
    EXPECT_EQ(outArray.getEntry(0).get().getDuration(), 0);

    {
        bw_music::TrackBuilder track;
        testUtils::addSimpleNotes({60, 62, 64, 65}, track);
        inArray.getEntry(0).set(track.finishAndGetTrack());
    }
    processor.process(testEnvironment.m_log);
    testUtils::testSimpleNotes({60, 62, 64, 65}, outArray.getEntry(0).get());

    processor.getInput().clearChanges();
    in.getOffset().set(1);
    processor.process(testEnvironment.m_log);
    testUtils::testSimpleNotes({61, 63, 65, 66}, outArray.getEntry(0).get());

    processor.getInput().clearChanges();
    {
        inArray.setSize(2);
        {
            bw_music::TrackBuilder track;
            testUtils::addSimpleNotes(std::vector<bw_music::Pitch>{48, 50, 52, 53}, track);
            inArray.getEntry(1).set(track.finishAndGetTrack());
        }
    }
    processor.process(testEnvironment.m_log);

    ASSERT_EQ(outArray.getSize(), 2);
    EXPECT_EQ(outArray.getEntry(0).get().getDuration(), 1);
    EXPECT_EQ(outArray.getEntry(1).get().getDuration(), 1);
    testUtils::testSimpleNotes(std::vector<bw_music::Pitch>{61, 63, 65, 66}, outArray.getEntry(0).get());
    testUtils::testSimpleNotes(std::vector<bw_music::Pitch>{49, 51, 53, 54}, outArray.getEntry(1).get());
}

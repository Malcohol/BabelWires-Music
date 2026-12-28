#include <gtest/gtest.h>

#include <BabelWiresLib/ValueTree/valueTreeRoot.hpp>

#include <MusicLib/Functions/fingeredChordsFunction.hpp>
#include <MusicLib/Processors/fingeredChordsProcessor.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/libRegistration.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <Tests/TestUtils/seqTestUtils.hpp>
#include <Tests/TestUtils/resultTestUtils.hpp>

TEST(FingeredChordsTest, functionBasicNotesPolicy) {
    testUtils::TestLog log;

    bw_music::TrackBuilder track;
    track.addEvent(bw_music::NoteOnEvent(0, 60));
    track.addEvent(bw_music::NoteOnEvent(0, 64));
    track.addEvent(bw_music::NoteOnEvent(0, 67));

    track.addEvent(bw_music::NoteOffEvent(1, 60));
    track.addEvent(bw_music::NoteOffEvent(0, 64));
    track.addEvent(bw_music::NoteOffEvent(0, 67));

    track.addEvent(bw_music::NoteOnEvent(1, 62));
    track.addEvent(bw_music::NoteOnEvent(0, 65));
    track.addEvent(bw_music::NoteOnEvent(0, 69));

    track.addEvent(bw_music::NoteOffEvent(1, 62));
    track.addEvent(bw_music::NoteOffEvent(0, 65));
    track.addEvent(bw_music::NoteOffEvent(0, 69));

    // Cancel chord - which is ignored in the "Notes" policy
    track.addEvent(bw_music::NoteOnEvent(1, 61));
    track.addEvent(bw_music::NoteOnEvent(0, 62));
    track.addEvent(bw_music::NoteOnEvent(0, 63));

    track.addEvent(bw_music::NoteOffEvent(1, 61));
    track.addEvent(bw_music::NoteOffEvent(0, 62));
    track.addEvent(bw_music::NoteOffEvent(0, 63));

    BW_ASSERT_RESULT_ASSIGN(bw_music::Track chordTrack, bw_music::fingeredChordsFunction(
        track.finishAndGetTrack(), bw_music::FingeredChordsSustainPolicyEnum::Value::Notes));
    EXPECT_EQ(chordTrack.getDuration(), 5);

    std::vector<testUtils::ChordInfo> expectedChords = {
        {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::M, 1},
        {bw_music::PitchClass::Value::D, bw_music::ChordTypeEnum::Value::m, 1, 1}};

    testUtils::testChords(expectedChords, chordTrack);
}

TEST(FingeredChordsTest, functionBasicHoldPolicy) {
    testUtils::TestLog log;

    bw_music::TrackBuilder track;
    track.addEvent(bw_music::NoteOnEvent(0, 60));
    track.addEvent(bw_music::NoteOnEvent(0, 64));
    track.addEvent(bw_music::NoteOnEvent(0, 67));

    track.addEvent(bw_music::NoteOffEvent(1, 60));
    track.addEvent(bw_music::NoteOffEvent(0, 64));
    track.addEvent(bw_music::NoteOffEvent(0, 67));

    track.addEvent(bw_music::NoteOnEvent(1, 62));
    track.addEvent(bw_music::NoteOnEvent(0, 65));
    track.addEvent(bw_music::NoteOnEvent(0, 69));

    track.addEvent(bw_music::NoteOffEvent(1, 62));
    track.addEvent(bw_music::NoteOffEvent(0, 65));
    track.addEvent(bw_music::NoteOffEvent(0, 69));

    // Cancel chord - which is used in the "Hold" policy
    track.addEvent(bw_music::NoteOnEvent(1, 61));
    track.addEvent(bw_music::NoteOnEvent(0, 62));
    track.addEvent(bw_music::NoteOnEvent(0, 63));

    track.addEvent(bw_music::NoteOffEvent(1, 61));
    track.addEvent(bw_music::NoteOffEvent(0, 62));
    track.addEvent(bw_music::NoteOffEvent(0, 63));

    BW_ASSERT_RESULT_ASSIGN(bw_music::Track chordTrack, bw_music::fingeredChordsFunction(
        track.finishAndGetTrack(), bw_music::FingeredChordsSustainPolicyEnum::Value::Hold));
    EXPECT_EQ(chordTrack.getDuration(), 5);

    std::vector<testUtils::ChordInfo> expectedChords = {
        {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::M, 2},
        {bw_music::PitchClass::Value::D, bw_music::ChordTypeEnum::Value::m, 2}};

    testUtils::testChords(expectedChords, chordTrack);
}

TEST(FingeredChordsTest, rootPitchClass) {
    testUtils::TestLog log;

    bw_music::TrackBuilder track;

    for (int i = 0; i < 12 * 10; ++i) {
        track.addEvent(bw_music::NoteOnEvent(1, i));
        track.addEvent(bw_music::NoteOnEvent(0, i + 4));
        track.addEvent(bw_music::NoteOnEvent(0, i + 7));
        track.addEvent(bw_music::NoteOffEvent(1, i));
        track.addEvent(bw_music::NoteOffEvent(0, i + 4));
        track.addEvent(bw_music::NoteOffEvent(0, i + 7));
    }

    BW_ASSERT_RESULT_ASSIGN(bw_music::Track chordTrack, bw_music::fingeredChordsFunction(
        track.finishAndGetTrack(), bw_music::FingeredChordsSustainPolicyEnum::Value::Notes));

    std::vector<testUtils::ChordInfo> expectedChords;
    for (int o = 0; o < 10; ++o) {
        for (int pc = 0; pc < 12; ++pc) {
            expectedChords.emplace_back(testUtils::ChordInfo{static_cast<bw_music::PitchClass::Value>(pc),
                                                             bw_music::ChordTypeEnum::Value::M, 1, 1});
        }
    }

    testUtils::testChords(expectedChords, chordTrack);
}

TEST(FingeredChordsTest, functionChordToChord) {
    testUtils::TestLog log;

    bw_music::TrackBuilder track;
    track.addEvent(bw_music::NoteOnEvent(0, 60));
    track.addEvent(bw_music::NoteOnEvent(0, 64));
    track.addEvent(bw_music::NoteOnEvent(0, 67));

    track.addEvent(bw_music::NoteOffEvent(1, 64));

    track.addEvent(bw_music::NoteOnEvent(0, 63));

    track.addEvent(bw_music::NoteOffEvent(1, 60));
    track.addEvent(bw_music::NoteOffEvent(0, 63));
    track.addEvent(bw_music::NoteOffEvent(0, 67));

    BW_ASSERT_RESULT_ASSIGN(bw_music::Track chordTrack, bw_music::fingeredChordsFunction(
        track.finishAndGetTrack(), bw_music::FingeredChordsSustainPolicyEnum::Value::Notes));
    EXPECT_EQ(chordTrack.getDuration(), 2);

    std::vector<testUtils::ChordInfo> expectedChords = {
        {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::M, 1},
        {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::m, 1}};

    testUtils::testChords(expectedChords, chordTrack);
}

// Only major and minor inversions are guaranteed to be recognized.
TEST(FingeredChordsTest, majorInversions) {
    testUtils::TestLog log;

    bw_music::TrackBuilder track;
    track.addEvent(bw_music::NoteOnEvent(0, 60));
    track.addEvent(bw_music::NoteOnEvent(0, 64));
    track.addEvent(bw_music::NoteOnEvent(0, 67));

    track.addEvent(bw_music::NoteOffEvent(1, 60));
    track.addEvent(bw_music::NoteOffEvent(0, 64));
    track.addEvent(bw_music::NoteOffEvent(0, 67));

    track.addEvent(bw_music::NoteOnEvent(1, 64));
    track.addEvent(bw_music::NoteOnEvent(0, 67));
    track.addEvent(bw_music::NoteOnEvent(0, 72));

    track.addEvent(bw_music::NoteOffEvent(1, 64));
    track.addEvent(bw_music::NoteOffEvent(0, 67));
    track.addEvent(bw_music::NoteOffEvent(0, 72));

    track.addEvent(bw_music::NoteOnEvent(1, 67));
    track.addEvent(bw_music::NoteOnEvent(0, 72));
    track.addEvent(bw_music::NoteOnEvent(0, 76));

    track.addEvent(bw_music::NoteOffEvent(1, 67));
    track.addEvent(bw_music::NoteOffEvent(0, 72));
    track.addEvent(bw_music::NoteOffEvent(0, 76));

    BW_ASSERT_RESULT_ASSIGN(bw_music::Track chordTrack, bw_music::fingeredChordsFunction(
        track.finishAndGetTrack(), bw_music::FingeredChordsSustainPolicyEnum::Value::Notes));
    EXPECT_EQ(chordTrack.getDuration(), 5);

    std::vector<testUtils::ChordInfo> expectedChords = {
        {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::M, 1, 0},
        {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::M, 1, 1},
        {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::M, 1, 1}};

    testUtils::testChords(expectedChords, chordTrack);
}

// Only major and minor inversions are guaranteed to be recognized.
TEST(FingeredChordsTest, minorInversions) {
    testUtils::TestLog log;

    bw_music::TrackBuilder track;
    track.addEvent(bw_music::NoteOnEvent(0, 60));
    track.addEvent(bw_music::NoteOnEvent(0, 63));
    track.addEvent(bw_music::NoteOnEvent(0, 67));

    track.addEvent(bw_music::NoteOffEvent(1, 60));
    track.addEvent(bw_music::NoteOffEvent(0, 63));
    track.addEvent(bw_music::NoteOffEvent(0, 67));

    track.addEvent(bw_music::NoteOnEvent(1, 63));
    track.addEvent(bw_music::NoteOnEvent(0, 67));
    track.addEvent(bw_music::NoteOnEvent(0, 72));

    track.addEvent(bw_music::NoteOffEvent(1, 63));
    track.addEvent(bw_music::NoteOffEvent(0, 67));
    track.addEvent(bw_music::NoteOffEvent(0, 72));

    track.addEvent(bw_music::NoteOnEvent(1, 67));
    track.addEvent(bw_music::NoteOnEvent(0, 72));
    track.addEvent(bw_music::NoteOnEvent(0, 75));

    track.addEvent(bw_music::NoteOffEvent(1, 67));
    track.addEvent(bw_music::NoteOffEvent(0, 72));
    track.addEvent(bw_music::NoteOffEvent(0, 75));

    BW_ASSERT_RESULT_ASSIGN(bw_music::Track chordTrack, bw_music::fingeredChordsFunction(
        track.finishAndGetTrack(), bw_music::FingeredChordsSustainPolicyEnum::Value::Notes));
    EXPECT_EQ(chordTrack.getDuration(), 5);

    std::vector<testUtils::ChordInfo> expectedChords = {
        {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::m, 1, 0},
        {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::m, 1, 1},
        {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::m, 1, 1}};

    testUtils::testChords(expectedChords, chordTrack);
}

// Yamaha-style fingered chords.
TEST(FingeredChordsTest, schemeY) {
    testUtils::TestLog log;
    using namespace bw_music;

    std::vector<std::vector<bw_music::Pitch>> pitches = {// C1+8
                                                         {60, 72},
                                                         // C1+5
                                                         {60, 67},
                                                         // C
                                                         {60, 64, 67},
                                                         // C9
                                                         {60, 62, 64, 67},
                                                         // C6
                                                         {60, 67, 69},
                                                         // C6
                                                         {60, 64, 67, 69},
                                                         // C69
                                                         {60, 62, 64, 69},
                                                         // C69
                                                         {60, 62, 64, 67, 69},
                                                         // CM7
                                                         {60, 64, 71},
                                                         // CM7
                                                         {60, 64, 67, 71},
                                                         // CM7(9)
                                                         {60, 62, 64, 71},
                                                         // CM7(9)
                                                         {60, 62, 64, 67, 71},
                                                         // CM7(#11)
                                                         {60, 64, 66, 67, 71},
                                                         // CM7(#11)
                                                         {60, 62, 64, 66, 67, 71},
                                                         // C(b5)
                                                         {60, 64, 66},
                                                         // CM7(b5)
                                                         {60, 64, 66, 71},
                                                         // Csus4
                                                         {60, 65, 67},
                                                         // Caug
                                                         {60, 64, 68},
                                                         // CM7aug
                                                         {60, 68, 71},
                                                         // CM7aug
                                                         {60, 64, 68, 71},
                                                         // Cm
                                                         {60, 63, 67},
                                                         // Cm(9)
                                                         {60, 62, 63, 67},
                                                         // Cm6
                                                         {60, 63, 67, 69},
                                                         // Cm7
                                                         {60, 63, 70},
                                                         // Cm7
                                                         {60, 63, 67, 70},
                                                         // Cm7(9)
                                                         {60, 62, 63, 70},
                                                         // Cm7(9)
                                                         {60, 62, 63, 67, 70},
                                                         // Cm7(11)
                                                         {60, 63, 65, 67},
                                                         // Cm7(11)
                                                         {60, 62, 63, 65, 67},
                                                         // Cm7(11)
                                                         {60, 63, 65, 67, 70},
                                                         // Cm7(11)
                                                         {60, 62, 63, 65, 67, 70},
                                                         // CmM7
                                                         {60, 63, 71},
                                                         // CmM7
                                                         {60, 63, 67, 71},
                                                         // CmM7(9)
                                                         {60, 62, 63, 71},
                                                         // CmM7(9)
                                                         {60, 62, 63, 67, 71},
                                                         // Cm7b5
                                                         {60, 63, 66, 70},
                                                         // CmM7b5
                                                         {60, 63, 66, 71},
                                                         // Cdim
                                                         {60, 63, 66},
                                                         // Cdim7
                                                         {60, 63, 66, 69},
                                                         // C7
                                                         {60, 64, 70},
                                                         // C7
                                                         {60, 64, 67, 70},
                                                         // C7(b9)
                                                         {60, 61, 64, 70},
                                                         // C7(b9)
                                                         {60, 61, 64, 67, 70},
                                                         // C7(b13)
                                                         {60, 64, 67, 68, 70},
                                                         // C7(9)
                                                         {60, 62, 64, 70},
                                                         // C7(9)
                                                         {60, 62, 64, 67, 70},
                                                         // C7(#11)
                                                         {60, 64, 66, 67, 70},
                                                         // C7(#11)
                                                         {60, 62, 64, 66, 67, 70},
                                                         // C7(13)
                                                         {60, 64, 69, 70},
                                                         // C7(13)
                                                         {60, 64, 67, 69, 70},
                                                         // C7(#9)
                                                         {60, 63, 64, 70},
                                                         // C7(#9)
                                                         {60, 63, 64, 67, 70},
                                                         // C7b5
                                                         {60, 64, 66, 70},
                                                         // C7aug
                                                         {60, 64, 68, 70},
                                                         // C7sus4
                                                         {60, 65, 70},
                                                         // C7sus4
                                                         {60, 65, 67, 70},
                                                         // C1+2+5
                                                         {60, 62, 67}};

    bw_music::TrackBuilder track;
    for (const auto& v : pitches) {
        babelwires::Rational time = 1;
        for (auto p : v) {
            track.addEvent(NoteOnEvent{time, p});
            time = 0;
        }
        time = 1;
        for (auto p : v) {
            track.addEvent(NoteOffEvent{time, p});
            time = 0;
        }
    }

    BW_ASSERT_RESULT_ASSIGN(bw_music::Track chordTrack,
        bw_music::fingeredChordsFunction(track.finishAndGetTrack(), bw_music::FingeredChordsSustainPolicyEnum::Value::Notes));

    std::vector<ChordTypeEnum::Value> expectedChordType = {
        ChordTypeEnum::Value::_1p8,  ChordTypeEnum::Value::_1p5,  ChordTypeEnum::Value::M,      ChordTypeEnum::Value::M9,
        ChordTypeEnum::Value::M6,    ChordTypeEnum::Value::M6,    ChordTypeEnum::Value::M6_9,   ChordTypeEnum::Value::M6_9,
        ChordTypeEnum::Value::M7,    ChordTypeEnum::Value::M7,    ChordTypeEnum::Value::M7_9,   ChordTypeEnum::Value::M7_9,
        ChordTypeEnum::Value::M7s11, ChordTypeEnum::Value::M7s11, ChordTypeEnum::Value::b5,     ChordTypeEnum::Value::M7b5,
        ChordTypeEnum::Value::sus4,  ChordTypeEnum::Value::aug,   ChordTypeEnum::Value::Mj7aug, ChordTypeEnum::Value::Mj7aug,
        ChordTypeEnum::Value::m,     ChordTypeEnum::Value::m9,    ChordTypeEnum::Value::m6,     ChordTypeEnum::Value::m7,
        ChordTypeEnum::Value::m7,    ChordTypeEnum::Value::m7_9,  ChordTypeEnum::Value::m7_9,   ChordTypeEnum::Value::m7_11,
        ChordTypeEnum::Value::m7_11, ChordTypeEnum::Value::m7_11, ChordTypeEnum::Value::m7_11,  ChordTypeEnum::Value::mM7,
        ChordTypeEnum::Value::mM7,   ChordTypeEnum::Value::mM7_9, ChordTypeEnum::Value::mM7_9,  ChordTypeEnum::Value::m7b5,
        ChordTypeEnum::Value::mM7b5, ChordTypeEnum::Value::dim,   ChordTypeEnum::Value::dim7,   ChordTypeEnum::Value::_7,
        ChordTypeEnum::Value::_7,    ChordTypeEnum::Value::_7b9,  ChordTypeEnum::Value::_7b9,   ChordTypeEnum::Value::_7b13,
        ChordTypeEnum::Value::_79,   ChordTypeEnum::Value::_79,   ChordTypeEnum::Value::_7s11,  ChordTypeEnum::Value::_7s11,
        ChordTypeEnum::Value::_7_13, ChordTypeEnum::Value::_7_13, ChordTypeEnum::Value::_7s9,   ChordTypeEnum::Value::_7s9,
        ChordTypeEnum::Value::_7b5,  ChordTypeEnum::Value::_7aug, ChordTypeEnum::Value::_7sus4, ChordTypeEnum::Value::_7sus4,
        ChordTypeEnum::Value::_1p2p5};

    EXPECT_EQ(pitches.size(), expectedChordType.size());

    std::vector<testUtils::ChordInfo> expectedChords;
    for (auto c : expectedChordType) {
        expectedChords.emplace_back(testUtils::ChordInfo{PitchClass::Value::C, c, 1, 1});
    }

    testUtils::testChords(expectedChords, chordTrack);
}

// Roland-style fingered chords.
TEST(FingeredChordsTest, schemeR) {
    testUtils::TestLog log;
    using namespace bw_music;

    std::vector<std::vector<bw_music::Pitch>> pitches = {// C
                                                         {60, 64, 67},
                                                         // C6
                                                         {60, 67, 69},
                                                         // C6
                                                         {60, 64, 67, 69},
                                                         // CM7
                                                         {60, 64, 71},
                                                         // CM7
                                                         {60, 64, 67, 71},
                                                         // CM7(#11)
                                                         // Ambiguous and has alternatives.
                                                         // { 60, 64, 66, 71 },
                                                         // CM7(#11)
                                                         {60, 62, 64, 66, 71},
                                                         // CM7(#11)
                                                         {60, 64, 66, 67, 71},
                                                         // CM7(#11)
                                                         {60, 62, 64, 66, 67, 71},
                                                         // CM(9)
                                                         {60, 62, 64, 67},
                                                         // CM7(9)
                                                         {60, 62, 64, 71},
                                                         // CM7(9)
                                                         {60, 62, 64, 67, 71},
                                                         // C6(9)
                                                         {60, 62, 64, 69},
                                                         // C6(9)
                                                         {60, 62, 64, 67, 69},
                                                         // Caug
                                                         {60, 64, 68},
                                                         // Cm
                                                         {60, 63, 67},
                                                         // Cm6
                                                         {60, 63, 67, 69},
                                                         // Cm7
                                                         {60, 63, 70},
                                                         // Cm7
                                                         {60, 63, 67, 70},
                                                         // Cm7(b5)
                                                         {60, 63, 66, 70},
                                                         // Cm(9)
                                                         {60, 62, 63, 67},
                                                         // Cm7(9)
                                                         {60, 62, 63, 70},
                                                         // Cm7(9)
                                                         {60, 62, 63, 67, 70},
                                                         // Cm7(11)
                                                         {60, 63, 65, 67},
                                                         // Cm7(11)
                                                         {60, 62, 63, 65, 67},
                                                         // Cm7(11)
                                                         {60, 63, 65, 67, 70},
                                                         // Cm7(11)
                                                         {60, 62, 63, 65, 67, 70},
                                                         // CmM7
                                                         {60, 63, 71},
                                                         // CmM7
                                                         {60, 63, 67, 71},
                                                         // CmM7(9)
                                                         {60, 62, 63, 71},
                                                         // CmM7(9)
                                                         {60, 62, 63, 67, 71},
                                                         // Cdim
                                                         {60, 63, 66},
                                                         // Cdim7
                                                         {60, 63, 66, 69},
                                                         // C7
                                                         {60, 64, 70},
                                                         // C7
                                                         {60, 64, 67, 70},
                                                         // C7sus4
                                                         {60, 65, 67, 70},
                                                         // C7(b5)
                                                         {60, 64, 66, 70},
                                                         // C7(9)
                                                         {60, 62, 64, 70},
                                                         // C7(9)
                                                         {60, 62, 64, 67, 70},
                                                         // C7(#11)
                                                         {60, 62, 64, 66, 70},
                                                         // C7(#11)
                                                         {60, 62, 64, 66, 67, 70},
                                                         // C7(13)
                                                         {60, 64, 69, 70},
                                                         // C7(13)
                                                         {60, 64, 67, 69, 70},
                                                         // C7(b9)
                                                         {60, 61, 64, 70},
                                                         // C7(b9)
                                                         {60, 61, 64, 67, 70},
                                                         // C7(b13)
                                                         {60, 64, 67, 68, 70},
                                                         // C7(#9)
                                                         // No root note
                                                         // { 63, 64, 70 },
                                                         // C7(#9)
                                                         {60, 63, 64, 70},
                                                         // C7(#9)
                                                         // No root note
                                                         //{ 63, 64, 67, 70 },
                                                         // C7(#9)
                                                         {60, 63, 64, 67, 70},
                                                         // CM7aug
                                                         {60, 64, 68, 71},
                                                         // C7aug
                                                         // No root note
                                                         //{ 64, 68, 70 },
                                                         // C7aug
                                                         {60, 64, 68, 70},
                                                         // Csus4
                                                         {60, 65, 67},
                                                         // C1+2+5
                                                         {60, 62, 67}};

    bw_music::TrackBuilder track;
    for (const auto& v : pitches) {
        babelwires::Rational time = 1;
        for (auto p : v) {
            track.addEvent(NoteOnEvent{time, p});
            time = 0;
        }
        time = 1;
        for (auto p : v) {
            track.addEvent(NoteOffEvent{time, p});
            time = 0;
        }
    }

    BW_ASSERT_RESULT_ASSIGN(bw_music::Track chordTrack,
        bw_music::fingeredChordsFunction(track.finishAndGetTrack(), bw_music::FingeredChordsSustainPolicyEnum::Value::Notes));

    std::vector<ChordTypeEnum::Value> expectedChordType = {
        ChordTypeEnum::Value::M,
        ChordTypeEnum::Value::M6,
        ChordTypeEnum::Value::M6,
        ChordTypeEnum::Value::M7,
        ChordTypeEnum::Value::M7,
        ChordTypeEnum::Value::M7s11,
        ChordTypeEnum::Value::M7s11,
        ChordTypeEnum::Value::M7s11,
        ChordTypeEnum::Value::M9,
        ChordTypeEnum::Value::M7_9,
        ChordTypeEnum::Value::M7_9,
        ChordTypeEnum::Value::M6_9,
        ChordTypeEnum::Value::M6_9,
        ChordTypeEnum::Value::aug,
        ChordTypeEnum::Value::m,
        ChordTypeEnum::Value::m6,
        ChordTypeEnum::Value::m7,
        ChordTypeEnum::Value::m7,
        ChordTypeEnum::Value::m7b5,
        ChordTypeEnum::Value::m9,
        ChordTypeEnum::Value::m7_9,
        ChordTypeEnum::Value::m7_9,
        ChordTypeEnum::Value::m7_11,
        ChordTypeEnum::Value::m7_11,
        ChordTypeEnum::Value::m7_11,
        ChordTypeEnum::Value::m7_11,
        ChordTypeEnum::Value::mM7,
        ChordTypeEnum::Value::mM7,
        ChordTypeEnum::Value::mM7_9,
        ChordTypeEnum::Value::mM7_9,
        ChordTypeEnum::Value::dim,
        ChordTypeEnum::Value::dim7,
        ChordTypeEnum::Value::_7,
        ChordTypeEnum::Value::_7,
        ChordTypeEnum::Value::_7sus4,
        ChordTypeEnum::Value::_7b5,
        ChordTypeEnum::Value::_79,
        ChordTypeEnum::Value::_79,
        ChordTypeEnum::Value::_7s11,
        ChordTypeEnum::Value::_7s11,
        ChordTypeEnum::Value::_7_13,
        ChordTypeEnum::Value::_7_13,
        ChordTypeEnum::Value::_7b9,
        ChordTypeEnum::Value::_7b9,
        ChordTypeEnum::Value::_7b13,
        ChordTypeEnum::Value::_7s9,
        // No root note,
        // ChordType::Value::_7s9,
        ChordTypeEnum::Value::_7s9,
        // No root note,
        // ChordType::Value::_7s9,
        ChordTypeEnum::Value::Mj7aug,
        ChordTypeEnum::Value::_7aug,
        // ChordType::Value::No root note,
        // ChordType::Value::_7aug,
        ChordTypeEnum::Value::sus4,
        ChordTypeEnum::Value::_1p2p5,
    };

    EXPECT_EQ(pitches.size(), expectedChordType.size());

    std::vector<testUtils::ChordInfo> expectedChords;
    for (auto c : expectedChordType) {
        expectedChords.emplace_back(testUtils::ChordInfo{PitchClass::Value::C, c, 1, 1});
    }

    testUtils::testChords(expectedChords, chordTrack);
}

// Casio-style fingered chords.
TEST(FingeredChordsTest, schemeC) {
    using namespace bw_music;

    std::vector<std::vector<bw_music::Pitch>> pitches = {// C
                                                         {60, 64, 67},
                                                         // Cm
                                                         {60, 63, 67},
                                                         // Cdim
                                                         {60, 63, 66},
                                                         // Caug
                                                         {60, 64, 68},
                                                         // Csus4
                                                         {60, 65, 67},
                                                         // C7
                                                         {60, 64, 70},
                                                         // C7
                                                         {60, 64, 67, 70},
                                                         // Cm7
                                                         {60, 63, 70},
                                                         // Cm7
                                                         {60, 63, 67, 70},
                                                         // Cmaj7
                                                         {60, 64, 71},
                                                         // Cmaj7
                                                         {60, 64, 67, 71},
                                                         // Cm7b5
                                                         {60, 63, 66, 70},
                                                         // C7b5
                                                         {60, 64, 66, 70},
                                                         // C7sus4
                                                         {60, 65, 67, 70},
                                                         // Cadd9
                                                         {60, 62, 64},
                                                         // Cadd9
                                                         {60, 62, 64, 67},
                                                         // Cmadd9
                                                         {60, 62, 63},
                                                         // Cmadd9
                                                         {60, 62, 63, 67},
                                                         // CmM7
                                                         {60, 63, 71},
                                                         // CmM7
                                                         {60, 63, 67, 71},
                                                         // Cdim7
                                                         {60, 63, 66, 69}};

    bw_music::TrackBuilder track;
    for (const auto& v : pitches) {
        babelwires::Rational time = 1;
        for (auto p : v) {
            track.addEvent(NoteOnEvent{time, p});
            time = 0;
        }
        time = 1;
        for (auto p : v) {
            track.addEvent(NoteOffEvent{time, p});
            time = 0;
        }
    }

    BW_ASSERT_RESULT_ASSIGN(bw_music::Track chordTrack,
        bw_music::fingeredChordsFunction(track.finishAndGetTrack(), bw_music::FingeredChordsSustainPolicyEnum::Value::Notes));

    std::vector<ChordTypeEnum::Value> expectedChordType = {
        ChordTypeEnum::Value::M,    ChordTypeEnum::Value::m,      ChordTypeEnum::Value::dim, ChordTypeEnum::Value::aug,
        ChordTypeEnum::Value::sus4, ChordTypeEnum::Value::_7,     ChordTypeEnum::Value::_7,  ChordTypeEnum::Value::m7,
        ChordTypeEnum::Value::m7,   ChordTypeEnum::Value::M7,     ChordTypeEnum::Value::M7,  ChordTypeEnum::Value::m7b5,
        ChordTypeEnum::Value::_7b5, ChordTypeEnum::Value::_7sus4, ChordTypeEnum::Value::M9,  ChordTypeEnum::Value::M9,
        ChordTypeEnum::Value::m9,   ChordTypeEnum::Value::m9,     ChordTypeEnum::Value::mM7, ChordTypeEnum::Value::mM7,
        ChordTypeEnum::Value::dim7};

    EXPECT_EQ(pitches.size(), expectedChordType.size());

    std::vector<testUtils::ChordInfo> expectedChords;
    for (auto c : expectedChordType) {
        expectedChords.emplace_back(testUtils::ChordInfo{PitchClass::Value::C, c, 1, 1});
    }

    testUtils::testChords(expectedChords, chordTrack);
}

TEST(FingeredChordsTest, processor) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);

    bw_music::FingeredChordsProcessor processor(testEnvironment.m_projectContext);

    processor.getInput().setToDefault();
    processor.getOutput().setToDefault();

    auto input = bw_music::FingeredChordsProcessorInput::Instance(processor.getInput());
    const auto output = bw_music::FingeredChordsProcessorOutput::ConstInstance(processor.getOutput());

    input.getPolicy().set(bw_music::FingeredChordsSustainPolicyEnum::Value::Notes);

    {
        bw_music::TrackBuilder track;
        track.addEvent(bw_music::NoteOnEvent(0, 60));
        track.addEvent(bw_music::NoteOnEvent(0, 64));
        track.addEvent(bw_music::NoteOnEvent(0, 67));
        track.addEvent(bw_music::NoteOffEvent(1, 60));
        track.addEvent(bw_music::NoteOffEvent(0, 64));
        track.addEvent(bw_music::NoteOffEvent(0, 67));
        track.addEvent(bw_music::NoteOnEvent(1, 62));
        track.addEvent(bw_music::NoteOnEvent(0, 65));
        track.addEvent(bw_music::NoteOnEvent(0, 69));
        track.addEvent(bw_music::NoteOffEvent(1, 62));
        track.addEvent(bw_music::NoteOffEvent(0, 65));
        track.addEvent(bw_music::NoteOffEvent(0, 69));
        input.getNotes().set(track.finishAndGetTrack());
    }

    processor.process(testEnvironment.m_log);

    testUtils::testChords(
        {
            {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::M, 1},
            {bw_music::PitchClass::Value::D, bw_music::ChordTypeEnum::Value::m, 1, 1},
        },
        output.getChords().get());

    processor.getInput().clearChanges();
    input.getPolicy().set(bw_music::FingeredChordsSustainPolicyEnum::Value::Hold);
    processor.process(testEnvironment.m_log);

    testUtils::testChords(
        {
            {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::M, 2},
            {bw_music::PitchClass::Value::D, bw_music::ChordTypeEnum::Value::m, 1},
        },
        output.getChords().get());

    processor.getInput().clearChanges();
    {
        bw_music::TrackBuilder track;
        track.addEvent(bw_music::NoteOnEvent(0, 60));
        track.addEvent(bw_music::NoteOnEvent(0, 64));
        track.addEvent(bw_music::NoteOnEvent(0, 67));
        track.addEvent(bw_music::NoteOffEvent(1, 60));
        track.addEvent(bw_music::NoteOffEvent(0, 64));
        track.addEvent(bw_music::NoteOffEvent(0, 67));
        track.addEvent(bw_music::NoteOnEvent(1, 64));
        track.addEvent(bw_music::NoteOnEvent(0, 67));
        track.addEvent(bw_music::NoteOnEvent(0, 71));
        track.addEvent(bw_music::NoteOffEvent(1, 64));
        track.addEvent(bw_music::NoteOffEvent(0, 67));
        track.addEvent(bw_music::NoteOffEvent(0, 71));
        input.getNotes().set(track.finishAndGetTrack());
    }
    processor.process(testEnvironment.m_log);

    testUtils::testChords(
        {
            {bw_music::PitchClass::Value::C, bw_music::ChordTypeEnum::Value::M, 2},
            {bw_music::PitchClass::Value::E, bw_music::ChordTypeEnum::Value::m, 1},
        },
        output.getChords().get());
}

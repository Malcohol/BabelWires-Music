SET( SEQUENCELIB_TESTS_SRCS
      musicLibTests.cpp
      accompanimentSequencerTest.cpp
      buildAccompanimentTest.cpp
      chordMapProcessorTest.cpp
      chordTypeSetTest.cpp
      concatenateProcessorTest.cpp
      excerptProcessorTest.cpp
      fingeredChordsProcessorTest.cpp
      filteredTrackIteratorTest.cpp
      fitToChordFunctionTest.cpp
      getChordTypesProcessorTest.cpp
      instrumentEventTest.cpp
      instrumentsTest.cpp
      keySignatureEventTest.cpp
      mergeProcessorTest.cpp
      monophonicNoteIteratorTest.cpp
      monophonicSubtracksProcessorTest.cpp
      minCentreMaxValueTest.cpp
      minMaxValueTest.cpp
      musicTypesTest.cpp
      musicUtilitiesTest.cpp
      percussionMapProcessorTest.cpp
      percussionSetWithPitchMapTest.cpp
      quantizeProcessorTest.cpp
      repeatProcessorTest.cpp
      splitAtPitchProcessorTest.cpp
      tempoValueTest.cpp
      textEventTest.cpp
      timeSignatureEventTest.cpp
      timeSignatureTypeTest.cpp
      trackBuilderTest.cpp
      trackTest.cpp
      trackTraverserTest.cpp
      trackTypeTest.cpp
      transposeProcessorTest.cpp
   )

ADD_EXECUTABLE( musicLibTests ${SEQUENCELIB_TESTS_SRCS} )
TARGET_INCLUDE_DIRECTORIES( musicLibTests PRIVATE ${PROJECT_SOURCE_DIR} )
TARGET_LINK_LIBRARIES(musicLibTests BaseLib musicLib testUtils libTestUtils TestPluginLib seqTestUtils gtest)

if(BUILD_TESTING)
   register_test_executable(musicLibTests)
endif()

SET( SMF_TESTS_SRCS
      percussionTests.cpp
      instrumentParserTests.cpp
      midiInstrumentMappingTests.cpp
      parserTests.cpp
      smfTests.cpp
      sampleProjectLoadTest.cpp
      saveLoadTests.cpp
      testSuiteTests.cpp
   )

FILE(GLOB MidiTestSuiteFiles CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/test-midi-files/midi/*.mid")

MESSAGE("Copying test suite files to build folder")
FILE(COPY ${MidiTestSuiteFiles} DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")

ADD_EXECUTABLE( SmfTests ${SMF_TESTS_SRCS} )
TARGET_COMPILE_DEFINITIONS(SmfTests PRIVATE
   BW_MIDI_TO_MIDI_SAMPLE_PROJECT_DIR="${PROJECT_SOURCE_DIR}/Domains/Music/Samples/MidiToMidi/DucksInARow_Round"
)
TARGET_INCLUDE_DIRECTORIES( SmfTests PRIVATE ${PROJECT_SOURCE_DIR} )
TARGET_LINK_LIBRARIES(SmfTests BaseLib seqTestUtils SmfLib testUtils libTestUtils gtest)

if(BUILD_TESTING)
   register_test_executable(SmfTests)
endif()

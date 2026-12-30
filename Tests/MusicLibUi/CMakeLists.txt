if(BUILD_TESTING)
   SET( MUSICLIBUI_TESTS_SRCS
      musicLibUiTests.cpp
      timeSignatureUiTest.cpp
   )

   ADD_EXECUTABLE( musicLibUiTests ${MUSICLIBUI_TESTS_SRCS} )
   TARGET_INCLUDE_DIRECTORIES( musicLibUiTests PRIVATE ${PROJECT_SOURCE_DIR} )
   TARGET_LINK_LIBRARIES(musicLibUiTests musicLibUi testUtils gtest)
   register_test_executable(musicLibUiTests)
endif()

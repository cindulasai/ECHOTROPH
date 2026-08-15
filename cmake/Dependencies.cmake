include(FetchContent)

set(FETCHCONTENT_UPDATES_DISCONNECTED ON)

if(ECHOTROPH_BUILD_TESTS)
  FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG 2b60af89e23d28eefc081bc930831ee9d45ea58b
  )
  FetchContent_MakeAvailable(Catch2)
  list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
endif()

if(ECHOTROPH_BUILD_PLUGIN)
  FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7c9d3783b127263d72bb65fe0a7e2dc8a02a7ac2
  )
  FetchContent_MakeAvailable(JUCE)
endif()

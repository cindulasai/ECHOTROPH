include(Catch)

add_executable(echotroph_tests
  unit/BuildContractTests.cpp
  unit/UnitsTests.cpp
  unit/FixedContainersTests.cpp
  unit/DspMathTests.cpp
  unit/KeyedRandomTests.cpp
  unit/ParameterTimelineTests.cpp
  unit/LivingTapeTests.cpp
  unit/FlowAnalyzerTests.cpp
  unit/MemoryQueryTests.cpp
  unit/InputConditionerTests.cpp
  unit/OutputSafetyTests.cpp
  unit/OrganismTests.cpp
  property/EngineRenderPropertyTests.cpp
  unit/FixtureGeneratorTests.cpp
  integration/WavFileTests.cpp
)

target_link_libraries(echotroph_tests
  PRIVATE
    ECHOTROPH::tools_support
    Catch2::Catch2WithMain
    echotroph_project_options
    echotroph_project_warnings
)

catch_discover_tests(echotroph_tests)

add_executable(echotroph_realtime_tests allocation/RealtimeGuardTests.cpp)
target_link_libraries(echotroph_realtime_tests
  PRIVATE
    ECHOTROPH::engine
    Catch2::Catch2WithMain
    echotroph_project_options
    echotroph_project_warnings
)
target_include_directories(echotroph_realtime_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)
catch_discover_tests(echotroph_realtime_tests)

if(ECHOTROPH_BUILD_PLUGIN)
  add_executable(echotroph_plugin_tests
    plugin/ProcessorTests.cpp
    plugin/UiRenderTests.cpp
  )
  target_link_libraries(echotroph_plugin_tests PRIVATE ECHOTROPH Catch2::Catch2WithMain
    juce::juce_audio_processors echotroph_project_options)
  target_include_directories(echotroph_plugin_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)
  target_compile_definitions(echotroph_plugin_tests PRIVATE
    ECHOTROPH_UI_SNAPSHOT_PATH="${CMAKE_BINARY_DIR}/evidence/echotroph-ui.png")
  catch_discover_tests(echotroph_plugin_tests)

  add_executable(echotroph_plugin_realtime_tests allocation/PluginRealtimeGuardTests.cpp)
  target_link_libraries(echotroph_plugin_realtime_tests PRIVATE ECHOTROPH Catch2::Catch2WithMain
    juce::juce_audio_processors echotroph_project_options)
  target_include_directories(echotroph_plugin_realtime_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)
  catch_discover_tests(echotroph_plugin_realtime_tests)

  if(APPLE)
    add_test(
      NAME echotroph.vst3.signature
      COMMAND /usr/bin/codesign --verify --deep --strict --verbose=2
        $<TARGET_BUNDLE_DIR:ECHOTROPH_VST3>
    )
  endif()
endif()

add_library(echotroph_core STATIC
  core/Version.cpp
)

add_library(ECHOTROPH::core ALIAS echotroph_core)

target_include_directories(echotroph_core
  PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>
)

target_link_libraries(echotroph_core
  PUBLIC echotroph_project_options
  PRIVATE echotroph_project_warnings
)

target_compile_definitions(echotroph_core
  PUBLIC
    ECHOTROPH_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    ECHOTROPH_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    ECHOTROPH_VERSION_PATCH=${PROJECT_VERSION_PATCH}
)

add_library(echotroph_analysis STATIC
  analysis/FlowAnalyzer.cpp
)
add_library(ECHOTROPH::analysis ALIAS echotroph_analysis)
target_include_directories(echotroph_analysis PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>)
target_link_libraries(echotroph_analysis PUBLIC ECHOTROPH::core echotroph_project_options
  PRIVATE echotroph_project_warnings)

add_library(echotroph_memory STATIC
  memory/LivingTape.cpp
  memory/LivingMemory.cpp
)
add_library(ECHOTROPH::memory ALIAS echotroph_memory)
target_include_directories(echotroph_memory PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>)
target_link_libraries(echotroph_memory PUBLIC ECHOTROPH::analysis ECHOTROPH::core echotroph_project_options
  PRIVATE echotroph_project_warnings)

add_library(echotroph_engine STATIC
  engine/Parameters.cpp
  engine/ParameterTimeline.cpp
  engine/InputConditioner.cpp
  engine/StereoSafety.cpp
  engine/EchotrophEngine.cpp
)
add_library(ECHOTROPH::engine ALIAS echotroph_engine)
target_include_directories(echotroph_engine PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>)
add_library(echotroph_organisms STATIC
  organisms/Weave.cpp
  organisms/Murmur.cpp
  organisms/Graft.cpp
  organisms/Tide.cpp
  organisms/Bloom.cpp
  organisms/OrganismRack.cpp
)
add_library(ECHOTROPH::organisms ALIAS echotroph_organisms)
target_include_directories(echotroph_organisms PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>)
target_link_libraries(echotroph_organisms PUBLIC ECHOTROPH::memory ECHOTROPH::core echotroph_project_options
  PRIVATE echotroph_project_warnings)

target_link_libraries(echotroph_engine PUBLIC ECHOTROPH::organisms ECHOTROPH::memory ECHOTROPH::core echotroph_project_options
  PRIVATE echotroph_project_warnings)

if(ECHOTROPH_BUILD_PLUGIN)
  juce_add_plugin(ECHOTROPH
    COMPANY_NAME "ECHOTROPH Open Source"
    COMPANY_WEBSITE "https://github.com/echotroph/echotroph"
    COMPANY_EMAIL ""
    BUNDLE_ID "org.echotroph.audio"
    PLUGIN_MANUFACTURER_CODE Ectr
    PLUGIN_CODE Ec01
    FORMATS VST3
    PRODUCT_NAME "ECHOTROPH"
    DESCRIPTION "Living-memory audio effect"
    VST3_CATEGORIES Fx Reverb Delay
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
  )

  target_sources(ECHOTROPH PRIVATE
    plugin/PluginProcessor.cpp
    plugin/PluginProcessor.h
    ui/PluginEditor.cpp
    ui/PluginEditor.h
  )
  target_include_directories(ECHOTROPH PRIVATE ${PROJECT_SOURCE_DIR}/src)
  target_link_libraries(ECHOTROPH
    PRIVATE
      ECHOTROPH::engine
      juce::juce_audio_utils
      juce::juce_dsp
      echotroph_project_options
    PUBLIC
      juce::juce_recommended_config_flags
      juce::juce_recommended_lto_flags
  )
  target_compile_definitions(ECHOTROPH
    PUBLIC
      JUCE_WEB_BROWSER=0
      JUCE_USE_CURL=0
      JUCE_VST3_CAN_REPLACE_VST2=0
  )

  # JUCE creates moduleinfo.json after its bundle-signing check. Re-seal the
  # finished development bundle so macOS hosts see a coherent VST3 package.
  if(APPLE)
    add_custom_command(TARGET ECHOTROPH_VST3 POST_BUILD
      COMMAND /usr/bin/codesign --force --deep --sign - --timestamp=none
        "$<TARGET_BUNDLE_DIR:ECHOTROPH_VST3>"
      COMMENT "Ad-hoc signing the completed ECHOTROPH VST3 bundle"
      VERBATIM
    )

    set(ECHOTROPH_PACKAGE
      "${CMAKE_BINARY_DIR}/dist/ECHOTROPH-${PROJECT_VERSION}-macOS-${CMAKE_SYSTEM_PROCESSOR}-VST3.zip")
    add_custom_target(echotroph_package_vst3
      COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/dist"
      COMMAND /usr/bin/ditto -c -k --sequesterRsrc --keepParent
        "$<TARGET_BUNDLE_DIR:ECHOTROPH_VST3>" "${ECHOTROPH_PACKAGE}"
      DEPENDS ECHOTROPH_VST3
      COMMENT "Packaging ${ECHOTROPH_PACKAGE}"
      VERBATIM
    )
  endif()
endif()

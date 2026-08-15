add_library(echotroph_tools_support STATIC
  fixtures/FixtureGenerator.cpp
  render/WavFile.cpp
)
add_library(ECHOTROPH::tools_support ALIAS echotroph_tools_support)
target_include_directories(echotroph_tools_support PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>)
target_link_libraries(echotroph_tools_support PUBLIC ECHOTROPH::engine echotroph_project_options
  PRIVATE echotroph_project_warnings)

add_executable(echotroph_render render/main.cpp)
target_link_libraries(echotroph_render PRIVATE ECHOTROPH::tools_support
  echotroph_project_options echotroph_project_warnings)

add_executable(echotroph_make_fixtures fixtures/main.cpp)
target_link_libraries(echotroph_make_fixtures PRIVATE ECHOTROPH::tools_support
  echotroph_project_options echotroph_project_warnings)

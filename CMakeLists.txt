cmake_minimum_required(VERSION 3.25)

project(ECHOTROPH VERSION 0.1.0 LANGUAGES C CXX)

option(ECHOTROPH_BUILD_TESTS "Build ECHOTROPH tests" ON)
option(ECHOTROPH_BUILD_PLUGIN "Build ECHOTROPH plugin targets" ON)
set(ECHOTROPH_SANITIZERS "" CACHE STRING
  "Comma-separated Clang/GCC sanitizers (for example: undefined or address,undefined)")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(ProjectOptions)
include(Dependencies)

echotroph_configure_project()

add_subdirectory(src)
add_subdirectory(tools)

if(ECHOTROPH_BUILD_TESTS)
  include(CTest)
  enable_testing()
  add_subdirectory(tests)
endif()

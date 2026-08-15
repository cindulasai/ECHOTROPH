function(echotroph_configure_project)
  set(CMAKE_CXX_STANDARD 20 PARENT_SCOPE)
  set(CMAKE_CXX_STANDARD_REQUIRED ON PARENT_SCOPE)
  set(CMAKE_CXX_EXTENSIONS OFF PARENT_SCOPE)

  add_library(echotroph_project_options INTERFACE)
  target_compile_features(echotroph_project_options INTERFACE cxx_std_20)

  add_library(echotroph_project_warnings INTERFACE)
  if(MSVC)
    target_compile_options(echotroph_project_warnings INTERFACE /W4 /permissive- /EHsc)
  else()
    target_compile_options(echotroph_project_warnings INTERFACE
      -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow
      -Wnon-virtual-dtor -Wold-style-cast -Woverloaded-virtual)
    target_compile_options(echotroph_project_options INTERFACE -ffp-contract=off)
  endif()

  if(ECHOTROPH_SANITIZERS AND NOT MSVC)
    target_compile_options(echotroph_project_options INTERFACE
      -fsanitize=${ECHOTROPH_SANITIZERS} -fno-omit-frame-pointer)
    target_link_options(echotroph_project_options INTERFACE
      -fsanitize=${ECHOTROPH_SANITIZERS} -fno-omit-frame-pointer)
  endif()
endfunction()

# An alternative to the Makefile:
#   cmake -S . -B build/cmake && cmake --build build/cmake && ctest --test-dir build/cmake
cmake_minimum_required(VERSION 3.16)
project(portugal_passaporte LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(portugal_passaporte STATIC src/portugal_passaporte.c)
target_include_directories(portugal_passaporte PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
if(NOT MSVC)
  target_compile_options(portugal_passaporte PRIVATE -Wall -Wextra -Wpedantic -Werror -Wconversion -Wsign-conversion)
endif()

include(CTest)
if(BUILD_TESTING)
  add_executable(test_portugal_passaporte tests/test_portugal_passaporte.c)
  target_link_libraries(test_portugal_passaporte PRIVATE portugal_passaporte)
  if(NOT MSVC)
    target_compile_options(test_portugal_passaporte PRIVATE -Wall -Wextra -Wpedantic -Werror -Wconversion -Wsign-conversion)
  endif()
  add_test(NAME test_portugal_passaporte COMMAND test_portugal_passaporte)
endif()

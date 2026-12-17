cmake_minimum_required(VERSION 3.16)

project(portugal_passaporte
  VERSION 0.1.0
  DESCRIPTION "Validate the National Passport Number of Portugal"
  HOMEPAGE_URL "https://github.com/publicprojects-io/portugal-passaporte/tree/main/implementations/cpp"
  LANGUAGES CXX)

include(GNUInstallDirs)

# The header-only library: link publicprojects::portugal_passaporte to get the include path and C++17.
add_library(portugal_passaporte INTERFACE)
add_library(publicprojects::portugal_passaporte ALIAS portugal_passaporte)
target_include_directories(portugal_passaporte INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_compile_features(portugal_passaporte INTERFACE cxx_std_17)

# cmake --install puts the header and a package configuration in place, so that
# find_package(portugal_passaporte CONFIG REQUIRED) provides publicprojects::portugal_passaporte.
install(TARGETS portugal_passaporte EXPORT portugal_passaporte-targets)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT portugal_passaporte-targets
  FILE portugal_passaporteConfig.cmake
  NAMESPACE publicprojects::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/portugal_passaporte)

# The tests build only when this is the top-level project, not when it is fetched by another.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  option(BUILD_TESTING "Build the tests" ON)
  if(BUILD_TESTING)
    enable_testing()
    add_executable(test_portugal_passaporte tests/test_portugal_passaporte.cpp tests/second_unit.cpp)
    target_link_libraries(test_portugal_passaporte PRIVATE publicprojects::portugal_passaporte)
    set_target_properties(test_portugal_passaporte PROPERTIES CXX_EXTENSIONS OFF)
    if(MSVC)
      target_compile_options(test_portugal_passaporte PRIVATE /W4 /WX /utf-8)
    else()
      target_compile_options(test_portugal_passaporte PRIVATE -Wall -Wextra -Wpedantic -Werror -Wconversion -Wsign-conversion -Wshadow)
    endif()
    add_test(NAME test_portugal_passaporte COMMAND test_portugal_passaporte)
  endif()
endif()

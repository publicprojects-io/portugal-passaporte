// A second translation unit that includes the header. The test program links it with
// test_portugal_passaporte.cpp, which proves that every function in the header is inline: a function that
// is not would be defined twice and fail to link.

#include <publicprojects/portugal_passaporte.hpp>

#include <string_view>

bool second_unit_is_valid(std::string_view value);

bool second_unit_is_valid(std::string_view value) {
    return publicprojects::portugal_passaporte::is_valid(value);
}

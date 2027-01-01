#pragma once

#include <array>
#include <cstdint>
#include <string_view>

inline constexpr char WHITESPACE[] = " \t\r\n\f\v";

std::string_view trim(std::string_view text);
void checkRange(long long value, int min, int max);
int parseInRange(std::string_view text, int min, int max);
std::array<char, 32> toBinary(std::uint32_t word);
std::array<char, 8> toHex(std::uint32_t word);

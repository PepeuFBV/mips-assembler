#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <string_view>

using LabelMap = std::map<std::string, int, std::less<>>; // std::less<> looks up a string_view without copying it
using Operands = std::array<std::string_view, 3>;

std::uint32_t parseRegister(std::string_view operand);
Operands splitOperands(std::string_view line, std::size_t expected);
bool isNumericTarget(std::string_view target);
int labelIndex(std::string_view label, const LabelMap& labels);

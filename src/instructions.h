#pragma once

#include <cstdint>
#include <string_view>
#include "registers.h"

std::uint32_t assembleInstruction(std::string_view operands, std::string_view mnemonic, const LabelMap& labels, int instructionIndex);

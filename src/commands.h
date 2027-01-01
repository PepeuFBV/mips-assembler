#pragma once

#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

string assembleInstruction(string operands, string mnemonic, unordered_map<string, int> labels, int instructionIndex);
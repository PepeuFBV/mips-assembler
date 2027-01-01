#include <algorithm>
#include <iostream>
#include <climits>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <map>
#include <unordered_map>
#include <stdexcept>
#include "converter.h"

using namespace std;

string decimalToBinary(int number, int bitWidth) {
	uint32_t bits = static_cast<uint32_t>(number);
	string binary(bitWidth, '0');

	for (int i = 0; i < bitWidth; i++) {
		if ((bits >> i) & 1u) binary[bitWidth - 1 - i] = '1';
	}

	return binary;
}

string trim(const string& text) {
	const char* whitespace = " \t\r\n\f\v";
	size_t first = text.find_first_not_of(whitespace);
	return first == string::npos ? "" : text.substr(first, text.find_last_not_of(whitespace) - first + 1);
}

void checkRange(long long value, int min, int max) {
	if (value < min || value > max) {
		throw invalid_argument("value out of range (" + to_string(min) + " to " + to_string(max) + ")");
	}
}

int parseInRange(const string& text, int min, int max) {
	size_t digits = !text.empty() && (text[0] == '-' || text[0] == '+') ? 1 : 0;
	if (digits == text.size() || text.find_first_not_of("0123456789", digits) != string::npos) {
		throw invalid_argument("invalid number '" + text + "'");
	}

	long long value;
	try {
		value = stoll(text);
	}
	catch (const out_of_range&) {
		value = LLONG_MAX;
	}
	checkRange(value, min, max);
	return static_cast<int>(value);
}

string registerToBinary(const string& operand, int bitWidth) {
	static const unordered_map<string, int> names = {
		{"zero", 0}, {"at", 1}, {"v0", 2}, {"v1", 3},
		{"a0", 4}, {"a1", 5}, {"a2", 6}, {"a3", 7},
		{"t0", 8}, {"t1", 9}, {"t2", 10}, {"t3", 11},
		{"t4", 12}, {"t5", 13}, {"t6", 14}, {"t7", 15},
		{"s0", 16}, {"s1", 17}, {"s2", 18}, {"s3", 19},
		{"s4", 20}, {"s5", 21}, {"s6", 22}, {"s7", 23},
		{"t8", 24}, {"t9", 25}, {"k0", 26}, {"k1", 27},
		{"gp", 28}, {"sp", 29}, {"fp", 30}, {"s8", 30}, {"ra", 31}
	};

	string text = trim(operand);
	string reg = text.empty() || text[0] != '$' ? "" : text.substr(1);

	int regNumber = -1;
	if (!reg.empty() && reg.find_first_not_of("0123456789") == string::npos) {
		regNumber = static_cast<int>(min(strtoul(reg.c_str(), nullptr, 10), 32UL));
	}
	else {
		auto match = names.find(reg);
		if (match != names.end()) regNumber = match->second;
	}

	if (regNumber < 0 || regNumber > 31) throw invalid_argument("invalid register '" + text + "'");
	return decimalToBinary(regNumber, bitWidth);
}

string binaryToHex(string binary) {
	string hexadecimal, nibble;

	for (int k = 0; k < 31; k += 4) {
		nibble = binary.substr(k, 4);

		map<string, char> hexMap = {
		{"0000", '0'}, {"0001", '1'}, {"0010", '2'}, {"0011", '3'},
		{"0100", '4'}, {"0101", '5'}, {"0110", '6'}, {"0111", '7'},
		{"1000", '8'}, {"1001", '9'}, {"1010", 'a'}, {"1011", 'b'},
		{"1100", 'c'}, {"1101", 'd'}, {"1110", 'e'}, {"1111", 'f'}
		};

		char digit = hexMap[nibble];

		hexadecimal += digit;
	}

	while (hexadecimal.length() < 8) {
		hexadecimal.insert(0, "0");
	}

	return hexadecimal;
}
#include <algorithm>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include "registers.h"
#include "converter.h"

using namespace std;

uint32_t parseRegister(string_view operand) {
	static const unordered_map<string_view, int> names = {
		{"zero", 0}, {"at", 1}, {"v0", 2}, {"v1", 3},
		{"a0", 4}, {"a1", 5}, {"a2", 6}, {"a3", 7},
		{"t0", 8}, {"t1", 9}, {"t2", 10}, {"t3", 11},
		{"t4", 12}, {"t5", 13}, {"t6", 14}, {"t7", 15},
		{"s0", 16}, {"s1", 17}, {"s2", 18}, {"s3", 19},
		{"s4", 20}, {"s5", 21}, {"s6", 22}, {"s7", 23},
		{"t8", 24}, {"t9", 25}, {"k0", 26}, {"k1", 27},
		{"gp", 28}, {"sp", 29}, {"fp", 30}, {"s8", 30}, {"ra", 31}
	};

	string_view text = trim(operand);
	string_view reg = text.empty() || text[0] != '$' ? string_view() : text.substr(1);

	int regNumber = -1;
	if (!reg.empty() && reg.find_first_not_of("0123456789") == string_view::npos) {
		regNumber = 0;
		for (char digit : reg) regNumber = min(regNumber * 10 + (digit - '0'), 32); // capped, so it cannot overflow
	}
	else {
		auto match = names.find(reg);
		if (match != names.end()) regNumber = match->second;
	}

	if (regNumber < 0 || regNumber > 31) throw invalid_argument("invalid register '" + string(text) + "'");
	return static_cast<uint32_t>(regNumber);
}

Operands splitOperands(string_view line, size_t expected) {
	size_t count = line.empty() ? 0 : static_cast<size_t>(std::count(line.begin(), line.end(), ',')) + 1;
	if (count != expected) {
		throw invalid_argument("expected " + to_string(expected) + (expected == 1 ? " operand" : " operands") + ", got " + to_string(count));
	}

	Operands operands;
	size_t start = 0;
	for (size_t i = 0; i < expected; i++) {
		size_t comma = line.find(',', start);
		operands[i] = trim(line.substr(start, comma - start));
		start = comma + 1;
	}
	for (size_t i = 0; i < expected; i++) {
		if (operands[i].empty()) throw invalid_argument("missing operand");
	}
	return operands;
}

// A branch or jump target is either a number, used as is, or a label
bool isNumericTarget(string_view target) {
	return string_view("+-0123456789").find(target[0]) != string_view::npos;
}

int labelIndex(string_view label, const LabelMap& labels) {
	auto match = labels.find(label);
	if (match == labels.end()) throw invalid_argument("undefined label '" + string(label) + "'");
	return match->second;
}

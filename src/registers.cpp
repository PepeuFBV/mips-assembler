#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <unordered_map>
#include "registers.h"
#include "converter.h"

using namespace std;

vector<string> splitOperands(const string& line, size_t expected) {
	vector<string> operands;
	if (!line.empty()) {
		size_t start = 0, comma;
		while ((comma = line.find(',', start)) != string::npos) {
			operands.push_back(trim(line.substr(start, comma - start)));
			start = comma + 1;
		}
		operands.push_back(trim(line.substr(start)));
	}

	if (operands.size() != expected) {
		throw invalid_argument("expected " + to_string(expected) + (expected == 1 ? " operand" : " operands") + ", got " + to_string(operands.size()));
	}
	for (const string& operand : operands) {
		if (operand.empty()) throw invalid_argument("missing operand");
	}
	return operands;
}

// A branch or jump target is either a number, used as is, or a label
bool isNumericTarget(const string& target) {
	return string("+-0123456789").find(target[0]) != string::npos;
}

int labelIndex(const string& label, const unordered_map<string, int>& labels) {
	auto match = labels.find(label);
	if (match == labels.end()) throw invalid_argument("undefined label '" + label + "'");
	return match->second;
}

vector<string> RRL(string line, unordered_map<string, int> labels, int instructionIndex) {
	vector<string> operands = splitOperands(line, 3);
	string r1 = registerToBinary(operands[0], 5);
	string r2 = registerToBinary(operands[1], 5);

	int offset;
	if (isNumericTarget(operands[2])) offset = parseInRange(operands[2], -32768, 32767);
	else {
		offset = labelIndex(operands[2], labels) - (instructionIndex + 1); // relative to PC + 4
		checkRange(offset, -32768, 32767);
	}

	vector<string> fields = { r1, r2, decimalToBinary(offset, 16) };
	return fields;
}

vector<string> RRR(string line) {
	vector<string> operands = splitOperands(line, 3);
	vector<string> fields = { registerToBinary(operands[0], 5), registerToBinary(operands[1], 5), registerToBinary(operands[2], 5) };
	return fields;
}

vector<string> RRI(string line, bool isRfamily, bool isUnsigned) {
	vector<string> operands = splitOperands(line, 3);
	string r1 = registerToBinary(operands[0], 5);
	string r2 = registerToBinary(operands[1], 5);
	string immediate;

	if (isRfamily) immediate = decimalToBinary(parseInRange(operands[2], 0, 31), 5);
	else if (isUnsigned) immediate = decimalToBinary(parseInRange(operands[2], 0, 65535), 16);
	else immediate = decimalToBinary(parseInRange(operands[2], -32768, 32767), 16);

	vector<string> fields = { r1, r2, immediate };
	return fields;
}

vector<string> R(string line) {
	vector<string> operands = splitOperands(line, 1);
	vector<string> fields = { registerToBinary(operands[0], 5) };
	return fields;
}

vector<string> RR(string line) {
	vector<string> operands = splitOperands(line, 2);
	vector<string> fields = { registerToBinary(operands[0], 5), registerToBinary(operands[1], 5) };
	return fields;
}

vector<string> RI(string line) {
	vector<string> operands = splitOperands(line, 2);
	string r = registerToBinary(operands[0], 5);
	string immediate = decimalToBinary(parseInRange(operands[1], 0, 65535), 16);

	vector<string> fields = { r, immediate };
	return fields;
}

vector<string> I(string line) {
	vector<string> fields = { decimalToBinary(stoi(line), 26) };
	return fields;
}

vector<string> RMI(string line) { // used by lw and sw
	vector<string> operands = splitOperands(line, 2);
	string r1 = registerToBinary(operands[0], 5);

	const string& memory = operands[1];
	size_t open = memory.find('(');
	if (open == string::npos || memory.back() != ')') throw invalid_argument("invalid memory operand '" + memory + "'");

	string offset = decimalToBinary(parseInRange(trim(memory.substr(0, open)), -32768, 32767), 16);
	string r2 = registerToBinary(memory.substr(open + 1, memory.size() - open - 2), 5);

	vector<string> fields = { r1, r2, offset };
	return fields;
}

vector<string> L(string line, unordered_map<string, int> labels, int) {
	string target = splitOperands(line, 1)[0];
	string address;

	if (isNumericTarget(target)) {
		address = decimalToBinary(parseInRange(target, 0, 67108863), 26);
	}
	else {
		address = decimalToBinary(labelIndex(target, labels), 26);
		address[5] = '1'; // set the bit for the 0x00400000 base address
	}

	vector<string> fields = { address };
	return fields;
}

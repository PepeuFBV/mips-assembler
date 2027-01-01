#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <unordered_map>
#include "registers.h"
#include "converter.h"

using namespace std;

vector<string> RRL(string line, unordered_map<string, int> labels, int lineNumber) {
	string r1, r2, label;

	size_t endIndex = line.find(',');
	r1 = registerToBinary(line.substr(0, endIndex), 5);

	line = line.substr(endIndex + 1, line.length());

	endIndex = line.find(',');
	r2 = registerToBinary(line.substr(0, endIndex), 5);

	line = line.substr(endIndex + 1, line.length());

	size_t startIndex = line.find(' ');
	label = line.substr(startIndex + 1, line.length());
	int offset = (labels[label] - 1) - (lineNumber + 1); // relative to PC + 4
	checkRange(offset, -32768, 32767);
	string labelAddress = decimalToBinary(offset, 16);

	vector<string> fields = { r1, r2, labelAddress };
	return fields;
}

vector<string> RRR(string line) {
	string r1, r2, r3;

	size_t endIndex = line.find(',');
	r1 = registerToBinary(line.substr(0, endIndex), 5);

	line = line.substr(endIndex + 1, line.length());

	endIndex = line.find(',');
	r2 = registerToBinary(line.substr(0, endIndex), 5);

	line = line.substr(endIndex + 1, line.length());

	endIndex = line.find(',');
	r3 = registerToBinary(line.substr(0, endIndex), 5);

	vector<string> fields = { r1, r2, r3 };
	return fields;
}

vector<string> RRI(string line, bool isRfamily, bool isUnsigned) {
	string r1, r2, immediate;

	size_t endIndex = line.find(',');
	r1 = registerToBinary(line.substr(0, endIndex), 5);

	line = line.substr(endIndex + 1, line.length());

	endIndex = line.find(',');
	r2 = registerToBinary(line.substr(0, endIndex), 5);

	line = line.substr(endIndex + 1, line.length());

	size_t startIndex = line.find(' ');
	immediate = line.substr(startIndex + 1, line.length());

	if (isRfamily) immediate = decimalToBinary(parseInRange(immediate, 0, 31), 5);
	else if (isUnsigned) immediate = decimalToBinary(parseInRange(immediate, 0, 65535), 16);
	else immediate = decimalToBinary(parseInRange(immediate, -32768, 32767), 16);

	vector<string> fields = { r1, r2, immediate };
	return fields;
}

vector<string> R(string line) {
	string r;

	size_t endIndex = line.find(',');
	r = registerToBinary(line.substr(0, endIndex), 5);

	vector<string> fields = { r };
	return fields;
}

vector<string> RR(string line) {
	string r1, r2;

	size_t endIndex = line.find(',');
	r1 = registerToBinary(line.substr(0, endIndex), 5);

	line = line.substr(endIndex + 1, line.length());

	endIndex = line.find(',');
	r2 = registerToBinary(line.substr(0, endIndex), 5);

	vector<string> fields = { r1, r2 };
	return fields;
}

vector<string> RI(string line) {
	string r, immediate;

	size_t endIndex = line.find(',');
	r = registerToBinary(line.substr(0, endIndex), 5);

	line = line.substr(endIndex + 1, line.length());

	size_t startIndex = line.find(' ');
	immediate = line.substr(startIndex + 1, line.length());
	immediate = decimalToBinary(parseInRange(immediate, 0, 65535), 16);

	vector<string> fields = { r, immediate };
	return fields;
}

vector<string> I(string line) {
	vector<string> fields = { decimalToBinary(stoi(line), 26) };
	return fields;
}

vector<string> RMI(string line) { // used by lw and sw
	string r1, r2, offset;

	size_t endIndex = line.find(',');
	r1 = registerToBinary(line.substr(0, endIndex), 5);

	line = line.substr(endIndex + 1, line.length());

	line.erase(remove(line.begin(), line.end(), ' '), line.end());
	
	endIndex = line.find('(');
	offset = line.substr(0, endIndex);

	offset = decimalToBinary(parseInRange(offset, -32768, 32767), 16);

	size_t registerStart = line.find('(') + 1;
	size_t registerEnd = line.find(')');
	r2 = registerToBinary(line.substr(registerStart, registerEnd - registerStart), 5);

	vector<string> fields = { r1, r2, offset };
	return fields;
}

vector<string> L(string line, unordered_map<string, int> labels, int lineNumber) {
	string label;
	
	label = line.substr(0, line.length());

	string labelAddress = decimalToBinary(labels[label] - 1, 26);
	labelAddress[5] = '1'; // set the bit for the 0x00400000 base address

	vector<string> fields = { labelAddress };
	return fields;
}
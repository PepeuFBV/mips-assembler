#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include "registers.h"
#include "converter.h"

using namespace std;

vector<string> RRL(string line, unordered_map<string, int> labels, int lineNumber) {
	string r1, r2, label;

	size_t startIndex = line.find('$'); // find the '$'
	size_t endIndex = line.find(','); // find the ','
	r1 = line.substr(startIndex + 1, endIndex - 1);
	if (r1[0] >= '0' && r1[0] <= '9') {
		r1 = decimalToBinary(stoi(r1), 5); // numeric register to binary
	}
	else {
		r1 = registerToBinary(r1, 5); // named register to binary
	}

	line = line.substr(endIndex + 1, line.length()); // drop what was already parsed

	startIndex = line.find('$'); // find the '$'
	endIndex = line.find(','); // find the ','
	r2 = line.substr(startIndex + 1, endIndex - 2);
	if (r2[0] >= '0' && r2[0] <= '9') {
		r2 = decimalToBinary(stoi(r2), 5); // numeric register to binary
	}
	else {
		r2 = registerToBinary(r2, 5); // named register to binary
	}

	line = line.substr(endIndex + 1, line.length()); // drop what was already parsed

	startIndex = line.find(' '); // find the ' '
	label = line.substr(startIndex + 1, line.length());
	string labelAddress = decimalToBinary((labels[label] - 1) - lineNumber, 16); // label offset as 16 bits

	vector<string> fields = { r1, r2, labelAddress }; // register and label bits
	return fields;
}

vector<string> RRR(string line) { // needs checking
	string r1, r2, r3;

	size_t startIndex = line.find('$'); // find the '$'
	size_t endIndex = line.find(','); // find the ','
	r1 = line.substr(startIndex + 1, endIndex - 1);
	if (r1[0] >= '0' && r1[0] <= '9') {
		r1 = decimalToBinary(stoi(r1), 5); // numeric register to binary
	}
	else {
		r1 = registerToBinary(r1, 5); // named register to binary
	}

	line = line.substr(endIndex + 1, line.length()); // drop what was already parsed

	startIndex = line.find('$'); // find the '$'
	endIndex = line.find(','); // find the ','
	r2 = line.substr(startIndex + 1, endIndex - 2);
	if (r2[0] >= '0' && r2[0] <= '9') {
		r2 = decimalToBinary(stoi(r2), 5); // numeric register to binary
	}
	else {
		r2 = registerToBinary(r2, 5); // named register to binary
	}

	line = line.substr(endIndex + 1, line.length()); // drop what was already parsed

	startIndex = line.find('$'); // find the '$'
	endIndex = line.find(','); // find the ','
	r3 = line.substr(startIndex + 1, endIndex - 2);
	if (r3[0] >= '0' && r3[0] <= '9') {
		r3 = decimalToBinary(stoi(r3), 5); // numeric register to binary
	}
	else {
		r3 = registerToBinary(r3, 5); // named register to binary
	}

	vector<string> fields = { r1, r2, r3 }; // register bits
	return fields;
}

vector<string> RRI(string line, bool isRfamily) {
	string r1, r2, immediate;

	size_t startIndex = line.find('$'); // find the '$'
	size_t endIndex = line.find(','); // find the ','
	r1 = line.substr(startIndex + 1, endIndex - 1);
	if (r1[0] >= '0' && r1[0] <= '9') {
		r1 = decimalToBinary(stoi(r1), 5); // numeric register to binary
	}
	else {
		r1 = registerToBinary(r1, 5); // named register to binary
	}

	line = line.substr(endIndex + 1, line.length()); // drop what was already parsed

	startIndex = line.find('$'); // find the '$'
	endIndex = line.find(','); // find the ','
	r2 = line.substr(startIndex + 1, endIndex - 2);
	if (r2[0] >= '0' && r2[0] <= '9') {
		r2 = decimalToBinary(stoi(r2), 5); // numeric register to binary
	}
	else {
		r2 = registerToBinary(r2, 5); // named register to binary
	}

	line = line.substr(endIndex + 1, line.length()); // drop what was already parsed

	startIndex = line.find(' '); // find the ' '
	immediate = line.substr(startIndex + 1, line.length());

	if (isRfamily) immediate = decimalToBinary(stoi(immediate), 5); // decimal immediate to binary
	else immediate = decimalToBinary(stoi(immediate), 16); // decimal immediate to binary

	vector<string> fields = { r1, r2, immediate }; // register and immediate bits
	return fields;
}

vector<string> R(string line) {
	string r;

	size_t startIndex = line.find('$'); // find the '$'
	size_t endIndex = line.find(','); // find the ','
	r = line.substr(startIndex + 1, endIndex - 1);
	if (r[0] >= '0' && r[0] <= '9') {
		r = decimalToBinary(stoi(r), 5); // numeric register to binary
	}
	else {
		r = registerToBinary(r, 5); // named register to binary
	}

	vector<string> fields = { r }; // register bits
	return fields;
}

vector<string> RR(string line) {
	string r1, r2;

	size_t startIndex = line.find('$'); // find the '$'
	size_t endIndex = line.find(','); // find the ','
	r1 = line.substr(startIndex + 1, endIndex - 1);
	if (r1[0] >= '0' && r1[0] <= '9') {
		r1 = decimalToBinary(stoi(r1), 5); // numeric register to binary
	}
	else {
		r1 = registerToBinary(r1, 5); // named register to binary
	}

	line = line.substr(endIndex + 1, line.length()); // drop what was already parsed

	startIndex = line.find('$'); // find the '$'
	endIndex = line.find(','); // find the ','
	r2 = line.substr(startIndex + 1, endIndex - 2);
	if (r2[0] >= '0' && r2[0] <= '9') {
		r2 = decimalToBinary(stoi(r2), 5); // numeric register to binary
	}
	else {
		r2 = registerToBinary(r2, 5); // named register to binary
	}

	vector<string> fields = { r1, r2 }; // register bits
	return fields;
}

vector<string> RI(string line) {
	string r, immediate;

	size_t startIndex = line.find('$'); // find the '$'
	size_t endIndex = line.find(','); // find the ','
	r = line.substr(startIndex + 1, endIndex - 1);
	if (r[0] >= '0' && r[0] <= '9') {
		r = decimalToBinary(stoi(r), 5); // numeric register to binary
	}
	else {
		r = registerToBinary(r, 5); // named register to binary
	}

	line = line.substr(endIndex + 1, line.length()); // drop what was already parsed

	startIndex = line.find(' '); // find the ' '
	immediate = line.substr(startIndex + 1, line.length());
	immediate = decimalToBinary(stoi(immediate), 16); // decimal immediate to binary

	vector<string> fields = { r, immediate }; // register and immediate bits
	return fields;
}

vector<string> I(string line) {
	vector<string> fields = { decimalToBinary(stoi(line), 26) }; // immediate bits
	return fields;
}

vector<string> RMI(string line) { // used by lw and sw
	string r1, r2, offset;

	size_t startIndex = line.find('$'); // find the '$'
	size_t endIndex = line.find(','); // find the ','
	r1 = line.substr(startIndex + 1, endIndex - 1);
	if (r1[0] >= '0' && r1[0] <= '9') {
		r1 = decimalToBinary(stoi(r1), 5); // numeric register to binary
	}
	else {
		r1 = registerToBinary(r1, 5); // named register to binary
	}

	line = line.substr(endIndex + 1, line.length()); // drop what was already parsed

	// remove all spaces
	line.erase(remove(line.begin(), line.end(), ' '), line.end());
	
	endIndex = line.find('(');
	offset = line.substr(0, endIndex);

	offset = decimalToBinary(stoi(offset), 16); // decimal offset to binary

	size_t registerStart = line.find('(') + 1; // find the '('
	size_t registerEnd = line.find(')'); // find the ')'
	r2 = line.substr(registerStart, registerEnd - registerStart); // register inside the parentheses
	r2 = r2.erase(0, 1); // drop the '$'
	if (r2[0] >= '0' && r2[0] <= '9') {
		r2 = decimalToBinary(stoi(r2), 5); // numeric register to binary
	}
	else {
		r2 = registerToBinary(r2, 5); // named register to binary
	}

	vector<string> fields = { r1, r2, offset }; // register and immediate bits
	return fields;
}

vector<string> L(string line, unordered_map<string, int> labels, int lineNumber) {
	string label;
	
	label = line.substr(0, line.length()); // the label

	// OR-ing with the base address does not work on strings
	string labelAddress = decimalToBinary(labels[label] - 1, 26); // label address as 26 bits
	labelAddress[5] = '1'; // set the bit for the 0x00400000 base address

	vector<string> fields = { labelAddress }; // label bits
	return fields;
}
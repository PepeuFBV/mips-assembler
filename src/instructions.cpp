#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include "instructions.h"
#include "registers.h"
#include "converter.h"

using namespace std;

unordered_map<string, InstructionFn> createInstructionMap(void) {

	unordered_map<string, InstructionFn> func;
	
	func["sll"] = sll;
	func["srl"] = srl;
	func["jr"] = jr;
	func["mfhi"] = mfhi;
	func["mflo"] = mflo;
	func["mult"] = mult;
	func["multu"] = multu;
	func["div"] = divF; // F suffix: `div` clashes with std::div, `and` and `or` are reserved words
	func["divu"] = divu;
	func["add"] = add;
	func["addu"] = addu;
	func["sub"] = sub;
	func["subu"] = subu;
	func["and"] = andF;
	func["or"] = orF;
	func["slt"] = slt;
	func["sltu"] = sltu;
	func["mul"] = mul;

	func["addi"] = addi;
	func["addiu"] = addiu;
	func["slti"] = slti;
	func["sltiu"] = sltiu;
	func["andi"] = andi;
	func["ori"] = ori;
	func["lui"] = lui;
	func["lw"] = lw;
	func["sw"] = sw;

	return func;
}

unordered_map<string, LabelInstructionFn> createBranchJumpMap(void) {

	unordered_map<string, LabelInstructionFn> labelFunc;
	
	labelFunc["beq"] = beq;
	labelFunc["bne"] = bne;

	labelFunc["j"] = j;
	labelFunc["jal"] = jal;

	return labelFunc;
}

string sll(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	vector<string> fields = RRI(currentLine, true);
	string result = opcode + decimalToBinary(0,5) + fields[1] + fields[0] + fields[2] + decimalToBinary(0,6);
	return result;
}

string srl(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	vector<string> fields = RRI(currentLine, true);
	string result = opcode + decimalToBinary(0, 5) + fields[1] + fields[0] + fields[2] + decimalToBinary(2, 6);
	return result;
}

string jr(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(8, 6);
	string shamt = decimalToBinary(0, 5);
	string rt = decimalToBinary(0, 5);
	string rd = decimalToBinary(0, 5);
	vector<string> fields = R(currentLine);
	string result = opcode + fields[0] + rt + rd + shamt + function;
	return result;
}

string mfhi(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(16, 6);
	string shamt = decimalToBinary(0, 5);
	string rs = decimalToBinary(0, 5);
	string rt = decimalToBinary(0, 5);
	vector<string> fields = R(currentLine);
	string result = opcode + rs + rt + fields[0] + shamt + function;
	return result;
}

string mflo(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(18, 6);
	string shamt = decimalToBinary(0, 5);
	string rs = decimalToBinary(0, 5);
	string rt = decimalToBinary(0, 5);
	vector<string> fields = R(currentLine);
	string result = opcode + rs + rt + fields[0] + shamt + function;
	return result;
}

string mult(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(24, 6);
	string shamt = decimalToBinary(0, 5);
	string rd = decimalToBinary(0, 5);
	vector<string> fields = RR(currentLine);
	string result = opcode + fields[0] + fields[1] + rd + shamt + function;
	return result;
}

string multu(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(25, 6);
	string shamt = decimalToBinary(0, 5);
	string rd = decimalToBinary(0, 5);
	vector<string> fields = RR(currentLine);
	string result = opcode + fields[0] + fields[1] + rd + shamt + function;
	return result;
}

string divF(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(26, 6);
	string shamt = decimalToBinary(0, 5);
	string rd = decimalToBinary(0, 5);
	vector<string> fields = RR(currentLine);
	string result = opcode + fields[0] + fields[1] + rd + shamt + function;
	return result;
}

string divu(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(27, 6);
	string shamt = decimalToBinary(0, 5);
	string rd = decimalToBinary(0, 5);
	vector<string> fields = RR(currentLine);
	string result = opcode + fields[0] + fields[1] + rd + shamt + function;
	return result;
}

string add(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(32, 6);
	string shamt = decimalToBinary(0, 5);
	vector<string> fields = RRR(currentLine);
	string result = opcode + fields[1] + fields[2] + fields[0] + shamt + function;
	return result;
}

string addu(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(33, 6);
	string shamt = decimalToBinary(0, 5);
	vector<string> fields = RRR(currentLine);
	string result = opcode + fields[1] + fields[2] + fields[0] + shamt + function;

	return result;
}

string sub(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(34, 6);
	string shamt = decimalToBinary(0, 5);
	vector<string> fields = RRR(currentLine);
	string result = opcode + fields[1] + fields[2] + fields[0] + shamt + function;

	return result;
}

string subu(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(35, 6);
	string shamt = decimalToBinary(0, 5);
	vector<string> fields = RRR(currentLine);
	string result = opcode + fields[1] + fields[2] + fields[0] + shamt + function;
	return result;
}

string andF(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(36, 6);
	string shamt = decimalToBinary(0, 5);
	vector<string> fields = RRR(currentLine);
	string result = opcode + fields[1] + fields[2] + fields[0] + shamt + function;
	return result;
}

string orF(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(37, 6);
	string shamt = decimalToBinary(0, 5);
	vector<string> fields = RRR(currentLine);
	string result = opcode + fields[1] + fields[2] + fields[0] + shamt + function;
	return result;
}

string slt(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(42, 6);
	string shamt = decimalToBinary(0, 5);
	vector<string> fields = RRR(currentLine);
	string result = opcode + fields[1] + fields[2] + fields[0] + shamt + function;
	return result;
}

string sltu(string currentLine) {
	string opcode = decimalToBinary(0, 6);
	string function = decimalToBinary(43, 6);
	string shamt = decimalToBinary(0, 5);
	vector<string> fields = RRR(currentLine);
	string result = opcode + fields[1] + fields[2] + fields[0] + shamt + function;
	return result;
}

string mul(string currentLine) {
	string opcode = decimalToBinary(28, 6);
	string function = decimalToBinary(2, 6);
	string shamt = decimalToBinary(0, 5);
	vector<string> fields = RRR(currentLine);
	string result = opcode + fields[1] + fields[2] + fields[0] + shamt + function;
	return result;
}

string beq(string line, unordered_map<string, int> labels, int instructionIndex) {
	string opcode = decimalToBinary(4, 6);
	vector<string> fields = RRL(line, labels, instructionIndex);
	string result = opcode + fields[0] + fields[1] + fields[2];
	return result;
}

string bne(string line, unordered_map<string, int> labels, int instructionIndex) {
	string opcode = decimalToBinary(5, 6);
	vector<string> fields = RRL(line, labels, instructionIndex);
	string result = opcode + fields[0] + fields[1] + fields[2];
	return result;
}

string addi(string line) {
	string opcode = decimalToBinary(8, 6);
	vector<string> fields = RRI(line, false);
	string result = opcode + fields[1] + fields[0] + fields[2];
	return result;
}

string addiu(string line) {
	string opcode = decimalToBinary(9, 6);
	vector<string> fields = RRI(line, false);
	string result = opcode + fields[1] + fields[0] + fields[2];
	return result;
}

string slti(string line) {
	string opcode = decimalToBinary(10, 6);
	vector<string> fields = RRI(line, false);
	string result = opcode + fields[1] + fields[0] + fields[2];
	return result;
}

string sltiu(string line) {
	string opcode = decimalToBinary(11, 6);
	vector<string> fields = RRI(line, false);
	string result = opcode + fields[1] + fields[0] + fields[2];
	return result;
}

string andi(string line) {
	string opcode = decimalToBinary(12, 6);
	vector<string> fields = RRI(line, false, true);
	string result = opcode + fields[1] + fields[0] + fields[2];
	return result;
}

string ori(string line) {
	string opcode = decimalToBinary(13, 6);
	vector<string> fields = RRI(line, false, true);
	string result = opcode + fields[1] + fields[0] + fields[2];
	return result;
}

string lui(string line) {
	string opcode = decimalToBinary(15, 6);
	vector<string> fields = RI(line);
	string result = opcode + decimalToBinary(0, 5) + fields[0] + fields[1];
	return result;
}

string lw(string line) {
	string opcode = decimalToBinary(35, 6);
	vector<string> fields = RMI(line);
	string result = opcode + fields[1] + fields[0] + fields[2];
	return result;
}

string sw(string line) {
	string opcode = decimalToBinary(43, 6);
	vector<string> fields = RMI(line);
	string result = opcode + fields[1] + fields[0] + fields[2];
	return result;
}

string j(string line, unordered_map<string, int> labels, int instructionIndex) {
	string opcode = decimalToBinary(2, 6);
	vector<string> fields = L(line, labels, instructionIndex);
	string result = opcode + fields[0];
	return result;
}

string jal(string line, unordered_map<string, int> labels, int instructionIndex) {
	string opcode = decimalToBinary(3, 6);
	vector<string> fields = L(line, labels, instructionIndex);
	string result = opcode + fields[0];
	return result;
}
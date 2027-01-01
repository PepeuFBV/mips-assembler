#pragma once

#include <string>
#include <unordered_map>

using namespace std;

typedef string(*InstructionFn)(string);
typedef string(*LabelInstructionFn)(string, unordered_map<string, int>, int);

unordered_map<string, InstructionFn> createInstructionMap(void);
unordered_map<string, LabelInstructionFn> createBranchJumpMap(void);

string sll(string currentLine);
string srl(string currentLine);
string jr(string currentLine);
string mfhi(string currentLine);
string mflo(string currentLine);
string mult(string currentLine);
string multu(string currentLine);
string divF(string currentLine);
string divu(string currentLine);
string add(string currentLine);
string addu(string currentLine);
string sub(string currentLine);
string subu(string currentLine);
string andF(string currentLine);
string orF(string currentLine);
string slt(string currentLine);
string sltu(string currentLine);
string mul(string currentLine);

string beq(string currentLine, unordered_map<string, int> labels, int instructionIndex);
string bne(string currentLine, unordered_map<string, int> labels, int instructionIndex);
string addi(string currentLine);
string addiu(string currentLine);
string slti(string currentLine);
string sltiu(string currentLine);
string andi(string currentLine);
string ori(string currentLine);
string lui(string currentLine);
string lw(string currentLine);
string sw(string currentLine);

string j(string currentLine, unordered_map<string, int> labels, int instructionIndex);
string jal(string currentLine, unordered_map<string, int> labels, int instructionIndex);
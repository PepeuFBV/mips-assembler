#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include "instructions.h"
#include "commands.h"

using namespace std;

string assembleInstruction(string operands, string mnemonic, unordered_map<string, int> labels, int lineNumber) {
    unordered_map<string, InstructionFn> func = createInstructionMap();
    auto instruction = func.find(mnemonic);
    if (instruction != func.end()) return instruction->second(operands);

    unordered_map<string, LabelInstructionFn> labelFunc = createBranchJumpMap();
    auto branchOrJump = labelFunc.find(mnemonic);
    if (branchOrJump != labelFunc.end()) return branchOrJump->second(operands, labels, lineNumber);

    throw invalid_argument("unknown instruction '" + mnemonic + "'");
}

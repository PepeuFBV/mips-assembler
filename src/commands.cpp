#include <iostream>
#include <string>
#include <unordered_map>
#include "instructions.h"
#include "commands.h"

using namespace std;

string assembleInstruction(string operands, string mnemonic, unordered_map<string, int> labels, int lineNumber) {
    string binary; bool usesLabel;

    if (mnemonic.compare("beq") == 0 || mnemonic.compare("bne") == 0 || mnemonic.compare("j") == 0 || mnemonic.compare("jal") == 0) {
        usesLabel = true;
    }
    else {
        usesLabel = false;
    }

    unordered_map<string, InstructionFn> func = createInstructionMap();
    unordered_map<string, LabelInstructionFn> labelFunc = createBranchJumpMap();
    if (!usesLabel) binary = func[mnemonic](operands);
    else binary = labelFunc[mnemonic](operands, labels, lineNumber);

    return binary;
}
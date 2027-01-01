#include <iostream>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "commands.h"
#include "converter.h"

using namespace std;

struct Instruction {
    int line;
    string text;
};

bool isValidLabel(const string& label) {
    const string first = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_.";
    return !label.empty() && first.find(label[0]) != string::npos && label.find_first_not_of(first + "0123456789$") == string::npos;
}

int main() {

    string operation;
    cout << "Enter the project name: ";
    string projectName;
    cin >> projectName;
    ifstream file(projectName + ".asm");
    if (!file.is_open()) {
        cerr << "Error: could not open file\n";
        return 1;
    }

    string source; // CR and CRLF line endings become LF
    char character;
    while (file.get(character)) {
        if (character == '\r') {
            if (file.peek() == '\n') continue;
            character = '\n';
        }
        source += character;
    }
    if (file.bad()) {
        cerr << "Error: could not read file\n";
        return 1;
    }

    istringstream lines(source);
    string currentLine;
    unordered_map<string, int> labels; // maps each label to its instruction index
    vector<Instruction> instructions;
    int lineNumber = 0;

    ostringstream bin, hex; // written to disk only if every line assembles
    hex << "v2.0 raw" << '\n';

    try {
        while (getline(lines, currentLine)) { // first pass: strip comments and blanks, collect labels
            lineNumber++;
            if (lineNumber == 1 && currentLine.rfind("\xEF\xBB\xBF", 0) == 0) currentLine.erase(0, 3); // UTF-8 BOM

            string text = trim(currentLine.substr(0, currentLine.find('#')));
            size_t colon;
            while ((colon = text.find(':')) != string::npos) {
                string label = trim(text.substr(0, colon));
                if (!isValidLabel(label)) throw invalid_argument("invalid label '" + label + "'");
                if (!labels.emplace(label, static_cast<int>(instructions.size())).second) throw invalid_argument("duplicate label '" + label + "'");
                text = trim(text.substr(colon + 1));
            }

            if (!text.empty()) instructions.push_back({ lineNumber, text });
        }

        for (size_t i = 0; i < instructions.size(); i++) { // second pass: assemble each instruction
            lineNumber = instructions[i].line;
            const string& text = instructions[i].text;

            size_t separator = text.find_first_of(" \t\f\v\r"); // "mnemonic operand, operand, ..."
            string mnemonic = text.substr(0, separator);
            string operands = separator == string::npos ? "" : trim(text.substr(separator));

            string binary = assembleInstruction(operands, mnemonic, labels, static_cast<int>(i));

            bin << binary << '\n';
            hex << binaryToHex(binary);
            if ((i + 1) % 4 == 0) hex << endl; // four instructions per line in the hex file
            else hex << " ";
        }
    }
    catch (const invalid_argument& error) {
        cerr << "Error: " << error.what() << " on line " << lineNumber << '\n';
        return 1;
    }

    ofstream binFile(projectName + ".bin"), hexFile(projectName + ".hex");
    binFile << bin.str();
    hexFile << hex.str();
    binFile.close();
    hexFile.close();
    if (!binFile || !hexFile) {
        cerr << "Error: could not write output files\n";
        return 1;
    }

    cout << "Files " << projectName << ".bin and " << projectName << ".hex created successfully!\n";
    return 0;
}
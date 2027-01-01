#include <array>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include "converter.h"
#include "instructions.h"
#include "registers.h"

using namespace std;

struct Instruction {
    int line;
    string text;
};

bool isValidLabel(string_view label) {
    return !label.empty() && !isNumericTarget(label) && label.find_first_of(WHITESPACE) == string_view::npos && label.find(',') == string_view::npos;
}

int main() {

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
    LabelMap labels; // maps each label to its instruction index
    vector<Instruction> instructions;
    int lineNumber = 0;

    ostringstream bin; // written to disk only if every line assembles
    ostringstream hex;
    hex << "v2.0 raw" << '\n';

    try {
        while (getline(lines, currentLine)) { // first pass: strip comments and blanks, collect labels
            lineNumber++;
            if (lineNumber == 1 && currentLine.rfind("\xEF\xBB\xBF", 0) == 0) currentLine.erase(0, 3); // UTF-8 BOM

            string_view line = currentLine;
            string_view text = trim(line.substr(0, line.find('#')));
            size_t colon;
            while ((colon = text.find(':')) != string_view::npos) {
                string_view label = trim(text.substr(0, colon));
                if (!isValidLabel(label)) throw invalid_argument("invalid label '" + string(label) + "'");
                if (!labels.emplace(label, static_cast<int>(instructions.size())).second) throw invalid_argument("duplicate label '" + string(label) + "'");
                text = trim(text.substr(colon + 1));
            }

            if (!text.empty()) instructions.push_back({ lineNumber, string(text) });
        }

        for (size_t i = 0; i < instructions.size(); i++) { // second pass: assemble each instruction
            lineNumber = instructions[i].line;
            string_view text = instructions[i].text;

            size_t separator = text.find_first_of(WHITESPACE); // "mnemonic operand, operand, ..."
            string_view mnemonic = text.substr(0, separator);
            string_view operands = separator == string_view::npos ? string_view() : trim(text.substr(separator));

            uint32_t word = assembleInstruction(operands, mnemonic, labels, static_cast<int>(i));

            array<char, 32> binary = toBinary(word);
            array<char, 8> hexadecimal = toHex(word);
            bin << string_view(binary.data(), binary.size()) << '\n';
            hex << string_view(hexadecimal.data(), hexadecimal.size());
            if ((i + 1) % 4 == 0) hex << endl; // four instructions per line in the hex file
            else hex << " ";
        }
    }
    catch (const invalid_argument& error) {
        cerr << "Error: " << error.what() << " on line " << lineNumber << '\n';
        return 1;
    }

    ofstream binFile(projectName + ".bin");
    ofstream hexFile(projectName + ".hex");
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
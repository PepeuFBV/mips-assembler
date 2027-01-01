#include <iostream>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "commands.h"
#include "converter.h"

using namespace std;

int main() {

    string operation;
    cout << "Enter the project name: ";
    string projectName;
    cin >> projectName;
    ifstream file(projectName + ".asm");
    if (!file.is_open() && !file.bad()) {
        cerr << "Error: could not open file\n";
        return 1;
    }

    string currentLine;
    unordered_map<string, int> labels; // maps each label to its line number
    int lineNumber = 0;

    while (getline(file, currentLine)) {
        lineNumber++;

        size_t index = currentLine.find(':');
        if (index != string::npos) {
            string label = currentLine.substr(0, index);
            labels[label] = lineNumber;
        }

    }

    file.close(); // first pass done: labels collected

    ostringstream bin, hex; // written to disk only if every line assembles
    hex << "v2.0 raw" << '\n';


    file.open(projectName + ".asm"); // second pass: assemble each line
    if (!file.is_open() && !file.bad()) {
        cerr << "Error: could not open file\n";
        return 1;
    }

    lineNumber = 0;
    while (getline(file, currentLine)) {

        size_t index = currentLine.find(':');
        if (index != string::npos) {
            currentLine = currentLine.erase(0, index+1);
        }
        

        while (currentLine.find('\t') != string::npos) {
			currentLine.erase(currentLine.find('\t'), 1);
		}
        while (currentLine[0] == ' ') {
            currentLine.erase(0, 1);
        }


        index = currentLine.find(' '); // the line is now "mnemonic reg1, reg2, ..."
        string mnemonic = currentLine.substr(0, index);
        string operands = currentLine.substr(index + 1, currentLine.length());
  
        
        string binary, hexadecimal;
        try {
            binary = assembleInstruction(operands, mnemonic, labels, lineNumber);
        }
        catch (const invalid_argument& error) {
            cerr << "Error: " << error.what() << " on line " << lineNumber + 1 << '\n';
            return 1;
        }
        hexadecimal = binaryToHex(binary);

        bin << binary << '\n';
        hex << hexadecimal;
        if ((lineNumber+1) % 4 == 0) hex << endl;// four instructions per line in the hex file
        else hex << " ";       
        
        lineNumber++;
    }

    ofstream(projectName + ".bin") << bin.str();
    ofstream(projectName + ".hex") << hex.str();

    cout << "Files " << projectName << ".bin and " << projectName << ".hex created successfully!\n";
    file.close();

    return 0;
}
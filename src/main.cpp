#include <iostream>
#include <unordered_map>
#include <fstream>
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
        cerr << "Error: could not open file\n"; // report the error
        return 1;
    }

    string currentLine;
    unordered_map<string, int> labels; // maps each label to its line number
    int lineNumber = 0;

    while (getline(file, currentLine)) { // read line by line
        lineNumber++;

        size_t position = currentLine.find(':'); // find the ':'
        if (position != string::npos) { // only lines with ':' have a label
            string label = currentLine.substr(0, position); // the label is everything before ':'
            labels[label] = lineNumber; // store the line number, later turned into an address
        }

    }

    file.close(); // first pass done: labels collected

    // create the output files
    ofstream bin(projectName + ".bin"); // binary text output, named after the project
    ofstream hex(projectName + ".hex"); // hexadecimal output, named after the project
    hex << "v2.0 raw" << '\n';


    file.open(projectName + ".asm"); // second pass: assemble each line
    if (!file.is_open() && !file.bad()) {
        cerr << "Error: could not open file\n"; // report the error
        return 1;
    }

    lineNumber = 0;
    while (getline(file, currentLine)) { // read line by line

        size_t position = currentLine.find(':'); // find the ':'
        if (position != string::npos) { // only lines with ':' have a label
            // remove the label from the line
            currentLine = currentLine.erase(0, position+1);
        }
        

        while (currentLine.find('\t') != string::npos) { // while the line has a tab
			currentLine.erase(currentLine.find('\t'), 1); // remove the tab
		}
        while (currentLine[0] == ' ') { // while the line starts with a space
            currentLine.erase(0, 1); // remove the leading space
        }


        position = currentLine.find(' '); // the line is now "mnemonic reg1, reg2, ..."
        string mnemonic = currentLine.substr(0, position); // the mnemonic
        string operands = currentLine.substr(position + 1, currentLine.length()); // everything after the mnemonic
  
        
        // encode the instruction
        string binary, hexadecimal;
        binary = assembleInstruction(operands, mnemonic, labels, lineNumber);
        hexadecimal = binaryToHex(binary);

        bin << binary << '\n';
        hex << hexadecimal;
        if ((lineNumber+1) % 4 == 0) hex << endl;// four instructions per line in the hex file
        else hex << " ";       
        
        lineNumber++;
    }

    cout << "Files " << projectName << ".bin and " << projectName << ".hex created successfully!\n";
    file.close();
    bin.close();
    hex.close();

    return 0;
}
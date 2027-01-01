#include <iostream>
#include <unordered_map>
#include <fstream>
#include <string>
#include "commands.h"
#include "converter.h"

using namespace std;

int main() {

    string operacao;
    cout << "Enter the project name: ";
    string nomeProjeto;
    cin >> nomeProjeto;
    ifstream file(nomeProjeto + ".asm");
    if (!file.is_open() && !file.bad()) {
        cerr << "Error: could not open file\n"; // report the error
        return 1;
    }

    string linhaAtual;
    unordered_map<string, int> labels; // maps each label to its line number
    int nLinha = 0;

    while (getline(file, linhaAtual)) { // read line by line
        nLinha++;

        size_t indice = linhaAtual.find(':'); // find the ':'
        if (indice != string::npos) { // only lines with ':' have a label
            string label = linhaAtual.substr(0, indice); // the label is everything before ':'
            labels[label] = nLinha; // store the line number, later turned into an address
        }

    }

    file.close(); // first pass done: labels collected

    // create the output files
    ofstream bin(nomeProjeto + ".bin"); // binary text output, named after the project
    ofstream hex(nomeProjeto + ".hex"); // hexadecimal output, named after the project
    hex << "v2.0 raw" << '\n';


    file.open(nomeProjeto + ".asm"); // second pass: assemble each line
    if (!file.is_open() && !file.bad()) {
        cerr << "Error: could not open file\n"; // report the error
        return 1;
    }

    nLinha = 0;
    while (getline(file, linhaAtual)) { // read line by line

        size_t indice = linhaAtual.find(':'); // find the ':'
        if (indice != string::npos) { // only lines with ':' have a label
            // remove the label from the line
            linhaAtual = linhaAtual.erase(0, indice+1);
        }
        

        while (linhaAtual.find('\t') != string::npos) { // while the line has a tab
			linhaAtual.erase(linhaAtual.find('\t'), 1); // remove the tab
		}
        while (linhaAtual[0] == ' ') { // while the line starts with a space
            linhaAtual.erase(0, 1); // remove the leading space
        }


        indice = linhaAtual.find(' '); // the line is now "mnemonic reg1, reg2, ..."
        string comando = linhaAtual.substr(0, indice); // the mnemonic
        string linhaSemComando = linhaAtual.substr(indice + 1, linhaAtual.length()); // everything after the mnemonic
  
        
        // encode the instruction
        string binario, hexadecimal;
        binario = comandoAtual(linhaSemComando, comando, labels, nLinha);
        hexadecimal = binarioParaHexadecimal(binario);

        bin << binario << '\n';
        hex << hexadecimal;
        if ((nLinha+1) % 4 == 0) hex << endl;// four instructions per line in the hex file
        else hex << " ";       
        
        nLinha++;
    }

    cout << "Files " << nomeProjeto << ".bin and " << nomeProjeto << ".hex created successfully!\n";
    file.close();
    bin.close();
    hex.close();

    return 0;
}
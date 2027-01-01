#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include "registers.h"
#include "converter.h"

using namespace std;

vector<string> RRL(string linha, unordered_map<string, int> labels, int nLinha) {
	string r1, r2, label;

	size_t indiceInicio = linha.find('$'); // find the '$'
	size_t indiceFim = linha.find(','); // find the ','
	r1 = linha.substr(indiceInicio + 1, indiceFim - 1);
	if (r1[0] >= '0' && r1[0] <= '9') {
		r1 = decimalParaBin(stoi(r1), 5); // numeric register to binary
	}
	else {
		r1 = registradorParaBin(r1, 5); // named register to binary
	}

	linha = linha.substr(indiceFim + 1, linha.length()); // drop what was already parsed

	indiceInicio = linha.find('$'); // find the '$'
	indiceFim = linha.find(','); // find the ','
	r2 = linha.substr(indiceInicio + 1, indiceFim - 2);
	if (r2[0] >= '0' && r2[0] <= '9') {
		r2 = decimalParaBin(stoi(r2), 5); // numeric register to binary
	}
	else {
		r2 = registradorParaBin(r2, 5); // named register to binary
	}

	linha = linha.substr(indiceFim + 1, linha.length()); // drop what was already parsed

	indiceInicio = linha.find(' '); // find the ' '
	label = linha.substr(indiceInicio + 1, linha.length());
	string enderecoLabel = decimalParaBin((labels[label] - 1) - nLinha, 16); // label offset as 16 bits

	vector<string> registradores = { r1, r2, enderecoLabel }; // register and label bits
	return registradores;
}

vector<string> RRR(string linha) { // needs checking
	string r1, r2, r3;

	size_t indiceInicio = linha.find('$'); // find the '$'
	size_t indiceFim = linha.find(','); // find the ','
	r1 = linha.substr(indiceInicio + 1, indiceFim - 1);
	if (r1[0] >= '0' && r1[0] <= '9') {
		r1 = decimalParaBin(stoi(r1), 5); // numeric register to binary
	}
	else {
		r1 = registradorParaBin(r1, 5); // named register to binary
	}

	linha = linha.substr(indiceFim + 1, linha.length()); // drop what was already parsed

	indiceInicio = linha.find('$'); // find the '$'
	indiceFim = linha.find(','); // find the ','
	r2 = linha.substr(indiceInicio + 1, indiceFim - 2);
	if (r2[0] >= '0' && r2[0] <= '9') {
		r2 = decimalParaBin(stoi(r2), 5); // numeric register to binary
	}
	else {
		r2 = registradorParaBin(r2, 5); // named register to binary
	}

	linha = linha.substr(indiceFim + 1, linha.length()); // drop what was already parsed

	indiceInicio = linha.find('$'); // find the '$'
	indiceFim = linha.find(','); // find the ','
	r3 = linha.substr(indiceInicio + 1, indiceFim - 2);
	if (r3[0] >= '0' && r3[0] <= '9') {
		r3 = decimalParaBin(stoi(r3), 5); // numeric register to binary
	}
	else {
		r3 = registradorParaBin(r3, 5); // named register to binary
	}

	vector<string> registradores = { r1, r2, r3 }; // register bits
	return registradores;
}

vector<string> RRI(string linha, bool isRfamily) {
	string r1, r2, imediato;

	size_t indiceInicio = linha.find('$'); // find the '$'
	size_t indiceFim = linha.find(','); // find the ','
	r1 = linha.substr(indiceInicio + 1, indiceFim - 1);
	if (r1[0] >= '0' && r1[0] <= '9') {
		r1 = decimalParaBin(stoi(r1), 5); // numeric register to binary
	}
	else {
		r1 = registradorParaBin(r1, 5); // named register to binary
	}

	linha = linha.substr(indiceFim + 1, linha.length()); // drop what was already parsed

	indiceInicio = linha.find('$'); // find the '$'
	indiceFim = linha.find(','); // find the ','
	r2 = linha.substr(indiceInicio + 1, indiceFim - 2);
	if (r2[0] >= '0' && r2[0] <= '9') {
		r2 = decimalParaBin(stoi(r2), 5); // numeric register to binary
	}
	else {
		r2 = registradorParaBin(r2, 5); // named register to binary
	}

	linha = linha.substr(indiceFim + 1, linha.length()); // drop what was already parsed

	indiceInicio = linha.find(' '); // find the ' '
	imediato = linha.substr(indiceInicio + 1, linha.length());

	if (isRfamily) imediato = decimalParaBin(stoi(imediato), 5); // decimal immediate to binary
	else imediato = decimalParaBin(stoi(imediato), 16); // decimal immediate to binary

	vector<string> registradores = { r1, r2, imediato }; // register and immediate bits
	return registradores;
}

vector<string> R(string linha) {
	string r;

	size_t indiceInicio = linha.find('$'); // find the '$'
	size_t indiceFim = linha.find(','); // find the ','
	r = linha.substr(indiceInicio + 1, indiceFim - 1);
	if (r[0] >= '0' && r[0] <= '9') {
		r = decimalParaBin(stoi(r), 5); // numeric register to binary
	}
	else {
		r = registradorParaBin(r, 5); // named register to binary
	}

	vector<string> registradores = { r }; // register bits
	return registradores;
}

vector<string> RR(string linha) {
	string r1, r2;

	size_t indiceInicio = linha.find('$'); // find the '$'
	size_t indiceFim = linha.find(','); // find the ','
	r1 = linha.substr(indiceInicio + 1, indiceFim - 1);
	if (r1[0] >= '0' && r1[0] <= '9') {
		r1 = decimalParaBin(stoi(r1), 5); // numeric register to binary
	}
	else {
		r1 = registradorParaBin(r1, 5); // named register to binary
	}

	linha = linha.substr(indiceFim + 1, linha.length()); // drop what was already parsed

	indiceInicio = linha.find('$'); // find the '$'
	indiceFim = linha.find(','); // find the ','
	r2 = linha.substr(indiceInicio + 1, indiceFim - 2);
	if (r2[0] >= '0' && r2[0] <= '9') {
		r2 = decimalParaBin(stoi(r2), 5); // numeric register to binary
	}
	else {
		r2 = registradorParaBin(r2, 5); // named register to binary
	}

	vector<string> registradores = { r1, r2 }; // register bits
	return registradores;
}

vector<string> RI(string linha) {
	string r, imediato;

	size_t indiceInicio = linha.find('$'); // find the '$'
	size_t indiceFim = linha.find(','); // find the ','
	r = linha.substr(indiceInicio + 1, indiceFim - 1);
	if (r[0] >= '0' && r[0] <= '9') {
		r = decimalParaBin(stoi(r), 5); // numeric register to binary
	}
	else {
		r = registradorParaBin(r, 5); // named register to binary
	}

	linha = linha.substr(indiceFim + 1, linha.length()); // drop what was already parsed

	indiceInicio = linha.find(' '); // find the ' '
	imediato = linha.substr(indiceInicio + 1, linha.length());
	imediato = decimalParaBin(stoi(imediato), 16); // decimal immediate to binary

	vector<string> registradores = { r, imediato }; // register and immediate bits
	return registradores;
}

vector<string> I(string linha) {
	vector<string> registradores = { decimalParaBin(stoi(linha), 26) }; // immediate bits
	return registradores;
}

vector<string> RMI(string linha) { // used by lw and sw
	string r1, r2, multiplier;

	size_t indiceInicio = linha.find('$'); // find the '$'
	size_t indiceFim = linha.find(','); // find the ','
	r1 = linha.substr(indiceInicio + 1, indiceFim - 1);
	if (r1[0] >= '0' && r1[0] <= '9') {
		r1 = decimalParaBin(stoi(r1), 5); // numeric register to binary
	}
	else {
		r1 = registradorParaBin(r1, 5); // named register to binary
	}

	linha = linha.substr(indiceFim + 1, linha.length()); // drop what was already parsed

	// remove all spaces
	linha.erase(remove(linha.begin(), linha.end(), ' '), linha.end());
	
	indiceFim = linha.find('(');
	multiplier = linha.substr(0, indiceFim);

	multiplier = decimalParaBin(stoi(multiplier), 16); // decimal offset to binary

	size_t inicioMultiplier = linha.find('(') + 1; // find the '('
	size_t fimMultiplier = linha.find(')'); // find the ')'
	r2 = linha.substr(inicioMultiplier, fimMultiplier - inicioMultiplier); // register inside the parentheses
	r2 = r2.erase(0, 1); // drop the '$'
	if (r2[0] >= '0' && r2[0] <= '9') {
		r2 = decimalParaBin(stoi(r2), 5); // numeric register to binary
	}
	else {
		r2 = registradorParaBin(r2, 5); // named register to binary
	}

	vector<string> registradores = { r1, r2, multiplier }; // register and immediate bits
	return registradores;
}

vector<string> L(string linha, unordered_map<string, int> labels, int nLinha) {
	string label;
	
	label = linha.substr(0, linha.length()); // the label

	// OR-ing with the base address does not work on strings
	string enderecoLabel = decimalParaBin(labels[label] - 1, 26); // label address as 26 bits
	enderecoLabel[5] = '1'; // set the bit for the 0x00400000 base address

	vector<string> registradores = { enderecoLabel }; // label bits
	return registradores;
}
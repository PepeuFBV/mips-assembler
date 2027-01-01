#include <iostream>
#include <string>
#include <map>
#include "converter.h"

using namespace std;

string decimalToBinary(int number, int bitWidth) {
	string binary;
	
	if (number >= 0) {
		while (number > 0) {
				binary = to_string(number % 2) + binary; 
				number /= 2;
		}
		while (binary.length() < bitWidth) {
			binary = "0" + binary;
		}
	}
	else { // negative number
		number = number * -1;
		while (number > 0) {
			if (number % 2 == 0) binary = "1" + binary;
			else binary = "0" + binary;
			number /= 2;
		}
		while (binary.length() < bitWidth) {
			binary = "1" + binary;
		}
	}
	
	return binary;
}

string registerToBinary(string reg, int bitWidth) {
	int regNumber;
	if (reg.compare("zero") == 0) {
		regNumber = 0;
	}
	else if (reg.compare("at") == 0) {
		regNumber = 1;
	}
	else if (reg[0] == 'v') {
		if (reg[1] == '0') {
			regNumber = 2;
		}
		else if (reg[1] == '1') {
			regNumber = 3;
		}
	}
	else if (reg[0] == 'a') {
		if (reg[1] == '0') {
			regNumber = 4;
		}
		else if (reg[1] == '1') {
			regNumber = 5;
		}
		else if (reg[1] == '2') {
			regNumber = 6;
		}
		else if (reg[1] == '3') {
			regNumber = 7;
		}
	}
	else if (reg[0] == 't') {
		if (reg[1] == '0') {
			regNumber = 8;
		}
		else if (reg[1] == '1') {
			regNumber = 9;
		}
		else if (reg[1] == '2') {
			regNumber = 10;
		}
		else if (reg[1] == '3') {
			regNumber = 11;
		}
		else if (reg[1] == '4') {
			regNumber = 12;
		}
		else if (reg[1] == '5') {
			regNumber = 13;
		}
		else if (reg[1] == '6') {
			regNumber = 14;
		}
		else if (reg[1] == '7') {
			regNumber = 15;
		}
		else if (reg[1] == '8') {
			regNumber = 24;
		}
		else if (reg[1] == '9') {
			regNumber = 25;
		}
	}
	else if (reg[0] == 's') {
		if (reg[1] == '0') {
			regNumber = 16;
		}
		else if (reg[1] == '1') {
			regNumber = 17;
		}
		else if (reg[1] == '2') {
			regNumber = 18;
		}
		else if (reg[1] == '3') {
			regNumber = 19;
		}
		else if (reg[1] == '4') {
			regNumber = 20;
		}
		else if (reg[1] == '5') {
			regNumber = 21;
		}
		else if (reg[1] == '6') {
			regNumber = 22;
		}
		else if (reg[1] == '7') {
			regNumber = 23;
		}
		else if (reg[1] == '8') {
			regNumber = 30;
		}
	}
	else if (reg[0] == 'k') {
		if (reg[1] == '0') {
			regNumber = 26;
		}
		else if (reg[1] == '1') {
			regNumber = 27;
		}
	}
	else if (reg.compare("gp") == 0) {
		regNumber = 28;
	}
	else if (reg.compare("sp") == 0) {
		regNumber = 29;
	}
	else if (reg.compare("fp") == 0) {
		regNumber = 30;
	}
	else if (reg.compare("ra") == 0) {
		regNumber = 31;
	}
	else {
		cerr << "Error: unknown register!\n";
		exit(0);
	}
	return decimalToBinary(regNumber,bitWidth);
}

string binaryToHex(string binary) { // 32 characters in, written left to right
	string hexadecimal, nibble;

	for (int k = 0; k < 31; k += 4) { // split into groups of 4 bits
		nibble = binary.substr(k, 4);

		map<string, char> hexMap = { // every possible nibble
		{"0000", '0'}, {"0001", '1'}, {"0010", '2'}, {"0011", '3'},
		{"0100", '4'}, {"0101", '5'}, {"0110", '6'}, {"0111", '7'},
		{"1000", '8'}, {"1001", '9'}, {"1010", 'a'}, {"1011", 'b'},
		{"1100", 'c'}, {"1101", 'd'}, {"1110", 'e'}, {"1111", 'f'}
		};

		char digit = hexMap[nibble];

		hexadecimal += digit;
	}

	while (hexadecimal.length() < 8) { // left-pad to 8 digits
		hexadecimal.insert(0, "0");
	}

	return hexadecimal;
}
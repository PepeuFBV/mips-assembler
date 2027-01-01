#pragma once

#include <string>

using namespace std;

string decimalToBinary(int number, int bitWidth);
const char WHITESPACE[] = " \t\r\n\f\v";

string trim(const string& text);
void checkRange(long long value, int min, int max);
int parseInRange(const string& text, int min, int max);
string registerToBinary(const string& operand, int bitWidth);
string binaryToHex(string binary);
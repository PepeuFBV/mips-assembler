#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

bool isNumericTarget(const string& target);
vector<string> RRL(string line, unordered_map<string, int> labels, int instructionIndex);
vector<string> RRR(string line);
vector<string> RRI(string line, bool isRfamily, bool isUnsigned = false);
vector<string> RI(string line);
vector<string> R(string line);
vector<string> RR(string line);
vector<string> I(string line);
vector<string> RMI(string line);
vector<string> L(string line, unordered_map<string, int> labels, int instructionIndex);
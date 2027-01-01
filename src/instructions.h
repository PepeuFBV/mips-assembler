#include <string>
#include <unordered_map>

using namespace std;

typedef string(*InstructionFn)(string);
typedef string(*LabelInstructionFn)(string, unordered_map<string, int>, int);

unordered_map<string, InstructionFn> createInstructionMap(void);
unordered_map<string, LabelInstructionFn> createBranchJumpMap(void);

string sll(string line);
string srl(string line);
string jr(string line);
string mfhi(string line);
string mflo(string line);
string mult(string line);
string multu(string line);
string divF(string line);
string divu(string line);
string add(string line);
string addu(string line);
string sub(string line);
string subu(string line);
string andF(string line);
string orF(string line);
string slt(string line);
string sltu(string line);
string mul(string line);

string beq(string line, unordered_map<string, int> labels, int lineNumber);
string bne(string line, unordered_map<string, int> labels, int lineNumber);
string addi(string line);
string addiu(string line);
string slti(string line);
string sltiu(string line);
string andi(string line);
string ori(string line);
string lui(string line);
string lw(string line);
string sw(string line);

string j(string line, unordered_map<string, int> labels, int lineNumber);
string jal(string line, unordered_map<string, int> labels, int lineNumber);
#include <stdexcept>
#include <string>
#include "instructions.h"
#include "converter.h"

using namespace std;

namespace {

// Operand syntax of each mnemonic, which also decides where each operand goes in the word
enum class Format { Shift, Rs, Rd, RsRt, RdRsRt, Signed, Unsigned, Upper, Memory, Branch, Jump };

struct Descriptor {
	string_view mnemonic;
	Format format;
	uint32_t opcode;
	uint32_t funct;
};

static const Descriptor INSTRUCTIONS[] = {
	{"sll", Format::Shift, 0, 0},
	{"srl", Format::Shift, 0, 2},
	{"jr", Format::Rs, 0, 8},
	{"mfhi", Format::Rd, 0, 16},
	{"mflo", Format::Rd, 0, 18},
	{"mult", Format::RsRt, 0, 24},
	{"multu", Format::RsRt, 0, 25},
	{"div", Format::RsRt, 0, 26},
	{"divu", Format::RsRt, 0, 27},
	{"add", Format::RdRsRt, 0, 32},
	{"addu", Format::RdRsRt, 0, 33},
	{"sub", Format::RdRsRt, 0, 34},
	{"subu", Format::RdRsRt, 0, 35},
	{"and", Format::RdRsRt, 0, 36},
	{"or", Format::RdRsRt, 0, 37},
	{"slt", Format::RdRsRt, 0, 42},
	{"sltu", Format::RdRsRt, 0, 43},
	{"mul", Format::RdRsRt, 28, 2},

	{"addi", Format::Signed, 8, 0},
	{"addiu", Format::Signed, 9, 0},
	{"slti", Format::Signed, 10, 0},
	{"sltiu", Format::Signed, 11, 0},
	{"andi", Format::Unsigned, 12, 0},
	{"ori", Format::Unsigned, 13, 0},
	{"lui", Format::Upper, 15, 0},
	{"lw", Format::Memory, 35, 0},
	{"sw", Format::Memory, 43, 0},

	{"beq", Format::Branch, 4, 0},
	{"bne", Format::Branch, 5, 0},

	{"j", Format::Jump, 2, 0},
	{"jal", Format::Jump, 3, 0}
};

uint32_t encodeR(uint32_t opcode, uint32_t rs, uint32_t rt, uint32_t rd, uint32_t shamt, uint32_t funct) {
	return opcode << 26 | rs << 21 | rt << 16 | rd << 11 | shamt << 6 | funct;
}

uint32_t encodeI(uint32_t opcode, uint32_t rs, uint32_t rt, int immediate) {
	return opcode << 26 | rs << 21 | rt << 16 | (static_cast<uint32_t>(immediate) & 0xFFFFu);
}

uint32_t encodeJ(uint32_t opcode, uint32_t address) {
	return opcode << 26 | (address & 0x03FFFFFFu);
}

// Operands are parsed one statement at a time, left to right, so the first invalid one is reported
uint32_t encode(const Descriptor& instruction, string_view line, const LabelMap& labels, int instructionIndex) {
	const uint32_t opcode = instruction.opcode;
	const uint32_t funct = instruction.funct;

	switch (instruction.format) {
	case Format::Shift: {
		Operands operands = splitOperands(line, 3);
		uint32_t rd = parseRegister(operands[0]);
		uint32_t rt = parseRegister(operands[1]);
		uint32_t shamt = static_cast<uint32_t>(parseInRange(operands[2], 0, 31));
		return encodeR(opcode, 0, rt, rd, shamt, funct);
	}
	case Format::Rs: {
		uint32_t rs = parseRegister(splitOperands(line, 1)[0]);
		return encodeR(opcode, rs, 0, 0, 0, funct);
	}
	case Format::Rd: {
		uint32_t rd = parseRegister(splitOperands(line, 1)[0]);
		return encodeR(opcode, 0, 0, rd, 0, funct);
	}
	case Format::RsRt: {
		Operands operands = splitOperands(line, 2);
		uint32_t rs = parseRegister(operands[0]);
		uint32_t rt = parseRegister(operands[1]);
		return encodeR(opcode, rs, rt, 0, 0, funct);
	}
	case Format::RdRsRt: {
		Operands operands = splitOperands(line, 3);
		uint32_t rd = parseRegister(operands[0]);
		uint32_t rs = parseRegister(operands[1]);
		uint32_t rt = parseRegister(operands[2]);
		return encodeR(opcode, rs, rt, rd, 0, funct);
	}
	case Format::Signed:
	case Format::Unsigned: {
		Operands operands = splitOperands(line, 3);
		uint32_t rt = parseRegister(operands[0]);
		uint32_t rs = parseRegister(operands[1]);
		bool isSigned = instruction.format == Format::Signed;
		int immediate = parseInRange(operands[2], isSigned ? -32768 : 0, isSigned ? 32767 : 65535);
		return encodeI(opcode, rs, rt, immediate);
	}
	case Format::Upper: {
		Operands operands = splitOperands(line, 2);
		uint32_t rt = parseRegister(operands[0]);
		return encodeI(opcode, 0, rt, parseInRange(operands[1], 0, 65535));
	}
	case Format::Memory: { // rt, offset(rs)
		Operands operands = splitOperands(line, 2);
		uint32_t rt = parseRegister(operands[0]);

		string_view memory = operands[1];
		size_t open = memory.find('(');
		if (open == string_view::npos || memory.back() != ')') throw invalid_argument("invalid memory operand '" + string(memory) + "'");

		int offset = parseInRange(trim(memory.substr(0, open)), -32768, 32767);
		uint32_t rs = parseRegister(memory.substr(open + 1, memory.size() - open - 2));
		return encodeI(opcode, rs, rt, offset);
	}
	case Format::Branch: {
		Operands operands = splitOperands(line, 3);
		uint32_t rs = parseRegister(operands[0]);
		uint32_t rt = parseRegister(operands[1]);

		int offset = 0;
		if (isNumericTarget(operands[2])) offset = parseInRange(operands[2], -32768, 32767);
		else {
			offset = labelIndex(operands[2], labels) - (instructionIndex + 1); // relative to PC + 4
			checkRange(offset, -32768, 32767);
		}
		return encodeI(opcode, rs, rt, offset);
	}
	case Format::Jump:
		break;
	}

	string_view target = splitOperands(line, 1)[0];
	if (isNumericTarget(target)) return encodeJ(opcode, static_cast<uint32_t>(parseInRange(target, 0, 67108863)));
	return encodeJ(opcode, static_cast<uint32_t>(labelIndex(target, labels)) | 1u << 20); // bit for the 0x00400000 base address
}

}

uint32_t assembleInstruction(string_view operands, string_view mnemonic, const LabelMap& labels, int instructionIndex) {
	for (const Descriptor& instruction : INSTRUCTIONS) {
		if (instruction.mnemonic == mnemonic) return encode(instruction, operands, labels, instructionIndex);
	}
	throw invalid_argument("unknown instruction '" + string(mnemonic) + "'");
}

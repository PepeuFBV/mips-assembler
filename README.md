# Assembler

An assembler for MIPS, written in C++. It reads a `.asm` file with labels, instructions and registers, and writes two files: `<name>.bin`, one 32-bit binary word per line, and `<name>.hex`, the same words in the `v2.0 raw` format that Logisim reads for memory contents.

It supports the 31 instructions listed [below](#instructions). [docs/SPEC.md](docs/SPEC.md) summarises what the assignment requires. This README describes what the program does today, including its [known limitations](#known-limitations).

## Build and test

Requires CMake 3.20+, a C++17 compiler and Python 3. The `.devcontainer/` folder provides a C++ development environment.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The test step runs `tests/run_tests.py` against the built binary. It assembles the [usage example](#usage), `src/sample.asm` and some extra cases, and compares the `.bin` and `.hex` files with the expected output. The extra cases cover negative immediates and offsets, the range limits, branches forward, backward and to the same line, and every register name and number, `$sp` included. The script also checks that out-of-range values and invalid registers exit with status 1 and print their error message. The binary is `build/mips-assembler` on Linux and `build\Release\mips-assembler.exe` with the Visual Studio generator.

Visual Studio can open this folder directly as a CMake project. A program started from Visual Studio runs in its build output folder, so copy the `.asm` file there or run the program from a terminal.

## Usage

Run the program from the folder that holds the source file. It asks for the project name, without the `.asm` extension, reads `<name>.asm` from the current folder, and writes `<name>.bin` and `<name>.hex` there.

For example, save this as `demo.asm`:

```asm
L1: add $t0, $s1, $s2
L2: addi $t1, $s3, 7
    beq $t0, $t1, L1
    j L2
```

Then run the binary from that folder:

```text
$ /path/to/mips-assembler/build/mips-assembler
Enter the project name: demo
Files demo.bin and demo.hex created successfully!
```

`demo.hex` contains:

```text
v2.0 raw
02324020 22690007 1109fffd 08100001
```

`demo.bin` contains:

```text
00000010001100100100000000100000
00100010011010010000000000000111
00010001000010011111111111111101
00001000000100000000000000000001
```

If `<name>.asm` does not exist, the program prints `Error: could not open file` and exits with status 1.

The output files are written only after every line has assembled. After an error or a crash, the program creates no files and leaves any from an earlier run unchanged.

## Loading the .hex file into Logisim

The `.hex` file uses the `v2.0 raw` format that Logisim reads for memory contents. Each instruction is one 32-bit word, so set the ROM or RAM component's data bit width to 32 and load the `.hex` file as its contents.

## Architecture

The source is in `src/`:

- `main.cpp` asks for the project name, runs both passes, and writes the `.bin` and `.hex` files.
- `commands.cpp` picks the function for each mnemonic. `beq`, `bne`, `j` and `jal` also receive the label table.
- `instructions.cpp` has one function per instruction that builds its 32-bit word from the fields.
- `registers.cpp` splits the operand text and converts each register and immediate to binary.
- `converter.cpp` converts decimal numbers and registers (`$name` or `$number`) to binary, and binary to hex.

The assembler works in two passes over the file:

1. **Pass 1** records every label, the text before a `:` on a line, with its line number.
2. **Pass 2** reads the file again. For each line it removes the label, tabs and leading spaces, splits the mnemonic from its operands, and builds the instruction word. The `.bin` and `.hex` files are written after the last line.

Both passes count every line, so each line must hold one instruction (optionally after a label).

## Supported syntax

- A label is a name followed by `:` at the start of a line, before its instruction: `L1: add $t0, $s1, $s2`. A label on a line of its own is not supported (see [known limitations](#known-limitations)).
- Separate operands with commas.
- Registers are written `$name` or `$number` (`$0` to `$31`). See the [registers](#registers) table.
- Immediates are decimal numbers, and negative values are written with a minus sign: `addi $t0, $t1, -1`. `lw` and `sw` take an offset and a base register: `lw $t0, 4($t1)`.
- Values must be in range. A value outside its range prints `Error: value out of range (MIN to MAX)!` and exits with status 1:
  - Shift amounts in `sll` and `srl`: 0 to 31.
  - Immediates of `addi`, `addiu`, `slti` and `sltiu`, and the offsets of `lw` and `sw`: -32768 to 32767.
  - Immediates of `andi`, `ori` and `lui`: 0 to 65535.
  - Branch offsets for `beq` and `bne`, in instructions: -32768 to 32767.
- A register that is neither `$0` to `$31` nor a register name prints `Error: invalid register '...'` and exits with status 1. For example, `$32`, `$s9` and `t1` without the `$` are all invalid.
- `beq`, `bne`, `j` and `jal` take a label name as their target.
- The program starts at address `0x00400000`. Instruction `n`, counting from 0, is at `0x00400000 + 4n`.
- Comments and assembler directives such as `.text` are not supported.

## Instructions

Field layouts follow the MIPS formats: R is op, rs, rt, rd, shamt, funct; I is op, rs, rt, immediate; J is op, address.

### R format

| Instruction | Syntax |
|---|---|
| `sll` | `sll rd, rt, shamt` |
| `srl` | `srl rd, rt, shamt` |
| `jr` | `jr rs` |
| `mfhi` | `mfhi rd` |
| `mflo` | `mflo rd` |
| `mult` | `mult rs, rt` |
| `multu` | `multu rs, rt` |
| `div` | `div rs, rt` |
| `divu` | `divu rs, rt` |
| `add` | `add rd, rs, rt` |
| `addu` | `addu rd, rs, rt` |
| `sub` | `sub rd, rs, rt` |
| `subu` | `subu rd, rs, rt` |
| `and` | `and rd, rs, rt` |
| `or` | `or rd, rs, rt` |
| `slt` | `slt rd, rs, rt` |
| `sltu` | `sltu rd, rs, rt` |
| `mul` | `mul rd, rs, rt` |

### I format

| Instruction | Syntax |
|---|---|
| `beq` | `beq rs, rt, label` |
| `bne` | `bne rs, rt, label` |
| `addi` | `addi rt, rs, imm` |
| `addiu` | `addiu rt, rs, imm` |
| `slti` | `slti rt, rs, imm` |
| `sltiu` | `sltiu rt, rs, imm` |
| `andi` | `andi rt, rs, imm` |
| `ori` | `ori rt, rs, imm` |
| `lui` | `lui rt, imm` |
| `lw` | `lw rt, offset(rs)` |
| `sw` | `sw rt, offset(rs)` |

### J format

| Instruction | Syntax |
|---|---|
| `j` | `j label` |
| `jal` | `jal label` |

## Registers

All 32 registers can be written by number (`$0` to `$31`) or by name.

| Number | Names |
|---|---|
| 0 | `$zero` |
| 1 | `$at` |
| 2-3 | `$v0`-`$v1` |
| 4-7 | `$a0`-`$a3` |
| 8-15 | `$t0`-`$t7` |
| 16-23 | `$s0`-`$s7` |
| 24-25 | `$t8`-`$t9` |
| 26-27 | `$k0`-`$k1` |
| 28 | `$gp` |
| 29 | `$sp` |
| 30 | `$fp` or `$s8` |
| 31 | `$ra` |

## Known limitations

These are current behaviours, confirmed by running the program. None is fixed yet.

- **Blank lines crash the program**, including a blank last line. It ends with a segmentation fault (status 139 on Linux).
- **`#` comments are not supported.** A line that starts with `#` crashes the program. A comment after a register operand, as in `jr $ra # return`, prints `Error: invalid register '$ra # return'` and exits with status 1. A comment after an immediate or offset is ignored, but after a label it is read as part of the name, so `j L1 # x` is encoded with the wrong target and no error.
- **Tabs after the mnemonic.** A tab directly after the mnemonic, as in `add<tab>$t0, $s1, $s2` or `jr<tab>$ra`, crashes the program. Other tabs are removed, so `add $t0,<tab>$s1,<tab>$s2` assembles like `add $t0, $s1, $s2`.
- **A label on a line of its own crashes the program**, as in `L1:` followed by an instruction on the next line.
- **Labels must start at column 0.** With leading spaces, as in `  L1: add $t0, $s1, $s2`, a jump to `L1` is encoded with the wrong target and no error.
- **The number of operands is not checked.** A missing operand is not reported: `add $t0, $t1` exits with status 0 and is encoded as `add $t0, $t1, $t1` (`01294020`), and `mult $t0` as `mult $t0, $t0` (`01080018`). An extra operand is ignored, so `jr $ra, $s9` is encoded as `jr $ra` (`03e00008`).
- **Numeric targets and undefined labels are not reported.** Branch and jump targets are always looked up as label names, so `beq $t0, $t1, 3`, `j 1000` and a misspelled label are all encoded with a wrong target and no error.
- **Hex immediates are read as 0.** `addi $t0, $t1, 0xFF` is encoded as `21280000` (immediate 0), with no error.
- **An unknown mnemonic crashes the program**, as in `foo $t0, $t1`.
- **Assembler directives crash the program**, as in `.text`.

# Assembler

An assembler for MIPS, written in C++. It reads a `.asm` file with labels, instructions and registers, and writes two files: `<name>.bin`, one 32-bit binary word per line, and `<name>.hex`, the same words in the `v2.0 raw` format that Logisim reads for memory contents.

It supports the 31 instructions listed [below](#instructions). [docs/SPEC.md](docs/SPEC.md) summarises what the assignment requires. This README describes what the program does today.

## Build and test

Requires CMake 3.24+, a C++17 compiler and Python 3. The `.devcontainer/` folder provides a C++ development environment.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

CI also passes `-DCMAKE_COMPILE_WARNING_AS_ERROR=ON`, so it fails on compiler warnings, which the commands above do not. CI builds and runs the tests on Ubuntu 24.04 and Windows only; macOS is not tested.

The test step runs `tests/run_tests.py` against the built binary. It assembles the [usage example](#usage), `src/sample.asm` and some extra cases, and compares the `.bin` and `.hex` files with the expected output. The extra cases cover negative immediates and offsets, the range limits, branches forward, backward and to the same line, every register name and number, `$sp` included, comments, blank lines, tabs, CRLF line endings, memory operands, numeric branch and jump targets, and a source with no instructions. The error cases check that invalid input exits with status 1, prints its error message with the line number and writes no output files. Further cases check that a source that cannot be read and an output that cannot be written are reported. The command-line cases check an argument with and without `.asm`, an uppercase `.ASM`, a path with spaces, a missing file and too many arguments. The prompt cases check a name with spaces, a name padded with spaces and a name ending in `.asm` or `.ASM`. The binary is `build/mips-assembler` on Linux and `build\Release\mips-assembler.exe` with the Visual Studio generator.

Visual Studio can open this folder directly as a CMake project. A program started from Visual Studio runs in its build output folder, so copy the `.asm` file there or run the program from a terminal.

## CI security

The CI workflow runs with a read-only token, and its actions are pinned to full commit IDs. Dependabot proposes updates to them weekly, no sooner than 7 days after a release. `main` changes only through pull requests that pass both CI jobs, and changes under `.github/` by anyone but the repository admin need the code owner's review.

## Usage

The program reads a `.asm` source file and writes `<name>.bin` and `<name>.hex` in the same folder as the source. It takes the file name from the command line or asks for it at a prompt.

### Command line

```text
mips-assembler <file>
```

`<file>` can include folders and spaces, and can end in `.asm` or not: `mips-assembler demo.asm` and `mips-assembler demo` read the same file. The extension is recognised in any letter case, and a name that has it is opened as typed. Passing more than one argument prints `Usage: mips-assembler [file[.asm]]` and exits with status 1.

For example, save this as `demo.asm`:

```asm
L1: add $t0, $s1, $s2
L2: addi $t1, $s3, 7
    beq $t0, $t1, L1
    j L2
```

Then run the binary with the file name:

```text
$ /path/to/mips-assembler/build/mips-assembler demo.asm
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

### Interactive mode

Run the binary with no arguments. It asks for the name, with or without the `.asm` extension:

```text
$ /path/to/mips-assembler/build/mips-assembler
Enter the project name: demo
Files demo.bin and demo.hex created successfully!
```

The name is read as a whole line, so it can contain folders and spaces. Spaces at its ends are removed.

If the source file does not exist, the program prints `Error: could not open file` and exits with status 1. If it opens but cannot be read, as a directory does on Linux, the program prints `Error: could not read file` and exits with status 1. An error in the source prints `Error: <message> on line N` and exits with status 1, where N counts every line of the file, blank and comment lines included.

The output files are written only after every line has assembled. After an assembly error, the program writes no files and leaves any from an earlier run unchanged. If an output file cannot be written, it prints `Error: could not write output files` and exits with status 1.

## Loading the .hex file into Logisim

The `.hex` file uses the `v2.0 raw` format that Logisim reads for memory contents. Each instruction is one 32-bit word, so:

1. Add a ROM or RAM component and set its data bit width to 32.
2. Set its address width so that it has at least one address per instruction.
3. Open the component's Contents and load the `.hex` file into it.

Logisim counts addresses in words from 0, so instruction `n` is at Logisim address `n`, not at `0x00400000 + 4n`.

## Architecture

The source is in `src/`:

- `main.cpp` takes the project name from the command line or asks for it, checks label names, runs both passes, and writes the `.bin` and `.hex` files.
- `instructions.cpp` has `assembleInstruction`, which finds the mnemonic in one table that gives each instruction's format, opcode and funct, or reports `unknown instruction`. It builds the 32-bit word from the operands by that format. Branches and jumps also use the label table and the instruction index.
- `registers.cpp` parses register operands (`$name` or `$number`), splits the operands and checks their count, and looks up labels.
- `converter.cpp` parses decimal numbers with range checks, trims whitespace, and converts a word to its binary and hex text.

The assembler works in two passes and stops at the first error:

1. **Pass 1** removes each `#` comment and the spaces around the rest of the line, and skips lines left empty. Each label, a name before a `:`, is recorded with the index of the instruction that follows it. The rest of the line is kept as an instruction, with its line number.
2. **Pass 2** goes through the kept instructions. It splits each one into its mnemonic and operands, and builds its word. The `.bin` and `.hex` files are written after the last instruction.

## Supported syntax

- Comments start with `#` and run to the end of the line: `jr $ra # return`.
- Blank lines, indentation, tabs and spaces around operands are ignored. LF, CRLF and CR line endings are accepted, as is a UTF-8 byte-order mark.
- A label is a name followed by `:`. It can stand on its own line, come before an instruction (`L1: add $t0, $s1, $s2`), or share a line with another label (`A: B:`). A name cannot be empty, contain spaces or commas, or start like a number (a digit, `+` or `-`). Names such as `loop-1` and `início` are valid. Each label is defined once.
- Separate operands with commas. Spaces around commas and inside `offset(base)` are optional.
- Registers are written `$name` or `$number` (`$0` to `$31`), in lower case. See the [registers](#registers) table.
- Immediates and offsets are decimal numbers, and negative values are written with a minus sign: `addi $t0, $t1, -1`. `lw` and `sw` take an offset and a base register: `lw $t0, 4($t1)`. Other number forms, such as `0xFF` or `10abc`, print `Error: invalid number '...'`.
- Values must be in range. A value outside its range prints `Error: value out of range (MIN to MAX)`:
  - Shift amounts in `sll` and `srl`: 0 to 31.
  - Immediates of `addi`, `addiu`, `slti` and `sltiu`, and the offsets of `lw` and `sw`: -32768 to 32767.
  - Immediates of `andi`, `ori` and `lui`: 0 to 65535.
  - Branch offsets for `beq` and `bne`, in instructions: -32768 to 32767.
  - Numeric jump targets of `j` and `jal`: 0 to 67108863.
- `beq`, `bne`, `j` and `jal` take a label name or a number. A number goes into the field as it is, so `beq $8, $9, 3` encodes 3 in its immediate field, as [docs/SPEC.md](docs/SPEC.md) describes.
- Each instruction must have the operands it takes. A wrong count prints `expected N operands, got M`.
- A register that is neither `$0` to `$31` nor a register name prints `Error: invalid register '...'`. For example, `$32`, `$s9`, `$T0` and `t1` without the `$` are all invalid.
- A label that is not defined, or is defined twice, prints `undefined label '...'` or `duplicate label '...'`. A label name that breaks the naming rules above prints `invalid label '...'`.
- Mnemonics and register names are case-sensitive: `ADD` is an unknown instruction.
- Unknown mnemonics, such as the pseudo-instruction `nop`, and assembler directives, such as `.text`, print `unknown instruction '...'`.
- The program starts at address `0x00400000`. Instruction `n`, counting from 0, is at `0x00400000 + 4n`.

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

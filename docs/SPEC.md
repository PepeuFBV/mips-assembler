# Assembler specification

This is an English summary of the assignment in [assignment_spec_pt.pdf](assignment_spec_pt.pdf) (Portuguese). It describes what the assembler must do, not what the program currently does: the assembler does not yet meet all of it. Where the PDF is wrong, this document says so in [Differences from the PDF](#differences-from-the-pdf).

## Input and output

- Input: a text file with MIPS assembly code, extension `.asm`, with no syntax errors.
- Only instructions are required. Assembler directives such as `.data` and `.text` are not.
- Binary output: the PDF shows it as an example listing, one instruction per line as 32 characters of `0` and `1`. This assembler also writes it (see `src/sample.bin`).
- Hex output: a text file with extension `.hex` in Logisim's `v2.0 raw` format.
  - The first line is the header `v2.0 raw`.
  - Each instruction is one zero-padded 8-digit hex word. Words are separated by single spaces.
  - Up to 4 words per line is suggested, not required.

Example input:

```
L1: add $t0, $s1, $s2
L2: addi $t1, $s3, 7
    beq $t0, $t1, L1
    j L2
```

Hex output for this input:

```
v2.0 raw
02324020 22690007 1109fffd 08100001
```

## Labels and addresses

- The program starts at address `0x00400000`. Instruction `n` (counting from 0) is at `0x00400000 + 4n`.
- Pass 1: find every label (a name followed by `:`) and record in a symbol table the address of the instruction it marks.
- Pass 2: translate each instruction, replacing label operands with their values.
- Conditional branches (`beq`, `bne`) use a relative offset: `(target - (branch address + 4)) / 4`, stored in the 16-bit immediate field (two's complement for negative values).
- Jumps (`j`, `jal`) are pseudo-direct: the 26-bit address field is `(target address / 4) & 0x03FFFFFF`.

The PDF does not give these formulas. They match its own binary example: `beq` gets offset -3 (`fffd`) and `j L2` gets address field `0x100001`.

## Registers

Registers are written by number, `$0` to `$31` (required), or by name (bonus). Names follow standard MIPS:

| Number | Name |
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
| 30 | `$fp` (also `$s8`) |
| 31 | `$ra` |

## Instructions

The assembler must handle 31 instructions: 18 in R format, 11 in I format and 2 in J format.

Field widths: R format is op (6), rs (5), rt (5), rd (5), shamt (5), funct (6). I format is op (6), rs (5), rt (5), immediate (16). J format is op (6), address (26).

The tables show field values for the example syntax. Register fields follow the registers in the operands. `op` and `funct` are fixed for each instruction.

The PDF's tables also show numeric operands for branches and jumps (`beq $8, $9, 3`, `bne $8, $9, 3`, `j 1000`, `jal 1000`). There the number goes directly into the immediate or address field.

### R format

| Instruction | Syntax | op | rs | rt | rd | shamt | funct |
|---|---|---|---|---|---|---|---|
| sll | `sll $8, $9, 3` | 0 | 0 | 9 | 8 | 3 | 0 |
| srl | `srl $8, $9, 3` | 0 | 0 | 9 | 8 | 3 | 2 |
| jr | `jr $8` | 0 | 8 | 0 | 0 | 0 | 8 |
| mfhi | `mfhi $8` | 0 | 0 | 0 | 8 | 0 | 16 |
| mflo | `mflo $8` | 0 | 0 | 0 | 8 | 0 | 18 |
| mult | `mult $9, $10` | 0 | 9 | 10 | 0 | 0 | 24 |
| multu | `multu $9, $10` | 0 | 9 | 10 | 0 | 0 | 25 |
| div | `div $9, $10` | 0 | 9 | 10 | 0 | 0 | 26 |
| divu | `divu $9, $10` | 0 | 9 | 10 | 0 | 0 | 27 |
| add | `add $8, $9, $10` | 0 | 9 | 10 | 8 | 0 | 32 |
| addu | `addu $8, $9, $10` | 0 | 9 | 10 | 8 | 0 | 33 |
| sub | `sub $8, $9, $10` | 0 | 9 | 10 | 8 | 0 | 34 |
| subu | `subu $8, $9, $10` | 0 | 9 | 10 | 8 | 0 | 35 |
| and | `and $8, $9, $10` | 0 | 9 | 10 | 8 | 0 | 36 |
| or | `or $8, $9, $10` | 0 | 9 | 10 | 8 | 0 | 37 |
| slt | `slt $8, $9, $10` | 0 | 9 | 10 | 8 | 0 | 42 |
| sltu | `sltu $8, $9, $10` | 0 | 9 | 10 | 8 | 0 | 43 |
| mul | `mul $8, $9, $10` | 28 | 9 | 10 | 8 | 0 | 2 |

The `sll` and `srl` rows are corrected from the PDF. See [Differences from the PDF](#differences-from-the-pdf).

### I format

| Instruction | Syntax | op | rs | rt | immediate |
|---|---|---|---|---|---|
| beq | `beq rs, rt, label` | 4 | first register | second register | relative offset |
| bne | `bne rs, rt, label` | 5 | first register | second register | relative offset |
| addi | `addi rt, rs, imm` | 8 | source | destination | value |
| addiu | `addiu rt, rs, imm` | 9 | source | destination | value |
| slti | `slti rt, rs, imm` | 10 | source | destination | value |
| sltiu | `sltiu rt, rs, imm` | 11 | source | destination | value |
| andi | `andi rt, rs, imm` | 12 | source | destination | value |
| ori | `ori rt, rs, imm` | 13 | source | destination | value |
| lui | `lui rt, imm` | 15 | 0 | destination | value |
| lw | `lw rt, imm(rs)` | 35 | base | destination | offset |
| sw | `sw rt, imm(rs)` | 43 | base | source | offset |

### J format

| Instruction | Syntax | op | address |
|---|---|---|---|
| j | `j label` | 2 | pseudo-direct target |
| jal | `jal label` | 3 | pseudo-direct target |

## Differences from the PDF

- Hex example: the PDF's hex output for its four-instruction example (`12a4020 8d100000 ad100000 8100001`) does not match its own binary listing and drops leading zeros. The correct words are `02324020 22690007 1109fffd 08100001`.
- `sll` and `srl`: the PDF gives `rs` = 9 and `rt` = 0 for `sll` and `rt` = 0 for `srl`. In MIPS, `rs` is 0 and `rt` is the source register. For `sll $8, $9, 3` the fields are rs = 0, rt = 9, rd = 8, shamt = 3, which encodes as `000940c0`.

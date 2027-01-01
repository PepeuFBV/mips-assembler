import pathlib
import subprocess
import sys
import tempfile

SRC = pathlib.Path(__file__).resolve().parent.parent / "src"

EXAMPLE_ASM = """\
L1: add $t0, $s1, $s2
L2: addi $t1, $s3, 7
    beq $t0, $t1, L1
    j L2
"""
EXAMPLE_WORDS = ["02324020", "22690007", "1109fffd", "08100001"]
EXAMPLE_BIN = "".join(f"{int(word, 16):032b}\n" for word in EXAMPLE_WORDS)
EXAMPLE_HEX = "v2.0 raw\n" + " ".join(EXAMPLE_WORDS) + "\n"


def case(name, source, words):
    expected_bin = "".join(f"{int(word, 16):032b}\n" for word in words)
    expected_hex = "v2.0 raw\n" + "".join(word + ("\n" if i % 4 == 3 else " ") for i, word in enumerate(words))
    return name, source, expected_bin, expected_hex


NEGATIVE_CASE = case("negative", """\
addi $t0, $t1, -1
addi $t0, $t1, -5
lw $t0, -4($t1)
sw $t0, -4($t1)
""", ["2128ffff", "2128fffb", "8d28fffc", "ad28fffc"])

LIMITS_CASE = case("limits", """\
addi $t0, $t1, -32768
addi $t0, $t1, 32767
addiu $t0, $t1, -32768
slti $t0, $t1, 32767
sltiu $t0, $t1, -32768
andi $t0, $t1, 0
andi $t0, $t1, 65535
ori $t0, $t1, 65535
lui $t0, 0
lui $t0, 65535
lw $t0, -32768($t1)
sw $t0, 32767($t1)
sll $t0, $t1, 0
sll $t0, $t1, 31
srl $t0, $t1, 31
""", ["21288000", "21287fff", "25288000", "29287fff", "2d288000", "31280000", "3128ffff", "3528ffff",
      "3c080000", "3c08ffff", "8d288000", "ad287fff", "00094000", "000947c0", "000947c2"])

BRANCH_CASE = case("branches", """\
B: add $t0, $s1, $s2
    beq $t0, $t1, F
S: beq $t0, $t1, S
    bne $t0, $t1, F
F: bne $t0, $t1, B
    beq $t0, $t1, N
N: add $t0, $s1, $s2
    bne $t0, $t1, N
""", ["02324020", "11090002", "1109ffff", "15090000", "1509fffb", "11090000", "02324020", "1509fffe"])


def far_branch(distance):
    return "beq $t0, $t1, F\n" + "add $t0, $s1, $s2\n" * distance + "F: add $t0, $s1, $s2\n"


FAR_BRANCH_CASE = case("far_branch", far_branch(32767) + "add $t0, $s1, $s2\n" * 3, ["11097fff"] + ["02324020"] * 32771)

REGISTER_NAMES = ("zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 "
                  "s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra").split()


def jr_word(number):
    return f"{(number << 21) | 8:08x}"


NAMED_REGISTERS_CASE = case("named_registers", "".join(f"jr ${name}\n" for name in REGISTER_NAMES) + "jr $s8\n",
                            [jr_word(number) for number in range(32)] + [jr_word(30)])

NUMERIC_REGISTERS_CASE = case("numeric_registers", "".join(f"jr ${number}\n" for number in range(32)),
                              [jr_word(number) for number in range(32)])

SP_CASE = case("sp_operands", """\
add $sp, $sp, $sp
addi $sp, $sp, -4
lw $sp, 4($sp)
sw $sp, -4($sp)
lui $sp, 1
mult $sp, $sp
B: beq $sp, $sp, B
""", ["03bde820", "23bdfffc", "8fbd0004", "afbdfffc", "3c1d0001", "03bd0018", "13bdffff"])

TRAILING_SPACE_CASE = case("trailing_space", "jr $ra  \nadd $t0, $s1, $s2 \r\n", ["03e00008", "02324020"])

FORMATTING_SOURCE = """\
# header: a comment

 \t
L1:
\tadd\t$t0,$s1,$s2   # comment: with a colon
  L2:
# comment between a label and its instruction
\t\taddi $t1 , $s3 ,7
L3 :  beq $t0,$t1,L1
A: B:

 j\tL2
jal B#no space
beq $t0, $t1, END
END:
"""
FORMATTING_WORDS = ["02324020", "22690007", "1109fffd", "08100001", "0c100003", "11090000"]
FORMATTING_CASE = case("formatting", FORMATTING_SOURCE, FORMATTING_WORDS)
CRLF_CASE = case("crlf", FORMATTING_SOURCE.replace("\n", "\r\n"), FORMATTING_WORDS)

MEMORY_OPERANDS_CASE = case("memory_operands", """\
lw $t0,4($t1)
lw\t$t0 ,\t-4 ( $t1 )
sw $t0, 100 ($t1)
""", ["8d280004", "8d28fffc", "ad280064"])

NUMERIC_TARGETS_CASE = case("numeric_targets", """\
beq $8, $9, 3
bne $8, $9, 3
j 1000
jal 1000
beq $8, $9, -32768
bne $8, $9, 32767
j 0
jal 67108863
""", ["11090003", "15090003", "080003e8", "0c0003e8", "11098000", "15097fff", "08000000", "0fffffff"])

NO_INSTRUCTIONS_CASE = case("no_instructions", "# only a comment\n\n \t\nEND:\n", [])

# Each entry is (name, source, message after "Error: ", source line)
LINE_ERRORS = [
    ("unknown_opcode", "# c\n\nfoo $t0\n", "unknown instruction 'foo'", 3),
    ("undefined_jump_label", "j nowhere\n", "undefined label 'nowhere'", 1),
    ("undefined_branch_label", "jr $ra\nbeq $t0, $t1, nowhere\n", "undefined label 'nowhere'", 2),
    ("duplicate_label", "L: jr $ra\n\nL: jr $ra\n", "duplicate label 'L'", 3),
    ("empty_label", ": jr $ra\n", "invalid label ''", 1),
    ("spaced_label", "my label: jr $ra\n", "invalid label 'my label'", 1),
    ("numeric_label", "1: jr $ra\n", "invalid label '1'", 1),
    ("comma_label", "a,b: jr $ra\n", "invalid label 'a,b'", 1),
    ("too_few_operands", "add $t0, $t1\n", "expected 3 operands, got 2", 1),
    ("too_many_operands", "add $t0, $t1, $t2, $t3\n", "expected 3 operands, got 4", 1),
    ("extra_register", "jr $ra, $t0\n", "expected 1 operand, got 2", 1),
    ("extra_immediate", "lui $t0, 1, 2\n", "expected 2 operands, got 3", 1),
    ("extra_target", "j 1, 2\n", "expected 1 operand, got 2", 1),
    ("no_operands", "jr\n", "expected 1 operand, got 0", 1),
    ("trailing_comma", "mult $t0, $t1,\n", "expected 2 operands, got 3", 1),
    ("empty_operand", "add $t0, , $t2\n", "missing operand", 1),
    ("unclosed_base", "lw $t0, 4($t1\n", "invalid memory operand '4($t1'", 1),
    ("text_after_base", "lw $t0, 4($t1)x\n", "invalid memory operand '4($t1)x'", 1),
    ("no_base", "sw $t0, 4\n", "invalid memory operand '4'", 1),
    ("hex_immediate", "addi $t0, $t1, 0xFF\n", "invalid number '0xFF'", 1),
    ("suffixed_immediate", "addi $t0, $t1, 10abc\n", "invalid number '10abc'", 1),
    ("word_immediate", "ori $t0, $t1, abc\n", "invalid number 'abc'", 1),
    ("spaced_immediate", "lui $t0, 1 0\n", "invalid number '1 0'", 1),
    ("hex_shamt", "sll $t0, $t1, 0x1\n", "invalid number '0x1'", 1),
    ("hex_offset", "lw $t0, 0x4($t1)\n", "invalid number '0x4'", 1),
    ("empty_offset", "lw $t0, ($t1)\n", "invalid number ''", 1),
    ("hex_jump", "j 0x100\n", "invalid number '0x100'", 1),
    ("suffixed_branch", "beq $t0, $t1, 3x\n", "invalid number '3x'", 1),
    ("jump_negative", "j -1\n", "value out of range (0 to 67108863)", 1),
    ("jump_high", "jal 67108864\n", "value out of range (0 to 67108863)", 1),
    ("numeric_branch_high", "beq $t0, $t1, 32768\n", "value out of range (-32768 to 32767)", 1),
    ("numeric_branch_low", "bne $t0, $t1, -32769\n", "value out of range (-32768 to 32767)", 1),
    ("line_of_range_error", "# c\r\n\r\nL:\r\naddi $t0, $t1, 32768\r\n", "value out of range (-32768 to 32767)", 4),
    ("line_of_register_error", "\njr $ra\n# c\njr $xx\n", "invalid register '$xx'", 4),
]

INVALID_REGISTER = [
    ("number_32", "jr $32\n"),
    ("number_negative", "jr $-1\n"),
    ("number_huge", "add $t0, $t1, $99999999999999999999\n"),
    ("number_suffix", "jr $1x\n"),
    ("name_s9", "jr $s9\n"),
    ("name_x0", "jr $x0\n"),
    ("name_suffix", "jr $t0x\n"),
    ("name_empty", "jr $\n"),
    ("dollar_missing", "jr t0\n"),
    ("dollar_missing_first", "add t0, $s1, $s2\n"),
    ("dollar_missing_base", "lw $t0, 4(t1)\n"),
    ("base_register_high", "lw $t0, 4($40)\n"),
    ("register_after_valid_line", "add $t0, $s1, $s2\njr $xx\n"),
    ("third_operand", "add $t0, $t1, $s9\n"),
    ("second_of_two", "mult $t0, $s9\n"),
    ("immediate_source", "addi $t0, $s9, 1\n"),
    ("load_immediate_target", "lui $s9, 1\n"),
    ("load_target", "lw $s9, 4($t1)\n"),
    ("branch_source", "B: beq $t0, $s9, B\n"),
]

OUT_OF_RANGE = [
    ("shamt_high", "sll $t0, $t1, 32\n"),
    ("shamt_negative", "srl $t0, $t1, -1\n"),
    ("immediate_high", "addi $t0, $t1, 32768\n"),
    ("immediate_low", "addi $t0, $t1, -32769\n"),
    ("immediate_huge", "addi $t0, $t1, 99999999999999999999\n"),
    ("addiu_high", "addiu $t0, $t1, 32768\n"),
    ("slti_high", "slti $t0, $t1, 32768\n"),
    ("sltiu_high", "sltiu $t0, $t1, 32768\n"),
    ("andi_negative", "andi $t0, $t1, -1\n"),
    ("andi_high", "andi $t0, $t1, 65536\n"),
    ("ori_negative", "ori $t0, $t1, -1\n"),
    ("ori_high", "ori $t0, $t1, 65536\n"),
    ("lui_negative", "lui $t0, -1\n"),
    ("lui_high", "lui $t0, 65536\n"),
    ("offset_high", "lw $t0, 32768($t1)\n"),
    ("offset_low", "sw $t0, -32769($t1)\n"),
    ("branch_too_far", far_branch(32768)),
]


def run_error_case(binary, name, source, message):
    with tempfile.TemporaryDirectory() as tmp:
        work = pathlib.Path(tmp)
        (work / f"{name}.asm").write_text(source)
        result = subprocess.run([binary], input=f"{name}\n", cwd=work, capture_output=True, text=True, timeout=60)
        outputs = [suffix for suffix in ("bin", "hex") if (work / f"{name}.{suffix}").exists()]
    if outputs:
        print(f"FAIL {name}: wrote {outputs} despite the error")
        return False
    if result.returncode != 1 or not result.stderr.startswith(message):
        print(f"FAIL {name}: expected exit code 1 and {message!r}, got {result.returncode}\n{result.stderr}")
        return False
    print(f"PASS {name}")
    return True


def run_blocked_file_case(binary, name, suffix, message):
    with tempfile.TemporaryDirectory() as tmp:
        work = pathlib.Path(tmp)
        (work / f"{name}.{suffix}").mkdir()
        if suffix != "asm":
            (work / f"{name}.asm").write_text(EXAMPLE_ASM)
        result = subprocess.run([binary], input=f"{name}\n", cwd=work, capture_output=True, text=True, timeout=60)
    if result.returncode != 1 or not result.stderr.startswith(message):
        print(f"FAIL {name}: expected exit code 1 and '{message}', got {result.returncode}\n{result.stderr}")
        return False
    print(f"PASS {name}")
    return True


def run_invocation_case(binary, name, stem, arguments, stdin, message=None, extension=".asm"):
    with tempfile.TemporaryDirectory() as tmp:
        work = pathlib.Path(tmp)
        source = work / f"{stem}{extension}"
        source.parent.mkdir(exist_ok=True)
        if message != "Error: could not open file":
            source.write_text(EXAMPLE_ASM)
        result = subprocess.run([binary, *arguments], input=stdin, cwd=work, capture_output=True, text=True, timeout=60)
        outputs = [work / f"{stem}.{suffix}" for suffix in ("bin", "hex")]
        actual = [output.read_text() if output.exists() else None for output in outputs]
    expected = [None, None] if message else [EXAMPLE_BIN, EXAMPLE_HEX]
    prompted = "Enter the project name" in result.stdout
    if result.returncode != (1 if message else 0) or not result.stderr.startswith(message or "") or actual != expected or prompted == bool(arguments):
        print(f"FAIL {name}: exit code {result.returncode}\n{result.stdout}{result.stderr}")
        return False
    print(f"PASS {name}")
    return True


def run_case(binary, name, source, expected_bin, expected_hex):
    with tempfile.TemporaryDirectory() as tmp:
        work = pathlib.Path(tmp)
        (work / f"{name}.asm").write_text(source, encoding="utf-8")
        result = subprocess.run([binary], input=f"{name}\n", cwd=work, capture_output=True, text=True, timeout=60)
        if result.returncode != 0:
            print(f"FAIL {name}: exit code {result.returncode}\n{result.stderr}")
            return False
        passed = True
        for suffix, expected in (("bin", expected_bin), ("hex", expected_hex)):
            output = work / f"{name}.{suffix}"
            actual = output.read_text() if output.exists() else None
            if actual != expected:
                print(f"FAIL {name}.{suffix}\nexpected: {expected[:400]!r}\nactual:   {(actual or '')[:400]!r}\n{result.stderr}")
                passed = False
    if passed:
        print(f"PASS {name}")
    return passed


def main():
    if len(sys.argv) != 2:
        sys.exit("usage: run_tests.py <path to the mips-assembler binary>")
    binary = str(pathlib.Path(sys.argv[1]).resolve())
    cases = [
        ("example", EXAMPLE_ASM, EXAMPLE_BIN, EXAMPLE_HEX),
        ("byte_order_mark", "\ufeff" + EXAMPLE_ASM, EXAMPLE_BIN, EXAMPLE_HEX),
        ("cr_only", EXAMPLE_ASM.replace("\n", " # comment\r"), EXAMPLE_BIN, EXAMPLE_HEX),
        ("loose_labels", EXAMPLE_ASM.replace("L1", "loop-1").replace("L2", "in\u00edcio"), EXAMPLE_BIN, EXAMPLE_HEX),
        ("sample", *((SRC / f"sample.{suffix}").read_text() for suffix in ("asm", "bin", "hex"))),
        NEGATIVE_CASE,
        LIMITS_CASE,
        BRANCH_CASE,
        FAR_BRANCH_CASE,
        NAMED_REGISTERS_CASE,
        NUMERIC_REGISTERS_CASE,
        SP_CASE,
        TRAILING_SPACE_CASE,
        FORMATTING_CASE,
        CRLF_CASE,
        MEMORY_OPERANDS_CASE,
        NUMERIC_TARGETS_CASE,
        NO_INSTRUCTIONS_CASE,
    ]
    results = [run_case(binary, *case) for case in cases]
    results += [run_error_case(binary, *error_case, "Error: value out of range") for error_case in OUT_OF_RANGE]
    results += [run_error_case(binary, *error_case, "Error: invalid register") for error_case in INVALID_REGISTER]
    results += [run_error_case(binary, name, source, f"Error: {message} on line {line}\n")
                for name, source, message, line in LINE_ERRORS]
    results.append(run_blocked_file_case(binary, "source_is_directory", "asm", "Error: could not"))
    results.append(run_blocked_file_case(binary, "output_is_directory", "hex", "Error: could not write"))
    invocations = [
        ("argument_with_extension", "prog", ["prog.asm"], ""),
        ("argument_without_extension", "prog", ["prog"], ""),
        ("argument_path_with_spaces", "my dir/my prog", ["my dir/my prog.asm"], ""),
        ("argument_missing_file", "prog", ["prog"], "", "Error: could not open file"),
        ("too_many_arguments", "prog", ["prog", "prog"], "", "Usage:"),
        ("prompt_name_with_spaces", "my prog", [], "my prog\n"),
        ("prompt_padded_name", "prog", [], "\n  prog  \n"),
        ("argument_uppercase_extension", "PROG", ["PROG.ASM"], "", None, ".ASM"),
        ("prompt_with_extension", "prog", [], "prog.asm\n"),
        ("prompt_uppercase_extension", "PROG", [], "PROG.ASM\n", None, ".ASM"),
    ]
    results += [run_invocation_case(binary, *invocation) for invocation in invocations]
    print(f"{len(results)} run, {results.count(False)} failed")
    sys.exit(0 if all(results) else 1)


if __name__ == "__main__":
    main()

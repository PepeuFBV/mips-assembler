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
    ("register_high", "jr $32\n"),
    ("register_huge", "add $t0, $t1, $99999999999999999999\n"),
    ("base_register_high", "lw $t0, 4($40)\n"),
]


def run_error_case(binary, name, source):
    with tempfile.TemporaryDirectory() as tmp:
        work = pathlib.Path(tmp)
        (work / f"{name}.asm").write_text(source)
        result = subprocess.run([binary], input=f"{name}\n", cwd=work, capture_output=True, text=True, timeout=60)
    if result.returncode != 1 or not result.stderr.startswith("Error: value out of range"):
        print(f"FAIL {name}: expected exit code 1 and a range error, got {result.returncode}\n{result.stderr}")
        return False
    print(f"PASS {name}")
    return True


def run_case(binary, name, source, expected_bin, expected_hex):
    with tempfile.TemporaryDirectory() as tmp:
        work = pathlib.Path(tmp)
        (work / f"{name}.asm").write_text(source)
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
        ("sample", *((SRC / f"sample.{suffix}").read_text() for suffix in ("asm", "bin", "hex"))),
        NEGATIVE_CASE,
        LIMITS_CASE,
        BRANCH_CASE,
        FAR_BRANCH_CASE,
    ]
    results = [run_case(binary, *case) for case in cases]
    results += [run_error_case(binary, *error_case) for error_case in OUT_OF_RANGE]
    print(f"{len(results)} run, {results.count(False)} failed")
    sys.exit(0 if all(results) else 1)


if __name__ == "__main__":
    main()

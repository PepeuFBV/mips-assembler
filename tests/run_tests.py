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
    expected_hex = "v2.0 raw\n" + "".join(" ".join(words[i:i + 4]) + "\n" for i in range(0, len(words), 4))
    return name, source, expected_bin, expected_hex


NEGATIVE_CASE = case("negative", """\
addi $t0, $t1, -1
addi $t0, $t1, -5
lw $t0, -4($t1)
sw $t0, -4($t1)
""", ["2128ffff", "2128fffb", "8d28fffc", "ad28fffc"])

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


def run_case(binary, name, source, expected_bin, expected_hex):
    with tempfile.TemporaryDirectory() as tmp:
        work = pathlib.Path(tmp)
        (work / f"{name}.asm").write_text(source)
        result = subprocess.run([binary], input=f"{name}\n", cwd=work, capture_output=True, text=True, timeout=10)
        if result.returncode != 0:
            print(f"FAIL {name}: exit code {result.returncode}\n{result.stderr}")
            return False
        passed = True
        for suffix, expected in (("bin", expected_bin), ("hex", expected_hex)):
            output = work / f"{name}.{suffix}"
            actual = output.read_text() if output.exists() else None
            if actual != expected:
                print(f"FAIL {name}.{suffix}\nexpected: {expected!r}\nactual:   {actual!r}\n{result.stderr}")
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
        BRANCH_CASE,
    ]
    results = [run_case(binary, *case) for case in cases]
    print(f"{len(results)} run, {results.count(False)} failed")
    sys.exit(0 if all(results) else 1)


if __name__ == "__main__":
    main()

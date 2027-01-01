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
    ]
    results = [run_case(binary, *case) for case in cases]
    print(f"{len(results)} run, {results.count(False)} failed")
    sys.exit(0 if all(results) else 1)


if __name__ == "__main__":
    main()

# Assembler
An assembler for MIPS, written in C++. It reads a `.asm` file with labels, instructions and registers, and translates it into a binary file and a hexadecimal file for use in a Logisim project.

Only the instructions listed in [docs/SPEC.md](docs/SPEC.md) are supported.

## Build and test

Requires CMake 3.20+, a C++17 compiler and Python 3.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The test step runs `tests/run_tests.py` against the built binary. The binary is `build/mips-assembler` on Linux and `build\Release\mips-assembler.exe` with the Visual Studio generator.

Run it from the folder that contains `<name>.asm`. It asks for the project name without the extension, then reads `<name>.asm` and writes `<name>.bin` and `<name>.hex` in the current directory:

```text
Enter the project name: prog
Files prog.bin and prog.hex created successfully!
```

Visual Studio can open this folder directly as a CMake project. The `.devcontainer/` folder provides the tools.

---
### Group:

- Pedro Figueira
- Erick Patrick

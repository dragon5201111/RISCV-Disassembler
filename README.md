# RISCV Disassembler
This disassembler is capable of decoding a
list of RISCV instructions encoded in hex (i.e., each delimited by a newline), and ELF-32 RISCV object files. A list of 
supported RISCV instructions is provided [here](/supported-instructions.md) (i.e., most RV32I, RV32M, and RV64I can be properly decoded).

You can find build instructions and usage below.
# Pre-Reqs
Before you can build the disassembler, make sure you have installed the following:
- CMake v4.1 or higher
- C/C++ Compiler
- C++ v23 or higher
- make package (i.e., for Unix-Like systems only)

# Build Instructions
### Windows:
```
mkdir build
cd build
cmake ..
cmake --build .
```
### Unix-Like:
```
mkdir build
cd build
cmake ..
make
```
# Usage
### Flags
- `-s` or `--source` - specifies the target file to disassemble.
- `--elf32obj` - specifies that the target file provided by the `-s` flag is 
an ELF object file of the ELF32 class. If the `--elf32obj` flag is unspecified, the target
file is assumed to be a list of RISCV instructions in hex. 
### Example Usage
- `./rvdisassem --source myfile` - decodes a list of RISCV instructions encoded in hex
from myfile and prints the result to the console.
- `./rvdisassem -s myfile --elf32obj` - decodes myfile - an ELF-32 object file and prints
the result to the console.

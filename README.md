# Software CPU Emulator

A complete software CPU implementation in C++ with emulator, assembler, and example programs.

## Project Structure

```
.
├── README.md              # This file
├── cpu_schematic.md       # CPU architecture diagram
├── isa.md                 # Instruction Set Architecture documentation
├── src/
│   ├── cpu.h              # CPU emulator header
│   ├── cpu.cpp            # CPU emulator implementation
│   ├── assembler.h        # Assembler header
│   ├── assembler.cpp      # Assembler implementation
│   └── main.cpp           # Main program entry point
├── programs/
│   ├── timer.asm          # Timer example program
│   ├── hello.asm          # Hello, World program
│   └── fibonacci.asm      # Fibonacci sequence program
└── Makefile               # Build configuration
```

## Building

```bash
make
```

This will compile the CPU emulator and assembler into a single executable `cpu_emulator`.

## Running

### Assembling Programs

```bash
# Assemble an assembly program into binary
./cpu_emulator assemble programs/hello.asm hello.bin
./cpu_emulator assemble programs/timer.asm timer.bin
./cpu_emulator assemble programs/fibonacci.asm fibonacci.bin
```

### Running Programs

```bash
# Run a program (executes until HLT)
./cpu_emulator run hello.bin

# Step through a program with verbose output
./cpu_emulator step hello.bin --verbose

# Dump memory contents
./cpu_emulator dump hello.bin 0x0000 0x0100
```

### Running All Tests

```bash
make test
```

This will assemble all example programs and run them.

## CPU Architecture

The CPU features:
- **8 general-purpose registers** (R0-R7), 8-bit each
- **16-bit Program Counter** (PC)
- **16-bit Stack Pointer** (SP)
- **4-bit Status Register** with flags: Zero (Z), Carry (C), Sign (S), Overflow (V)
- **64KB memory space** (0x0000 - 0xFFFF)
- **Memory-mapped I/O** at 0xFF00-0xFFFF

See `cpu_schematic.md` for a detailed architecture diagram.

## Instruction Set Architecture

The CPU supports:
- **Arithmetic operations**: ADD, SUB, ADDI, SUBI
- **Logical operations**: AND, OR, XOR, NOT, SHL, SHR
- **Load/Store operations**: LD, ST, LDI, MOV
- **Stack operations**: PUSH, POP
- **Branch operations**: JMP, JZ, JNZ, JC, JNC, CALL, RET
- **I/O operations**: OUT, IN
- **Comparison**: CMP
- **Control**: NOP, HLT

See `isa.md` for complete instruction set documentation.

## Execution Cycle

The CPU follows a Fetch/Decode/Execute/Store cycle:

1. **FETCH**: Read instruction from memory[PC]
2. **DECODE**: Decode opcode and operands
3. **EXECUTE**: Perform operation in ALU
4. **STORE**: Write result to register/memory
5. **UPDATE**: Increment PC, update flags

The `timer.asm` program demonstrates this cycle with detailed comments.

## Example Programs

### Hello, World (`hello.asm`)
Demonstrates memory-mapped I/O by outputting "Hello, World!" to the console.

### Timer (`timer.asm`)
Counts down from 10 to 0, demonstrating the Fetch/Decode/Execute/Store cycle with detailed comments showing each phase.

### Fibonacci (`fibonacci.asm`)
Computes and outputs the first 10 Fibonacci numbers, demonstrating loops, function calls, and arithmetic operations.

## Features

- Complete CPU emulator with registers, ALU, control unit, and memory
- Memory-mapped I/O for console output
- Assembler with label support and forward reference resolution
- Two-pass assembly process for accurate label resolution
- Example programs demonstrating CPU capabilities
- Fetch/Decode/Execute/Store cycle implementation
- Well-commented and organized code

## Code Organization

The code is organized into clear modules:
- **CPU emulator** (`cpu.h/cpp`): Core CPU functionality including registers, ALU, memory, and instruction execution
- **Assembler** (`assembler.h/cpp`): Two-pass assembler with label support
- **Main program** (`main.cpp`): Command-line interface for assembling and running programs

All code is well-commented and follows consistent naming conventions.


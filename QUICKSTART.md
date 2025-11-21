# Quick Start Guide

## Building the Project

```bash
make
```

This will compile the CPU emulator and assembler into a single executable `cpu_emulator`.

## Running Example Programs

### 1. Hello, World

```bash
# Assemble the program
./cpu_emulator assemble programs/hello.asm hello.bin

# Run the program
./cpu_emulator run hello.bin
```

Expected output: `Hello, World!`

### 2. Timer Example

```bash
# Assemble the program
./cpu_emulator assemble programs/timer.asm timer.bin

# Run the program
./cpu_emulator run timer.bin
```

This demonstrates the Fetch/Decode/Execute/Store cycle.

### 3. Fibonacci Sequence

```bash
# Assemble the program

```

## Available Commands

### Assemble a Program
```bash
./cpu_emulator assemble <input.asm> <output.bin>
```

### Run a Program
```bash
./cpu_emulator run <program.bin>
```

### Step Through a Program (with verbose output)
```bash
./cpu_emulator step <program.bin> --verbose
```

### Dump Memory Contents
```bash
./cpu_emulator dump <program.bin> <start_address> <end_address>
```

Example:
```bash
./cpu_emulator dump hello.bin 0x0000 0x0100
```

## Running All Tests

```bash
make test
```

This will assemble and run all example programs.

## Project Structure

- `src/` - Source code (CPU emulator, assembler, main)
- `programs/` - Example assembly programs
- `cpu_schematic.md` - CPU architecture diagram
- `isa.md` - Instruction Set Architecture documentation
- `README.md` - Complete documentation


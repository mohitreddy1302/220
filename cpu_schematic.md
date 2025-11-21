# CPU Architecture Schematic

```
┌─────────────────────────────────────────────────────────────┐
│                      CPU Architecture                        │
└─────────────────────────────────────────────────────────────┘

                    ┌──────────────┐
                    │   Control    │
                    │    Unit      │
                    │  (Decoder)   │
                    └──────┬───────┘
                           │
        ┌──────────────────┼──────────────────┐
        │                  │                  │
        ▼                  ▼                  ▼
┌──────────────┐   ┌──────────────┐   ┌──────────────┐
│   Registers  │   │     ALU      │   │    Memory    │
│              │   │              │   │   (64KB)     │
│ R0-R7 (8-bit)│   │  Arithmetic  │   │              │
│ PC (16-bit)  │◄──┤  Logic Ops   │──►│ 0x0000-0xFFFF│
│ SP (16-bit)  │   │  Comparisons │   │              │
│ FLAGS (4-bit)│   │              │   │ Memory-Mapped│
└──────────────┘   └──────────────┘   │     I/O      │
        │                  │          │ 0xFF00-0xFFFF│
        └──────────────────┴──────────┴──────────────┘
                    │
                    ▼
            ┌──────────────┐
            │  Data Bus    │
            │  (8-bit)     │
            └──────────────┘
                    │
                    ▼
            ┌──────────────┐
            │ Address Bus  │
            │  (16-bit)    │
            └──────────────┘

Register File:
- R0-R7: 8 general-purpose 8-bit registers
- PC: 16-bit Program Counter
- SP: 16-bit Stack Pointer
- FLAGS: 4-bit status register (Z, C, S, V)

ALU Operations:
- ADD, SUB, AND, OR, XOR, NOT
- SHL, SHR (shift left/right)
- CMP (compare)

Memory Map:
- 0x0000 - 0xFEFF: RAM
- 0xFF00 - 0xFFFF: Memory-mapped I/O
  - 0xFF00: Console output (write-only)
  - 0xFF01: Console input (read-only)

Instruction Execution Cycle:
1. FETCH: Read instruction from memory[PC]
2. DECODE: Decode opcode and operands
3. EXECUTE: Perform operation in ALU
4. STORE: Write result to register/memory
5. UPDATE: Increment PC, update flags


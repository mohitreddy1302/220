# Instruction Set Architecture (ISA)

## Instruction Format

Instructions use a variable-length format:

### Format 1: Register Operations (2 bytes)
```
[Opcode: 8 bits] [Reg: 4 bits] [Reg: 4 bits]
```

### Format 2: Immediate Operations (3 bytes)
```
[Opcode: 8 bits] [Reg: 4 bits] [Unused: 4 bits] [Immediate: 8 bits]
```

### Format 3: Address Operations (3 bytes)
```
[Opcode: 8 bits] [Reg: 4 bits] [Unused: 4 bits] [Address: 16 bits (little-endian)]
```

### Format 4: Branch Operations (3 bytes)
```
[Opcode: 8 bits] [Condition: 4 bits] [Unused: 4 bits] [Address: 16 bits (little-endian)]
```

## Registers

- **R0-R7**: 8-bit general-purpose registers
- **PC**: 16-bit Program Counter
- **SP**: 16-bit Stack Pointer
- **FLAGS**: 4-bit status register
  - Bit 0: Z (Zero flag)
  - Bit 1: C (Carry flag)
  - Bit 2: S (Sign flag)
  - Bit 3: V (Overflow flag)

## Instructions

### Arithmetic Operations

| Opcode | Mnemonic | Description | Format |
|--------|----------|-------------|--------|
| 0x01 | ADD Rd, Rs | Rd = Rd + Rs | Format 1 |
| 0x02 | SUB Rd, Rs | Rd = Rd - Rs | Format 1 |
| 0x03 | ADDI Rd, imm | Rd = Rd + imm | Format 2 |
| 0x04 | SUBI Rd, imm | Rd = Rd - imm | Format 2 |

### Logical Operations

| Opcode | Mnemonic | Description | Format |
|--------|----------|-------------|--------|
| 0x10 | AND Rd, Rs | Rd = Rd & Rs | Format 1 |
| 0x11 | OR Rd, Rs | Rd = Rd \| Rs | Format 1 |
| 0x12 | XOR Rd, Rs | Rd = Rd ^ Rs | Format 1 |
| 0x13 | NOT Rd | Rd = ~Rd | Format 1 (Rs ignored) |
| 0x14 | SHL Rd | Rd = Rd << 1 | Format 1 (Rs ignored) |
| 0x15 | SHR Rd | Rd = Rd >> 1 | Format 1 (Rs ignored) |

### Load/Store Operations

| Opcode | Mnemonic | Description | Format |
|--------|----------|-------------|--------|
| 0x20 | LD Rd, addr | Rd = memory[addr] | Format 3 |
| 0x21 | ST Rs, addr | memory[addr] = Rs | Format 3 |
| 0x22 | LDI Rd, imm | Rd = imm | Format 2 |
| 0x23 | MOV Rd, Rs | Rd = Rs | Format 1 |

### Stack Operations

| Opcode | Mnemonic | Description | Format |
|--------|----------|-------------|--------|
| 0x30 | PUSH Rs | SP--; memory[SP] = Rs | Format 1 |
| 0x31 | POP Rd | Rd = memory[SP]; SP++ | Format 1 |

### Branch Operations

| Opcode | Mnemonic | Description | Format |
|--------|----------|-------------|--------|
| 0x40 | JMP addr | PC = addr | Format 4 (condition ignored) |
| 0x41 | JZ addr | if Z: PC = addr | Format 4 |
| 0x42 | JNZ addr | if !Z: PC = addr | Format 4 |
| 0x43 | JC addr | if C: PC = addr | Format 4 |
| 0x44 | JNC addr | if !C: PC = addr | Format 4 |
| 0x45 | CALL addr | SP--; memory[SP] = PC; PC = addr | Format 4 |
| 0x46 | RET | PC = memory[SP]; SP++ | Format 4 (addr ignored) |

### I/O Operations

| Opcode | Mnemonic | Description | Format |
|--------|----------|-------------|--------|
| 0x50 | OUT Rs | memory[0xFF00] = Rs | Format 1 |
| 0x51 | IN Rd | Rd = memory[0xFF01] | Format 1 (Rs ignored) |

### Comparison Operations

| Opcode | Mnemonic | Description | Format |
|--------|----------|-------------|--------|
| 0x60 | CMP Rd, Rs | Set flags based on Rd - Rs | Format 1 |

### Control Operations

| Opcode | Mnemonic | Description | Format |
|--------|----------|-------------|--------|
| 0x70 | NOP | No operation | Format 1 (all ignored) |
| 0x71 | HLT | Halt execution | Format 1 (all ignored) |

## Addressing Modes

1. **Register Direct**: Operand is a register (Rd, Rs)
2. **Immediate**: Operand is an 8-bit immediate value
3. **Direct**: Operand is a 16-bit memory address
4. **Indirect**: Operand is at address in register (via stack pointer)

## Flag Semantics

- **Z (Zero)**: Set when result is zero
- **C (Carry)**: Set when arithmetic operation produces carry/borrow
- **S (Sign)**: Set when result is negative (MSB = 1)
- **V (Overflow)**: Set when signed arithmetic overflows

## Memory Map

```
0x0000 - 0xFEFF: RAM (65,280 bytes)
0xFF00:         Console Output (write-only)
0xFF01:         Console Input (read-only)
0xFF02 - 0xFFFF: Reserved for future I/O
```

## Encoding Examples

### ADD R1, R2
```
0x01 0x12
```

### LDI R0, 42
```
0x22 0x00 0x2A
```

### LD R1, 0x0100
```
0x20 0x10 0x00 0x01
```

### JZ 0x0200
```
0x41 0x00 0x00 0x02
```


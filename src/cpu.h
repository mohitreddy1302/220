#ifndef CPU_H
#define CPU_H

#include <cstdint>
#include <cstring>
#include <iostream>
#include <fstream>
#include <iomanip>

// Memory constants
constexpr size_t MEMORY_SIZE = 65536;
constexpr uint16_t IO_BASE = 0xFF00;
constexpr uint16_t IO_CONSOLE_OUT = 0xFF00;
constexpr uint16_t IO_CONSOLE_IN = 0xFF01;

// Flag bits
constexpr uint8_t FLAG_Z = 0x01;  // Zero
constexpr uint8_t FLAG_C = 0x02;  // Carry
constexpr uint8_t FLAG_S = 0x04;  // Sign
constexpr uint8_t FLAG_V = 0x08;  // Overflow

// Instruction opcodes
enum Opcode {
    // Arithmetic
    OP_ADD = 0x01, OP_SUB = 0x02, OP_ADDI = 0x03, OP_SUBI = 0x04,
    // Logical
    OP_AND = 0x10, OP_OR = 0x11, OP_XOR = 0x12, OP_NOT = 0x13,
    OP_SHL = 0x14, OP_SHR = 0x15,
    // Load/Store
    OP_LD = 0x20, OP_ST = 0x21, OP_LDI = 0x22, OP_MOV = 0x23,
    // Stack
    OP_PUSH = 0x30, OP_POP = 0x31,
    // Branch
    OP_JMP = 0x40, OP_JZ = 0x41, OP_JNZ = 0x42, OP_JC = 0x43, OP_JNC = 0x44,
    OP_CALL = 0x45, OP_RET = 0x46,
    // I/O
    OP_OUT = 0x50, OP_IN = 0x51,
    // Comparison
    OP_CMP = 0x60,
    // Control
    OP_NOP = 0x70, OP_HLT = 0x71
};

class CPU {
public:
    CPU();
    ~CPU();
    
    // Memory operations
    void loadProgram(const uint8_t* program, size_t size, uint16_t startAddr = 0x0000);
    bool loadFromFile(const std::string& filename, uint16_t startAddr = 0x0000);
    void memoryDump(uint16_t startAddr, uint16_t endAddr) const;
    
    // Execution
    void reset();
    void run(bool verbose = false);
    void step(bool verbose = false);
    bool isHalted() const { return halted; }
    
    // Register access
    uint8_t getRegister(uint8_t reg) const;
    uint16_t getPC() const { return PC; }
    uint16_t getSP() const { return SP; }
    uint8_t getFlags() const { return flags; }
    
    // Memory access
    uint8_t readMemory(uint16_t addr) const;
    void writeMemory(uint16_t addr, uint8_t value);
    
private:
    // Registers
    uint8_t registers[8];  // R0-R7
    uint16_t PC;           // Program Counter
    uint16_t SP;           // Stack Pointer
    uint8_t flags;         // Status flags
    
    // Memory
    uint8_t* memory;
    
    // State
    bool halted;
    
    // ALU operations
    uint8_t aluAdd(uint8_t a, uint8_t b, bool& carry, bool& overflow);
    uint8_t aluSub(uint8_t a, uint8_t b, bool& carry, bool& overflow);
    void updateFlags(uint8_t result, bool carry, bool overflow);
    
    // Instruction execution
    void executeInstruction(bool verbose);
    
    // Memory-mapped I/O
    void handleIO(uint16_t addr, uint8_t value, bool isWrite);
    uint8_t readIO(uint16_t addr) const;
};

#endif // CPU_H


#include "cpu.h"

CPU::CPU() : PC(0x0000), SP(0xFFFF), flags(0), halted(false) {
    memory = new uint8_t[MEMORY_SIZE];
    memset(memory, 0, MEMORY_SIZE);
    memset(registers, 0, 8);
}

CPU::~CPU() {
    delete[] memory;
}

void CPU::reset() {
    PC = 0x0000;
    SP = 0xFFFF;
    flags = 0;
    halted = false;
    memset(registers, 0, 8);
    memset(memory, 0, MEMORY_SIZE);
}

void CPU::loadProgram(const uint8_t* program, size_t size, uint16_t startAddr) {
    if (startAddr + size > MEMORY_SIZE) {
        std::cerr << "Error: Program too large for memory" << std::endl;
        return;
    }
    memcpy(memory + startAddr, program, size);
    PC = startAddr;
}

bool CPU::loadFromFile(const std::string& filename, uint16_t startAddr) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return false;
    }
    
    std::streampos fileSize = file.tellg();
    if (fileSize < 0) {
        std::cerr << "Error: Cannot determine file size" << std::endl;
        return false;
    }
    
    size_t size = static_cast<size_t>(fileSize);
    file.seekg(0, std::ios::beg);
    
    const size_t maxMemory = static_cast<size_t>(MEMORY_SIZE);
    if (startAddr + size > maxMemory) {
        std::cerr << "Error: Program too large for memory (size: " << size 
                  << ", start: " << startAddr << ", max: " << maxMemory << ")" << std::endl;
        return false;
    }
    
    file.read(reinterpret_cast<char*>(memory + startAddr), size);
    PC = startAddr;
    return true;
}

void CPU::memoryDump(uint16_t startAddr, uint16_t endAddr) const {
    std::cout << "\nMemory Dump (" << std::hex << std::setfill('0') 
              << std::setw(4) << startAddr << " - " 
              << std::setw(4) << endAddr << "):\n";
    
    for (uint16_t addr = startAddr; addr <= endAddr; addr += 16) {
        std::cout << std::setw(4) << addr << ": ";
        for (int i = 0; i < 16 && (addr + i) <= endAddr; i++) {
            std::cout << std::setw(2) << static_cast<int>(memory[addr + i]) << " ";
        }
        std::cout << "\n";
    }
    std::cout << std::dec << std::endl;
}

uint8_t CPU::getRegister(uint8_t reg) const {
    if (reg >= 8) return 0;
    return registers[reg];
}

uint8_t CPU::readMemory(uint16_t addr) const {
    if (addr >= IO_BASE) {
        return readIO(addr);
    }
    return memory[addr];
}

void CPU::writeMemory(uint16_t addr, uint8_t value) {
    // Always write the value into memory backing store so stack and memory-mapped
    // regions keep their stored bytes. Only trigger IO side-effects for the
    // specific console address to avoid accidental printing when the stack
    // grows into the high memory area (which shares the 0xFFxx range).
    memory[addr] = value;
    if (addr == IO_CONSOLE_OUT) {
        handleIO(addr, value, true);
    }
}

uint8_t CPU::readIO(uint16_t addr) const {
    if (addr == IO_CONSOLE_IN) {
        // For now, return 0 (no input)
        return 0;
    }
    return memory[addr];
}

void CPU::handleIO(uint16_t addr, uint8_t value, bool isWrite) {
    if (addr == IO_CONSOLE_OUT && isWrite) {
        std::cout << static_cast<char>(value);
        std::cout.flush();
    }
}

uint8_t CPU::aluAdd(uint8_t a, uint8_t b, bool& carry, bool& overflow) {
    uint16_t result = static_cast<uint16_t>(a) + static_cast<uint16_t>(b);
    carry = (result > 0xFF);
    
    // Overflow for signed arithmetic
    int8_t sa = static_cast<int8_t>(a);
    int8_t sb = static_cast<int8_t>(b);
    int16_t sresult = sa + sb;
    overflow = (sresult < -128 || sresult > 127);
    
    return static_cast<uint8_t>(result);
}

uint8_t CPU::aluSub(uint8_t a, uint8_t b, bool& carry, bool& overflow) {
    uint16_t result = static_cast<uint16_t>(a) - static_cast<uint16_t>(b);
    carry = (result > 0xFF);  // Borrow flag
    
    // Overflow for signed arithmetic
    int8_t sa = static_cast<int8_t>(a);
    int8_t sb = static_cast<int8_t>(b);
    int16_t sresult = sa - sb;
    overflow = (sresult < -128 || sresult > 127);
    
    return static_cast<uint8_t>(result);
}

void CPU::updateFlags(uint8_t result, bool carry, bool overflow) {
    flags = 0;
    if (result == 0) flags |= FLAG_Z;
    if (carry) flags |= FLAG_C;
    if (result & 0x80) flags |= FLAG_S;  // Sign bit
    if (overflow) flags |= FLAG_V;
}

void CPU::step(bool verbose) {
    if (halted) return;
    
    if (verbose) {
        std::cout << "\n--- Step ---\n";
        std::cout << "PC: 0x" << std::hex << std::setfill('0') << std::setw(4) << PC;
        std::cout << " SP: 0x" << std::setw(4) << SP;
        std::cout << " FLAGS: " << std::setw(2) << static_cast<int>(flags);
        std::cout << " [";
        if (flags & FLAG_Z) std::cout << "Z";
        if (flags & FLAG_C) std::cout << "C";
        if (flags & FLAG_S) std::cout << "S";
        if (flags & FLAG_V) std::cout << "V";
        std::cout << "]\n";
        std::cout << "Registers: ";
        for (int i = 0; i < 8; i++) {
            std::cout << "R" << i << "=0x" << std::setw(2) 
                      << static_cast<int>(registers[i]) << " ";
        }
        std::cout << "\n";
    }
    
    executeInstruction(verbose);
}

void CPU::run(bool verbose) {
    while (!halted) {
        step(verbose);
        if (verbose) {
            // Limit verbose output
            static int stepCount = 0;
            if (++stepCount > 1000) {
                std::cout << "Too many steps, stopping verbose output\n";
                verbose = false;
            }
        }
    }
}

void CPU::executeInstruction(bool verbose) {
    if (PC >= MEMORY_SIZE) {
        halted = true;
        return;
    }
    
    uint8_t opcode = readMemory(PC++);
    
    if (verbose) {
        std::cout << "Executing opcode: 0x" << std::hex << std::setfill('0') 
                  << std::setw(2) << static_cast<int>(opcode) << std::dec << "\n";
    }
    
    switch (opcode) {
        // Arithmetic operations
        case OP_ADD: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint8_t rs = byte & 0x0F;
            if (rd < 8 && rs < 8) {
                bool carry, overflow;
                registers[rd] = aluAdd(registers[rd], registers[rs], carry, overflow);
                updateFlags(registers[rd], carry, overflow);
            }
            break;
        }
        case OP_SUB: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint8_t rs = byte & 0x0F;
            if (rd < 8 && rs < 8) {
                bool carry, overflow;
                registers[rd] = aluSub(registers[rd], registers[rs], carry, overflow);
                updateFlags(registers[rd], carry, overflow);
            }
            break;
        }
        case OP_ADDI: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint8_t imm = readMemory(PC++);
            if (rd < 8) {
                bool carry, overflow;
                registers[rd] = aluAdd(registers[rd], imm, carry, overflow);
                updateFlags(registers[rd], carry, overflow);
            }
            break;
        }
        case OP_SUBI: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint8_t imm = readMemory(PC++);
            if (rd < 8) {
                bool carry, overflow;
                registers[rd] = aluSub(registers[rd], imm, carry, overflow);
                updateFlags(registers[rd], carry, overflow);
            }
            break;
        }
        
        // Logical operations
        case OP_AND: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint8_t rs = byte & 0x0F;
            if (rd < 8 && rs < 8) {
                registers[rd] &= registers[rs];
                updateFlags(registers[rd], false, false);
            }
            break;
        }
        case OP_OR: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint8_t rs = byte & 0x0F;
            if (rd < 8 && rs < 8) {
                registers[rd] |= registers[rs];
                updateFlags(registers[rd], false, false);
            }
            break;
        }
        case OP_XOR: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint8_t rs = byte & 0x0F;
            if (rd < 8 && rs < 8) {
                registers[rd] ^= registers[rs];
                updateFlags(registers[rd], false, false);
            }
            break;
        }
        case OP_NOT: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            if (rd < 8) {
                registers[rd] = ~registers[rd];
                updateFlags(registers[rd], false, false);
            }
            break;
        }
        case OP_SHL: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            if (rd < 8) {
                bool carry = (registers[rd] & 0x80) != 0;
                registers[rd] <<= 1;
                updateFlags(registers[rd], carry, false);
            }
            break;
        }
        case OP_SHR: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            if (rd < 8) {
                bool carry = (registers[rd] & 0x01) != 0;
                registers[rd] >>= 1;
                updateFlags(registers[rd], carry, false);
            }
            break;
        }
        
        // Load/Store operations
        case OP_LD: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint16_t addr = readMemory(PC++);
            addr |= (readMemory(PC++) << 8);
            if (rd < 8) {
                registers[rd] = readMemory(addr);
            }
            break;
        }
        case OP_ST: {
            uint8_t byte = readMemory(PC++);
            uint8_t rs = byte & 0x0F;
            uint16_t addr = readMemory(PC++);
            addr |= (readMemory(PC++) << 8);
            if (rs < 8) {
                writeMemory(addr, registers[rs]);
            }
            break;
        }
        case OP_LDI: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint8_t imm = readMemory(PC++);
            if (rd < 8) {
                registers[rd] = imm;
            }
            break;
        }
        case OP_MOV: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint8_t rs = byte & 0x0F;
            if (rd < 8 && rs < 8) {
                registers[rd] = registers[rs];
            }
            break;
        }
        
        // Stack operations
        case OP_PUSH: {
            uint8_t byte = readMemory(PC++);
            uint8_t rs = byte & 0x0F;
            if (rs < 8) {
                SP--;
                writeMemory(SP, registers[rs]);
            }
            break;
        }
        case OP_POP: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            if (rd < 8) {
                registers[rd] = readMemory(SP);
                SP++;
            }
            break;
        }
        
        // Branch operations
        case OP_JMP: {
            PC++;  // Skip condition byte
            uint16_t addr = readMemory(PC++);
            addr |= (readMemory(PC++) << 8);
            PC = addr;
            break;
        }
        case OP_JZ: {
            PC++;  // Skip condition byte
            uint16_t addr = readMemory(PC++);
            addr |= (readMemory(PC++) << 8);
            if (flags & FLAG_Z) {
                PC = addr;
            }
            break;
        }
        case OP_JNZ: {
            PC++;  // Skip condition byte
            uint16_t addr = readMemory(PC++);
            addr |= (readMemory(PC++) << 8);
            if (!(flags & FLAG_Z)) {
                PC = addr;
            }
            break;
        }
        case OP_JC: {
            PC++;  // Skip condition byte
            uint16_t addr = readMemory(PC++);
            addr |= (readMemory(PC++) << 8);
            if (flags & FLAG_C) {
                PC = addr;
            }
            break;
        }
        case OP_JNC: {
            PC++;  // Skip condition byte
            uint16_t addr = readMemory(PC++);
            addr |= (readMemory(PC++) << 8);
            if (!(flags & FLAG_C)) {
                PC = addr;
            }
            break;
        }
        case OP_CALL: {
            PC++;  // Skip condition byte
            uint16_t addr = readMemory(PC++);
            addr |= (readMemory(PC++) << 8);
            SP--;
            writeMemory(SP, PC & 0xFF);
            SP--;
            writeMemory(SP, (PC >> 8) & 0xFF);
            PC = addr;
            break;
        }
        case OP_RET: {
            // RET should simply pop the return address from the stack and
            // jump to it. Do not consume or skip any further PC bytes here.
            uint8_t hi = readMemory(SP);
            SP++;
            uint8_t lo = readMemory(SP);
            SP++;
            PC = (static_cast<uint16_t>(hi) << 8) | static_cast<uint16_t>(lo);
            break;
        }
        
        // I/O operations
        case OP_OUT: {
            uint8_t byte = readMemory(PC++);
            uint8_t rs = byte & 0x0F;
            if (rs < 8) {
                writeMemory(IO_CONSOLE_OUT, registers[rs]);
            }
            break;
        }
        case OP_IN: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            if (rd < 8) {
                registers[rd] = readIO(IO_CONSOLE_IN);
            }
            break;
        }
        
        // Comparison
        case OP_CMP: {
            uint8_t byte = readMemory(PC++);
            uint8_t rd = (byte >> 4) & 0x0F;
            uint8_t rs = byte & 0x0F;
            if (rd < 8 && rs < 8) {
                bool carry, overflow;
                uint8_t result = aluSub(registers[rd], registers[rs], carry, overflow);
                updateFlags(result, carry, overflow);
            }
            break;
        }
        
        // Control operations
        case OP_NOP:
            PC++;
            break;
        case OP_HLT:
            halted = true;
            break;
        
        default:
            if (verbose) {
                std::cout << "Unknown opcode: 0x" << std::hex 
                          << static_cast<int>(opcode) << std::dec << "\n";
            }
            halted = true;
            break;
    }
}


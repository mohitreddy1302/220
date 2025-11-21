#include "cpu.h"
#include "assembler.h"
#include <iostream>
#include <string>

void printUsage(const char* programName) {
    std::cout << "Usage:\n";
    std::cout << "  " << programName << " assemble <input.asm> <output.bin>\n";
    std::cout << "  " << programName << " run <program.bin> [--verbose]\n";
    std::cout << "  " << programName << " step <program.bin> [--verbose]\n";
    std::cout << "  " << programName << " dump <program.bin> <start> <end>\n";
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printUsage(argv[0]);
        return 1;
    }
    
    std::string command = argv[1];
    
    if (command == "assemble") {
        if (argc < 4) {
            std::cerr << "Error: assemble requires input and output files\n";
            return 1;
        }
        
        Assembler assembler;
        if (assembler.assemble(argv[2], argv[3])) {
            return 0;
        }
        return 1;
    }
    else if (command == "run" || command == "step") {
        if (argc < 3) {
            std::cerr << "Error: run/step requires a program file\n";
            return 1;
        }
        
        bool verbose = (argc >= 4 && std::string(argv[3]) == "--verbose");
        
        CPU cpu;
        if (!cpu.loadFromFile(argv[2])) {
            return 1;
        }
        
        if (command == "step") {
            std::cout << "Stepping through program...\n";
            int stepCount = 0;
            while (!cpu.isHalted() && stepCount < 1000) {
                cpu.step(verbose);
                stepCount++;
            }
            if (stepCount >= 1000) {
                std::cout << "\nStopped after 1000 steps\n";
            }
        } else {
            std::cout << "Running program...\n";
            cpu.run(verbose);
        }
        
        std::cout << "\nFinal state:\n";
        std::cout << "PC: 0x" << std::hex << std::setfill('0') << std::setw(4) << cpu.getPC() << std::dec << "\n";
        std::cout << "SP: 0x" << std::hex << std::setfill('0') << std::setw(4) << cpu.getSP() << std::dec << "\n";
        std::cout << "Flags: 0x" << std::hex << std::setfill('0') << std::setw(2) 
                  << static_cast<int>(cpu.getFlags()) << std::dec << "\n";
        std::cout << "Registers: ";
        for (int i = 0; i < 8; i++) {
            std::cout << "R" << i << "=0x" << std::hex << std::setfill('0') << std::setw(2)
                      << static_cast<int>(cpu.getRegister(i)) << std::dec << " ";
        }
        std::cout << "\n";
        
        return 0;
    }
    else if (command == "dump") {
        if (argc < 5) {
            std::cerr << "Error: dump requires program file, start address, and end address\n";
            return 1;
        }
        
        CPU cpu;
        if (!cpu.loadFromFile(argv[2])) {
            return 1;
        }
        
        uint16_t start = static_cast<uint16_t>(std::stoul(argv[3], nullptr, 0));
        uint16_t end = static_cast<uint16_t>(std::stoul(argv[4], nullptr, 0));
        
        cpu.memoryDump(start, end);
        return 0;
    }
    else {
        std::cerr << "Error: Unknown command '" << command << "'\n";
        printUsage(argv[0]);
        return 1;
    }
}


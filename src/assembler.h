#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

struct Label {
    std::string name;
    uint16_t address;
    bool defined;
};

class Assembler {
public:
    Assembler();
    bool assemble(const std::string& inputFile, const std::string& outputFile);
    
private:
    std::vector<uint8_t> code;
    std::map<std::string, uint16_t> labels;
    std::vector<std::pair<std::string, size_t>> forwardRefs;  // label name, position in code
    
    // Parsing helpers
    std::vector<std::string> tokenize(const std::string& line);
    std::string trim(const std::string& str);
    std::string toUpper(const std::string& str);
    
    // Number parsing
    bool parseNumber(const std::string& str, uint16_t& value);
    bool parseRegister(const std::string& str, uint8_t& reg);
    
    // Instruction encoding
    void emitByte(uint8_t byte);
    void emitWord(uint16_t word);
    
    // Instruction assembly
    bool assembleInstruction(const std::vector<std::string>& tokens, size_t lineNum);
    bool assembleArithmetic(const std::vector<std::string>& tokens);
    bool assembleLogical(const std::vector<std::string>& tokens);
    bool assembleLoadStore(const std::vector<std::string>& tokens);
    bool assembleStack(const std::vector<std::string>& tokens);
    bool assembleBranch(const std::vector<std::string>& tokens);
    bool assembleIO(const std::vector<std::string>& tokens);
    bool assembleControl(const std::vector<std::string>& tokens);
    
    // Label handling
    void addLabel(const std::string& name, uint16_t address);
    void addForwardRef(const std::string& label, size_t position);
    void resolveForwardRefs();
    bool resolveLabel(const std::string& label, uint16_t& address);
};

#endif // ASSEMBLER_H


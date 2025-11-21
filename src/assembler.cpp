#include "assembler.h"
#include "cpu.h"
#include <sstream>
#include <algorithm>
#include <cctype>
#include <vector>

Assembler::Assembler() {
    code.clear();
    labels.clear();
    forwardRefs.clear();
}

std::string Assembler::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t");
    return str.substr(first, (last - first + 1));
}

std::string Assembler::toUpper(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

std::vector<std::string> Assembler::tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::string token;
    bool inQuotes = false;
    bool inCharLiteral = false;
    
    for (size_t i = 0; i < line.length(); i++) {
        char c = line[i];
        
        if (c == '\'' && !inQuotes) {
            inCharLiteral = !inCharLiteral;
            token += c;
        } else if (inCharLiteral) {
            token += c;
        } else if (std::isspace(c)) {
                if (!token.empty()) {
                    // Remove trailing commas
                    while (!token.empty() && token.back() == ',') {
                        token.pop_back();
                    }
                    if (!token.empty()) {
                        // Preserve character literals (e.g., 'a') exactly; uppercase other tokens
                        if (token.size() >= 2 && token.front() == '\'' && token.back() == '\'') {
                            tokens.push_back(token);
                        } else {
                            tokens.push_back(toUpper(token));
                        }
                    }
                    token.clear();
                }
        } else {
            token += c;
        }
    }
    
    // Add last token
    if (!token.empty()) {
        while (!token.empty() && token.back() == ',') {
            token.pop_back();
        }
        if (!token.empty()) {
            // Preserve character literals; uppercase other tokens
            if (token.size() >= 2 && token.front() == '\'' && token.back() == '\'') {
                tokens.push_back(token);
            } else {
                tokens.push_back(toUpper(token));
            }
        }
    }
    
    return tokens;
}

bool Assembler::parseNumber(const std::string& str, uint16_t& value) {
    if (str.empty()) return false;
    
    // Character literal (e.g., 'H', 'a', '\n')
    if (str.length() >= 3 && str[0] == '\'' && str[str.length()-1] == '\'') {
        std::string charStr = str.substr(1, str.length() - 2);
        if (charStr == "\\n") {
            value = 10;  // Newline
        } else if (charStr == "\\t") {
            value = 9;   // Tab
        } else if (charStr == "\\r") {
            value = 13;  // Carriage return
        } else if (charStr == "\\0") {
            value = 0;   // Null
        } else if (charStr.length() == 1) {
            value = static_cast<uint8_t>(charStr[0]);
        } else {
            return false;
        }
        return true;
    }
    
    // Hexadecimal
    if (str.length() > 2 && str.substr(0, 2) == "0X") {
        std::stringstream ss(str.substr(2));
        ss >> std::hex >> value;
        return !ss.fail();
    }
    
    // Decimal
    std::stringstream ss(str);
    ss >> value;
    return !ss.fail();
}

bool Assembler::parseRegister(const std::string& str, uint8_t& reg) {
    if (str.length() < 2 || str[0] != 'R') return false;
    
    std::string numStr = str.substr(1);
    uint16_t num;
    if (!parseNumber(numStr, num) || num >= 8) return false;
    
    reg = static_cast<uint8_t>(num);
    return true;
}

void Assembler::emitByte(uint8_t byte) {
    code.push_back(byte);
}

void Assembler::emitWord(uint16_t word) {
    code.push_back(static_cast<uint8_t>(word & 0xFF));
    code.push_back(static_cast<uint8_t>((word >> 8) & 0xFF));
}

void Assembler::addLabel(const std::string& name, uint16_t address) {
    labels[name] = address;
}

void Assembler::addForwardRef(const std::string& label, size_t position) {
    forwardRefs.push_back({label, position});
}

void Assembler::resolveForwardRefs() {
    for (const auto& ref : forwardRefs) {
        uint16_t address;
        if (resolveLabel(ref.first, address)) {
            // Update the address at the reference position
            code[ref.second] = static_cast<uint8_t>(address & 0xFF);
            code[ref.second + 1] = static_cast<uint8_t>((address >> 8) & 0xFF);
        }
    }
}

bool Assembler::resolveLabel(const std::string& label, uint16_t& address) {
    auto it = labels.find(label);
    if (it != labels.end()) {
        address = it->second;
        return true;
    }
    return false;
}

bool Assembler::assembleArithmetic(const std::vector<std::string>& tokens) {
    if (tokens.size() < 3) return false;
    
    std::string op = tokens[0];
    uint8_t rd, rs;
    uint16_t imm;
    
    if (op == "ADD") {
        if (!parseRegister(tokens[1], rd) || !parseRegister(tokens[2], rs)) return false;
        emitByte(OP_ADD);
        emitByte((rd << 4) | rs);
        return true;
    }
    else if (op == "SUB") {
        if (!parseRegister(tokens[1], rd) || !parseRegister(tokens[2], rs)) return false;
        emitByte(OP_SUB);
        emitByte((rd << 4) | rs);
        return true;
    }
    else if (op == "ADDI") {
        if (!parseRegister(tokens[1], rd) || !parseNumber(tokens[2], imm)) return false;
        emitByte(OP_ADDI);
        emitByte((rd << 4) | 0);
        emitByte(static_cast<uint8_t>(imm & 0xFF));
        return true;
    }
    else if (op == "SUBI") {
        if (!parseRegister(tokens[1], rd) || !parseNumber(tokens[2], imm)) return false;
        emitByte(OP_SUBI);
        emitByte((rd << 4) | 0);
        emitByte(static_cast<uint8_t>(imm & 0xFF));
        return true;
    }
    
    return false;
}

bool Assembler::assembleLogical(const std::vector<std::string>& tokens) {
    if (tokens.size() < 2) return false;
    
    std::string op = tokens[0];
    uint8_t rd, rs;
    
    if (op == "AND") {
        if (tokens.size() < 3 || !parseRegister(tokens[1], rd) || !parseRegister(tokens[2], rs)) return false;
        emitByte(OP_AND);
        emitByte((rd << 4) | rs);
        return true;
    }
    else if (op == "OR") {
        if (tokens.size() < 3 || !parseRegister(tokens[1], rd) || !parseRegister(tokens[2], rs)) return false;
        emitByte(OP_OR);
        emitByte((rd << 4) | rs);
        return true;
    }
    else if (op == "XOR") {
        if (tokens.size() < 3 || !parseRegister(tokens[1], rd) || !parseRegister(tokens[2], rs)) return false;
        emitByte(OP_XOR);
        emitByte((rd << 4) | rs);
        return true;
    }
    else if (op == "NOT") {
        if (!parseRegister(tokens[1], rd)) return false;
        emitByte(OP_NOT);
        emitByte((rd << 4) | 0);
        return true;
    }
    else if (op == "SHL") {
        if (!parseRegister(tokens[1], rd)) return false;
        emitByte(OP_SHL);
        emitByte((rd << 4) | 0);
        return true;
    }
    else if (op == "SHR") {
        if (!parseRegister(tokens[1], rd)) return false;
        emitByte(OP_SHR);
        emitByte((rd << 4) | 0);
        return true;
    }
    
    return false;
}

bool Assembler::assembleLoadStore(const std::vector<std::string>& tokens) {
    if (tokens.size() < 2) return false;
    
    std::string op = tokens[0];
    uint8_t reg;
    uint16_t addr;
    
    if (op == "LDI") {
        if (tokens.size() < 3 || !parseRegister(tokens[1], reg)) return false;
        if (parseNumber(tokens[2], addr)) {
            emitByte(OP_LDI);
            emitByte((reg << 4) | 0);
            emitByte(static_cast<uint8_t>(addr & 0xFF));
            return true;
        }
        // Try as label
        uint16_t labelAddr;
        if (resolveLabel(tokens[2], labelAddr)) {
            emitByte(OP_LDI);
            emitByte((reg << 4) | 0);
            emitByte(static_cast<uint8_t>(labelAddr & 0xFF));
            return true;
        }
        return false;
    }
    else if (op == "LD") {
        if (tokens.size() < 3 || !parseRegister(tokens[1], reg)) return false;
        if (parseNumber(tokens[2], addr)) {
            emitByte(OP_LD);
            emitByte((reg << 4) | 0);
            emitWord(addr);
            return true;
        }
        // Try as label
        uint16_t labelAddr;
        if (resolveLabel(tokens[2], labelAddr)) {
            emitByte(OP_LD);
            emitByte((reg << 4) | 0);
            emitWord(labelAddr);
            return true;
        }
        return false;
    }
    else if (op == "ST") {
        if (tokens.size() < 3 || !parseRegister(tokens[1], reg)) return false;
        if (parseNumber(tokens[2], addr)) {
            emitByte(OP_ST);
            emitByte((0 << 4) | reg);
            emitWord(addr);
            return true;
        }
        // Try as label
        uint16_t labelAddr;
        if (resolveLabel(tokens[2], labelAddr)) {
            emitByte(OP_ST);
            emitByte((0 << 4) | reg);
            emitWord(labelAddr);
            return true;
        }
        return false;
    }
    else if (op == "MOV") {
        if (tokens.size() < 3 || !parseRegister(tokens[1], reg)) return false;
        uint8_t rs;
        if (!parseRegister(tokens[2], rs)) return false;
        emitByte(OP_MOV);
        emitByte((reg << 4) | rs);
        return true;
    }
    
    return false;
}

bool Assembler::assembleStack(const std::vector<std::string>& tokens) {
    if (tokens.size() < 2) return false;
    
    std::string op = tokens[0];
    uint8_t reg;
    
    if (op == "PUSH") {
        if (!parseRegister(tokens[1], reg)) return false;
        emitByte(OP_PUSH);
        emitByte((0 << 4) | reg);
        return true;
    }
    else if (op == "POP") {
        if (!parseRegister(tokens[1], reg)) return false;
        emitByte(OP_POP);
        emitByte((reg << 4) | 0);
        return true;
    }
    
    return false;
}

bool Assembler::assembleBranch(const std::vector<std::string>& tokens) {
    if (tokens.empty()) return false;
    // RET can be handled here with 1 token
    if (tokens[0] == "RET") {
        emitByte(OP_RET);
        emitByte(0);
        emitWord(0);
        return true;
    }
    if (tokens.size() < 2) return false;
    
    std::string op = tokens[0];
    uint16_t addr;
    
    if (op == "JMP") {
        if (parseNumber(tokens[1], addr)) {
            emitByte(OP_JMP);
            emitByte(0);  // Condition byte (unused)
            emitWord(addr);
            return true;
        }
        // Try as label
        uint16_t labelAddr;
        if (resolveLabel(tokens[1], labelAddr)) {
            emitByte(OP_JMP);
            emitByte(0);
            emitWord(labelAddr);
            return true;
        }
        // Forward reference
        emitByte(OP_JMP);
        emitByte(0);
        size_t pos = code.size();
        emitWord(0);  // Placeholder
        addForwardRef(tokens[1], pos);
        return true;
    }
    else if (op == "JZ") {
        if (parseNumber(tokens[1], addr)) {
            emitByte(OP_JZ);
            emitByte(0);
            emitWord(addr);
            return true;
        }
        emitByte(OP_JZ);
        emitByte(0);
        size_t pos = code.size();
        emitWord(0);
        addForwardRef(tokens[1], pos);
        return true;
    }
    else if (op == "JNZ") {
        if (parseNumber(tokens[1], addr)) {
            emitByte(OP_JNZ);
            emitByte(0);
            emitWord(addr);
            return true;
        }
        emitByte(OP_JNZ);
        emitByte(0);
        size_t pos = code.size();
        emitWord(0);
        addForwardRef(tokens[1], pos);
        return true;
    }
    else if (op == "JC") {
        if (parseNumber(tokens[1], addr)) {
            emitByte(OP_JC);
            emitByte(0);
            emitWord(addr);
            return true;
        }
        emitByte(OP_JC);
        emitByte(0);
        size_t pos = code.size();
        emitWord(0);
        addForwardRef(tokens[1], pos);
        return true;
    }
    else if (op == "JNC") {
        if (parseNumber(tokens[1], addr)) {
            emitByte(OP_JNC);
            emitByte(0);
            emitWord(addr);
            return true;
        }
        emitByte(OP_JNC);
        emitByte(0);
        size_t pos = code.size();
        emitWord(0);
        addForwardRef(tokens[1], pos);
        return true;
    }
    else if (op == "CALL") {
        if (parseNumber(tokens[1], addr)) {
            emitByte(OP_CALL);
            emitByte(0);
            emitWord(addr);
            return true;
        }
        emitByte(OP_CALL);
        emitByte(0);
        size_t pos = code.size();
        emitWord(0);
        addForwardRef(tokens[1], pos);
        return true;
    }
    else if (op == "RET") {
        emitByte(OP_RET);
        emitByte(0);
        emitWord(0);
        return true;
    }
    
    return false;
}

bool Assembler::assembleIO(const std::vector<std::string>& tokens) {
    if (tokens.size() < 2) return false;
    
    std::string op = tokens[0];
    uint8_t reg;
    
    if (op == "OUT") {
        if (!parseRegister(tokens[1], reg)) return false;
        emitByte(OP_OUT);
        emitByte((0 << 4) | reg);
        return true;
    }
    else if (op == "IN") {
        if (!parseRegister(tokens[1], reg)) return false;
        emitByte(OP_IN);
        emitByte((reg << 4) | 0);
        return true;
    }
    
    return false;
}

bool Assembler::assembleControl(const std::vector<std::string>& tokens) {
    if (tokens.empty()) return false;
    
    std::string op = tokens[0];
    
    if (op == "NOP") {
        emitByte(OP_NOP);
        emitByte(0);
        return true;
    }
    else if (op == "HLT") {
        emitByte(OP_HLT);
        emitByte(0);
        return true;
    }
    else if (op == "CMP") {
        if (tokens.size() < 3) return false;
        uint8_t rd, rs;
        if (!parseRegister(tokens[1], rd) || !parseRegister(tokens[2], rs)) return false;
        emitByte(OP_CMP);
        emitByte((rd << 4) | rs);
        return true;
    }
    
    return false;
}

bool Assembler::assembleInstruction(const std::vector<std::string>& tokens, size_t lineNum) {
    if (tokens.empty()) return true;  // Empty line
    
    std::string first = tokens[0];
    
    // Check if it's a label
    if (first.back() == ':') {
        std::string labelName = first.substr(0, first.length() - 1);
        addLabel(labelName, static_cast<uint16_t>(code.size()));
        
        // If there are more tokens, assemble the instruction
        if (tokens.size() > 1) {
            std::vector<std::string> remaining(tokens.begin() + 1, tokens.end());
            return assembleInstruction(remaining, lineNum);
        }
        return true;
    }
    
    // Try different instruction categories
    if (assembleArithmetic(tokens)) return true;
    if (assembleLogical(tokens)) return true;
    if (assembleLoadStore(tokens)) return true;
    if (assembleStack(tokens)) return true;
    if (assembleBranch(tokens)) return true;
    if (assembleIO(tokens)) return true;
    if (assembleControl(tokens)) return true;
    
    std::cerr << "Error: Unknown instruction '" << first << "' at line " << lineNum << std::endl;
    return false;
}

bool Assembler::assemble(const std::string& inputFile, const std::string& outputFile) {
    std::ifstream file(inputFile);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << inputFile << std::endl;
        return false;
    }
    
    code.clear();
    labels.clear();
    forwardRefs.clear();
    
    // First pass: collect labels by actually assembling (but not resolving forward refs)
    std::string line;
    size_t lineNum = 0;
    std::vector<std::string> lines;
    
    // Read all lines first
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    
    // First pass: collect labels
    for (const auto& origLine : lines) {
        lineNum++;
        line = trim(origLine);
        
        // Remove comments
        size_t commentPos = line.find(';');
        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }
        line = trim(line);
        if (line.empty()) continue;
        
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        
        // Check for label
        if (tokens[0].back() == ':') {
            std::string labelName = tokens[0].substr(0, tokens[0].length() - 1);
            addLabel(labelName, static_cast<uint16_t>(code.size()));
        }
        
        // Estimate instruction size for label collection
        if (tokens[0].back() != ':' || tokens.size() > 1) {
            std::string op = (tokens[0].back() == ':') ? tokens[1] : tokens[0];
            if (op == "LDI" || op == "ADDI" || op == "SUBI") {
                code.push_back(0);
                code.push_back(0);
                code.push_back(0);
            } else if (op == "LD" || op == "ST" || op == "JMP" || op == "JZ" || op == "JNZ" || 
                       op == "JC" || op == "JNC" || op == "CALL") {
                code.push_back(0);
                code.push_back(0);
                code.push_back(0);
                code.push_back(0);
            } else {
                code.push_back(0);
                code.push_back(0);
            }
        }
    }
    
    // Clear code for actual assembly
    code.clear();
    
    // Second pass: assemble instructions
    lineNum = 0;
    for (const auto& origLine : lines) {
        lineNum++;
        line = trim(origLine);
        
        // Remove comments
        size_t commentPos = line.find(';');
        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }
        line = trim(line);
        if (line.empty()) continue;
        
        std::vector<std::string> tokens = tokenize(line);
        if (!assembleInstruction(tokens, lineNum)) {
            return false;
        }
    }
    
    // Resolve forward references
    resolveForwardRefs();
    
    // Write output file
    std::ofstream out(outputFile, std::ios::binary);
    if (!out.is_open()) {
        std::cerr << "Error: Cannot create output file " << outputFile << std::endl;
        return false;
    }
    
    out.write(reinterpret_cast<const char*>(code.data()), code.size());
    out.close();
    
    std::cout << "Assembled " << code.size() << " bytes to " << outputFile << std::endl;
    return true;
}


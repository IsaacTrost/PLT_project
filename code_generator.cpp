#include "code_generator.hpp"
#include "ir_visitor.hpp"
#include <algorithm>
#include <cstdint>

CodeGenerator::CodeGenerator(ASTNode* ast, ScopeManager&& scopeManager, IRVisitor* irVisitor, const std::vector<FunctionLiveness>& functionLiveness) 
    : ast(ast), scopeManager(std::move(scopeManager)), irVisitor(irVisitor), functionLiveness(functionLiveness) {}

std::string CodeGenerator::generateCode() {
    std::string code = "";
    // for (const auto& function : functionLiveness) {
    //     code += generateFunctionCode(irVisitor->getFunctions()[function.first], function.second);
    // }
    return code;
}
std::string CodeGenerator::load_from_mem(const std::string& reg, Var* variable, int levels_down) {
    if(variable->global) {
        return "\tla " + reg + ", variable_" + std::to_string(variable->uuid) + "\n";
    }
    if(levels_down == 0) {
        if(variable->scope_index >= 0) {
            return "\tlw " + reg + ", " + std::to_string(variable->scope_index * 4 + 4) + "($fp)\n";
        } 
        else {
            return "\tlw " + reg + ", " + std::to_string(variable->scope_index * 12 + 4) + "($fp)\n";
        }
    }
    else {
        std::string code = "\tlw $a2, 8($fp)\n";
        while(levels_down > 1) {
            code += "\tlw $a2, 8($a2)\n";
            levels_down--;
        }
        if(variable->scope_index >= 0) {
            code += "\tlw " + reg + ", " + std::to_string(variable->scope_index * 4 + 4) + "($a2)\n";
        }
        else {
            code += "\tlw " + reg + ", " + std::to_string(variable->scope_index * 12 + 4) + "($a2)\n";
        }
        return code;
    }
}

std::string CodeGenerator::store_to_mem(const std::string& reg, Var* variable, int levels_down) {
    if(variable->global) {
        return "\tla " + reg + ", variable_" + std::to_string(variable->uuid) + "\n";
    }
    if(levels_down == 0) {
        if(variable->scope_index >= 0) {
            return "\tsw " + reg + ", " + std::to_string(variable->scope_index * 4 + 4) + "($fp)\n";
        }
        else {
            return "\tsw " + reg + ", " + std::to_string(variable->scope_index * 12 + 4) + "($fp)\n";
        }
    }
    else {
        std::string code = "\tlw $a2, 8($fp)\n";
        while(levels_down > 1) {
            code += "\tlw $a2, 8($a2)\n";
            levels_down--;
        }
        if(variable->scope_index >= 0) {
            code += "\tsw " + reg + ", " + std::to_string(variable->scope_index * 4 + 4) + "($a2)\n";
        }
        else {
            code += "\tsw " + reg + ", " + std::to_string(variable->scope_index * 12 + 4) + "($a2)\n";
        }
        return code;
    }
}

std::string CodeGenerator::handleSpillRead(Register reg, std::string reg_name) {
    int offset = spilledOffset + 4*spilledRegisters[reg.name];
    if(reg.type == DataType::FLOAT) {
        return "\tl.s " + reg_name + ", " + std::to_string(offset) + "($sp)\n";
    }
    else {
        return "\tlw " + reg_name + ", " + std::to_string(offset) + "($sp)\n";
    }
}
std::string CodeGenerator::handleSpillWrite(Register reg, std::string reg_name) {
    int offset = spilledOffset + 4*spilledRegisters[reg.name];
    if(reg.type == DataType::FLOAT) {
        return "\ts.s " + reg_name + ", " + std::to_string(offset) + "($sp)\n";
    }
    else {
        return "\tsw " + reg_name + ", " + std::to_string(offset) + "($sp)\n";
    }
}

std::string CodeGenerator::generateFunctionCode(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness) {
    std::string code = "";
    std::pair<int, int> regs = generateRegisterMap(lines, liveness, 16, DataType::INT);
    int intregused = regs.first;
    int spilledregs = regs.second;
    regs = generateRegisterMap(lines, liveness, 30, DataType::FLOAT);
    int floatregused = regs.first;
    spilledregs += regs.second;
    registerMap["v0"] = "$v0";


    code += "\taddiu $sp, $sp, -12\n";
    code += "\tsw $a2, 8($sp)\n";
    code += "\tsw $fp, 4($sp)\n";
    code += "\tsw $ra, 0($sp)\n";
    code += "\tmove $fp, $sp\n";
    
    // Find the highest local stack offset (number of locals)
    int maxOffset = -1;
    for (const auto& line : lines) {
        if(dynamic_cast<LoadIrLineMem*>(line) != nullptr) {
            LoadIrLineMem* loadMem = const_cast<LoadIrLineMem*>(dynamic_cast<LoadIrLineMem*>(line));
            if(loadMem->getLevelsDown() == 0 && loadMem->getVariable()->scope_index > maxOffset) {
                maxOffset = loadMem->getVariable()->scope_index;
            }
        }
        if(dynamic_cast<StoreIrLineMem*>(line) != nullptr) {
            StoreIrLineMem* storeMem = const_cast<StoreIrLineMem*>(dynamic_cast<StoreIrLineMem*>(line));
            if(storeMem->getLevelsDown() == 0 && storeMem->getVariable()->scope_index > maxOffset) {
                maxOffset = storeMem->getVariable()->scope_index;
            }
        }
    }
    // Each local is 4 bytes, total size is (maxOffset + 1) * 4
    int localsSize = (maxOffset + 1) * 4;
    if (localsSize > 0) {
        code += "\taddiu $sp, $sp, -" + std::to_string(localsSize) + "\n";
    }

    //Now for pushing the saved regs
    // Drop the stack pointer down by 4 * (intregused + floatregused)
    if (intregused > 0) {
        code += "\taddiu $sp, $sp, -" + std::to_string(4 * (intregused)) + "\n";
    }
    for(int i = 0; i < intregused; ++i) {
        code += "\tsw $s" + std::to_string(i) + ", " + std::to_string(i * 4) + "($sp)\n";
    }

    if (floatregused > 0) {
        code += "\taddiu $sp, $sp, -" + std::to_string(4 * (floatregused)) + "\n";
    }
    for(int i = 0; i < floatregused; ++i) {
        code += "\ts.s $f" + std::to_string(i) + ", " + std::to_string(i * 4) + "($sp)\n";
    }
    // pushing the stack down by the amount of spilled registers
    if(spilledregs > 0) {
        code += "\taddiu $sp, $sp, -" + std::to_string(4 * spilledregs) + "\n";
    }
    spilledOffset = localsSize + 4 * (intregused + floatregused);
    // Generate code for each IR line
    for (size_t i = 0; i < lines.size(); ++i) {
        code += generateIRLineCode(lines[i], liveness.liveness[i], i);
    }

    // epilogue
    // decrementing the stack pointer by the amount of spilled registers
    if(spilledregs > 0) {
        code += "\taddiu $sp, $sp, " + std::to_string(4 * spilledregs) + "\n";
    }
    // popping the saved regs back to where they should be in memory
    for(int i = 0; i < floatregused; ++i) {
        code += "\tl.s $f" + std::to_string(i) + ", " + std::to_string(i * 4) + "($sp)\n";
    }
    for(int i = 0; i < intregused; ++i) {
        code += "\tlw $s" + std::to_string(i) + ", " + std::to_string(i * 4 + 4 * floatregused) + "($sp)\n";
    }
    code += "\tmove $sp, $fp\n";
    code += "\tlw $ra, 0($sp)\n";
    code += "\tlw $fp, 4($sp)\n";
    code += "\tjr $ra\n";
    return code;
}


int extractIndex(const std::string& name) {
    // Checking to ensure the first character is a 't'
    if (name.empty() || name[0] != 't') {
        return -1;
    }
    return std::stoi(name.substr(1));
}

std::pair<int, int> CodeGenerator::generateRegisterMap(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness, int k, DataType typey) {
    int intregused = 0;
    int spilledregs = 0;

    std::vector<bool> inGraph;
    std::vector<std::vector<int>> interferenceGraph;
    std::vector<int> colors;
    std::vector<std::string> regss;
    std::set<std::string> using_regs;
    
    // Iterate through IR lines and identify virtual registerif(valid_color > k && valid_color < k + floatk && valid_color - k - 16 > floatregused) {
    for (const auto& line : lines) {
        for (const auto& operand : line->operands) {
            if (operand.name.find("t") != std::string::npos && (operand.type == typey || (typey == DataType::INT && operand.type == DataType::BOOL))) {
                if (using_regs.find(operand.name) != using_regs.end()) {
                    continue;
                }
                using_regs.insert(operand.name);
                int index = regss.size();
                regss.push_back(operand.name);
                inGraph.push_back(true);
                interferenceGraph.push_back(std::vector<int>());
                colors.push_back(-1);
            }
        }
    }
    
    // Loop over functionLiveness to process liveness data for each function
    for (size_t i = 0; i < liveness.lines.size(); ++i) {
        const LivenessInfo& info = liveness.liveness[i];
        
        // Process liveIn set - add edges between all pairs
        std::vector<std::string> liveInVec(info.liveIn.begin(), info.liveIn.end());
        for (size_t j = 0; j < liveInVec.size(); ++j) {
            int index = extractIndex(liveInVec[j]);
            if (index == -1) {
                continue;
            }
            for (size_t k = j + 1; k < liveInVec.size(); ++k) {
                int index2 = extractIndex(liveInVec[k]);
                if (index2 == -1) {
                    continue;
                }
                // Checking each direction to see if there already is an edge
                if(std::find(interferenceGraph[index].begin(), interferenceGraph[index].end(), index2) == interferenceGraph[index].end()) {
                    interferenceGraph[index].push_back(index2);
                }
                if(std::find(interferenceGraph[index2].begin(), interferenceGraph[index2].end(), index) == interferenceGraph[index2].end()) {
                    interferenceGraph[index2].push_back(index);
                }
            }
        }
        
        // Process liveOut set - add edges between all pairs
        std::vector<std::string> liveOutVec(info.liveOut.begin(), info.liveOut.end());
        for (size_t j = 0; j < liveOutVec.size(); ++j) {
            int index = extractIndex(liveOutVec[j]);
            if (index == -1) {
                continue;
            }
            for (size_t k = j + 1; k < liveOutVec.size(); ++k) {
                int index2 = extractIndex(liveOutVec[k]);
                if (index2 == -1) {
                    continue;
                }
                // Checking each direction to see if there already is an edge
                if(std::find(interferenceGraph[index].begin(), interferenceGraph[index].end(), index2) == interferenceGraph[index].end()) {
                    interferenceGraph[index].push_back(index2);
                }
                if(std::find(interferenceGraph[index2].begin(), interferenceGraph[index2].end(), index) == interferenceGraph[index2].end()) {
                    interferenceGraph[index2].push_back(index);
                }
            }
        }
              
    }
    for(int i = 0; i < k; ++i) {
        colors.push_back(i);
        inGraph.push_back(true);
        interferenceGraph.push_back(std::vector<int>());
    }
    
    
    // For any vertex that is in the livein set of a function call. we need to add interference edges between it and regs k=0 through k=7
    for (size_t i = 0; i < liveness.lines.size(); ++i) {
        const LivenessInfo& info = liveness.liveness[i];
        // Check if line at index i is a function casrcll by dynamic_cast (works if polymorphic and RTTI enabled)
        if (i < liveness.lines.size() && liveness.lines[i]) {
            IRLine* line = liveness.lines[i];
            // Try dynamic_cast to CallIRLine*
            // Note: This requires IRLine to be polymorphic (at least one virtual method)
            if (dynamic_cast<CallIRLine*>(line) != nullptr || dynamic_cast<PrintIRLine*>(line) != nullptr) {
                for(const auto& reg : info.liveIn) {
                    int index = extractIndex(reg);
                    if (index == -1) {
                        continue;
                    }
                    int size = interferenceGraph.size()-k;
                    for(int j = size; j < size+k/2; ++j) {
                        if(std::find(interferenceGraph[index].begin(), interferenceGraph[index].end(), j) == interferenceGraph[index].end()) {
                            interferenceGraph[index].push_back(j);
                        }
                        if(std::find(interferenceGraph[j].begin(), interferenceGraph[j].end(), index) == interferenceGraph[j].end()) {
                            interferenceGraph[j].push_back(index);
                        }
                    }
                    
                }
            }
        }
    }
    std::vector<int> stack;
    while(true) {
        int highest_degree = 0;
        int highest_degree_index = -1;
        for(int i = 0; i < interferenceGraph.size()-k; ++i) {
            if(inGraph[i]) {
                int live_edges = 0;
                for(int j = 0; j < interferenceGraph[i].size(); ++j) {
                    if(inGraph[interferenceGraph[i][j]]) {
                        live_edges++;
                    }
                }
                if(live_edges > highest_degree) {
                    highest_degree = live_edges;
                    highest_degree_index = i;
                }
                if(live_edges < k) {
                    stack.push_back(i);
                    inGraph[i] = false;
                    break;
                }
            }

        }
        // we gotta spill
        if(highest_degree_index == -1) {
            break;
        }
        inGraph[highest_degree_index] = false;
        colors[highest_degree_index] = -1;
    }
    // Popping back down the stack
    while(!stack.empty()) {
        int index = stack.back();
        stack.pop_back();
        // Make a k wide vector of valid colors
        std::vector<bool> validColors(k, true);
        for (int i = 0; i < interferenceGraph[index].size(); ++i) {
            if(!inGraph[interferenceGraph[index][i]]) {
                continue;
            }
            int neighbor = interferenceGraph[index][i];
            int neighbor_color = colors[neighbor];
            if (neighbor_color >= 0 && neighbor_color < k) {
                validColors[neighbor_color] = false;
            }
            else if(neighbor_color == -1) {
                continue;
            }
            else {
                throw std::runtime_error("Invalid color assignment in graph coloring: unexpected neighbor color value: " + std::to_string(neighbor_color));
            }
        }
        // Find the first valid color
        int valid_color = -1;
        for(int i = 0; i < k; ++i) {
            if(validColors[i]) {
                valid_color = i;
                break;
            }
        }
        if(valid_color == -1) {
            throw std::runtime_error("No valid color found for vertex: " + std::to_string(index));
        }
        if(valid_color - (k-8) > intregused && valid_color < k) {
            intregused = valid_color - (k-8);
        }
        if(valid_color >= k) {
            throw std::runtime_error("Invalid color assignment in graph coloring: unexpected color value: " + std::to_string(valid_color));
        }
        colors[index] = valid_color;
        inGraph[index] = true;
    }
    // Writing it to the register map
    for(int i = 0; i < colors.size()-k; ++i) {
        if(colors[i] == -1) {
            spilledRegisters[regss[i]] = spilledregs;
            spilledregs++;
            registerMap[regss[i]] = "spilled";
            continue;
        }
        if(typey == DataType::FLOAT) {
            registerMap[regss[i]] = "$f" + std::to_string(colors[i]);
        }
        else {
            if(colors[i] < 8) {
                registerMap[regss[i]] = "$t" + std::to_string(colors[i]);
            }
            else {
                registerMap[regss[i]] = "$s" + std::to_string(colors[i] - 8);
            }
        }
    }
    return std::make_pair(intregused, spilledregs);
}

// Dispatcher function for IR line code generation
std::string CodeGenerator::generateIRLineCode(IRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    if (auto* loadLine = dynamic_cast<LoadIRLine*>(line)) {
        return handleLoadIRLine(loadLine, liveness, lineIndex);
    } else if (auto* loadMemLine = dynamic_cast<LoadIrLineMem*>(line)) {
        return handleLoadIrLineMem(loadMemLine, liveness, lineIndex);
    } else if (auto* storeLine = dynamic_cast<StoreIRLine*>(line)) {
        return handleStoreIRLine(storeLine, liveness, lineIndex);
    } else if (auto* storeMemLine = dynamic_cast<StoreIrLineMem*>(line)) {
        return handleStoreIrLineMem(storeMemLine, liveness, lineIndex);
    } else if (auto* printLine = dynamic_cast<PrintIRLine*>(line)) {
        return handlePrintIRLine(printLine, liveness, lineIndex);
    } else if (auto* branchLine = dynamic_cast<BIRLine*>(line)) {
        return handleBIRLine(branchLine, liveness, lineIndex);
    } else if (auto* jumpLine = dynamic_cast<JIRLine*>(line)) {
        return handleJIRLine(jumpLine, liveness, lineIndex);
    } else if (auto* callLine = dynamic_cast<CallIRLine*>(line)) {
        return handleCallIRLine(callLine, liveness, lineIndex);
    } else if (auto* mathLine = dynamic_cast<MathIRLine*>(line)) {
        return handleMathIRLine(mathLine, liveness, lineIndex);
    } else if (auto* cvtLine = dynamic_cast<CvtIntToFloatIRLine*>(line)) {
        return handleCvtIntToFloatIRLine(cvtLine, liveness, lineIndex);
    } else if (auto* labelLine = dynamic_cast<LabelIRLine*>(line)) {
        return handleLabelIRLine(labelLine, liveness, lineIndex);
    }
    return ""; // Unknown IR line type
}

// Skeleton handlers for each IR line type
std::string CodeGenerator::handleLoadIRLine(LoadIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    Register dst = line->operands[0];
    Register src = line->operands[1];
    if(dst.type == DataType::FLOAT && src.type == DataType::FLOAT) {
        std::string code = "";
        std::string src_reg = registerMap[src.name];
        std::string dst_reg = registerMap[dst.name];
        if(registerMap[src.name] == "spilled") {
            code += handleSpillRead(dst, "$f31");
            src_reg = "$f31";
        }
        if(registerMap[dst.name] == "spilled") {
            dst_reg = "$f31";
        }
        code += "\tmov.s " + dst_reg + ", " + src_reg + "\n";
        if(registerMap[dst.name] == "spilled") {
            code += handleSpillWrite(dst, "$f31");
        }
        return code;
    }
    if(src.is_immediate) {
        if(dst.type == DataType::FLOAT) {
            // Convert float to its int bit representation, then cast to decimal
            union { float f; uint32_t i; } u;
            u.f = src.immediate.float_value;
            std::string dst_reg = registerMap[dst.name];
            if(registerMap[dst.name] == "spilled") {
                dst_reg = "$f31";
            }
            std::string code = "\tli $a3, " + std::to_string(u.i) + "\n";
            code += "\tmtc1 $a3, " + dst_reg + "\n";
            if(registerMap[dst.name] == "spilled") {
                code += handleSpillWrite(dst, "$f31");
            }
            return code;
        }
        else {
            std::string dst_reg = registerMap[dst.name];
            if(registerMap[dst.name] == "spilled") {
                dst_reg = "$a1";
            }
            std::string code = "\tli " + dst_reg + ", " + std::to_string(src.immediate.int_value) + "\n";
            if(registerMap[dst.name] == "spilled") {
                code += handleSpillWrite(dst, "$a1");
            }
            return code;
        }
    }
    if(dst.type == DataType::FLOAT || src.type == DataType::FLOAT) {
        throw std::runtime_error("Invalid type for load instruction, one float and one nonfloat: " + dst.name + " " + src.name);
    }
    else {
        std::string dst_reg = registerMap[dst.name];
        std::string src_reg = registerMap[src.name];
        std::string code = "";
        if(registerMap[dst.name] == "spilled") {
            dst_reg = "$a1";
        }
        if(registerMap[src.name] == "spilled") {
            code += handleSpillRead(src, "$a1");
            src_reg = "$a1";
        }
        code += "\tmove " + dst_reg + ", " + src_reg + "\n";
        if(registerMap[dst.name] == "spilled") {
            code += handleSpillWrite(dst, "$a1");
        }
        return code;
    }
}

std::string CodeGenerator::handleLoadIrLineMem(LoadIrLineMem* line, const LivenessInfo& liveness, size_t lineIndex) {
    Register dst = line->operands[0];
    Var* variable = line->getVariable();
    int levels_down = line->getLevelsDown();
    std::string dst_reg = registerMap[dst.name];
    if(registerMap[dst.name] == "spilled") {
        dst_reg = "$a1";
    }
    std::string code = load_from_mem(dst_reg, variable, levels_down);
    if(registerMap[dst.name] == "spilled") {
        code += handleSpillWrite(dst, "$a1");
    }
    return code;
}

std::string CodeGenerator::handleStoreIRLine(StoreIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    // TODO: Implement store instruction (register to register)
    throw std::runtime_error("Store instruction (register to register) not implemented");
    Register dst = line->operands[0];
    Register src = line->operands[1];
    std::string dst_reg = registerMap[dst.name];
    std::string src_reg = registerMap[src.name];
    std::string code = "";
    if(registerMap[dst.name] == "spilled") {
        dst_reg = "$a1";
    }
    if(registerMap[src.name] == "spilled") {
        code += handleSpillRead(src, "$a1");
        src_reg = "$a1";
    }
}

std::string CodeGenerator::handleStoreIrLineMem(StoreIrLineMem* line, const LivenessInfo& liveness, size_t lineIndex) {
    // TODO: Implement store to memory instruction
    Var* variable = line->getVariable();
    Register src = line->operands[1];
    int levels_down = line->getLevelsDown();
    std::string src_reg = registerMap[src.name];
    std::string code = "";
    if(registerMap[src.name] == "spilled") {
        code += handleSpillRead(src, "$a1");
        src_reg = "$a1";
    }
    code += store_to_mem(src_reg, variable, levels_down);
    return code;
}

std::string CodeGenerator::handlePrintIRLine(PrintIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    Register src = line->operands[0];
    std::string src_reg = registerMap[src.name];
    std::string code = "";
    if(src.type == DataType::FLOAT) {
        if(registerMap[src.name] == "spilled") {
            code += handleSpillRead(src, "$f12");
            src_reg = "$f12";
        }
        else{
            code += "\tmov.s $f12, " + src_reg + "\n";
        }
        code += "\tli $v0, 2\n";
        code += "\tsyscall\n";
    }
    else if(src.type == DataType::INT) {
        if(registerMap[src.name] == "spilled") {
            code += handleSpillRead(src, "$a0");
            src_reg = "$a0";
        }
        else{
            code += "\tmove $a0, " + src_reg + "\n";
        }
        code += "\tli $v0, 1\n";
        code += "\tsyscall\n";
    }
    else if(src.type == DataType::BOOL) {
        if(registerMap[src.name] == "spilled") {
            code += handleSpillRead(src, "$a0");
            src_reg = "$a1";
        }
        //generate the mips to check if it is a 0, if it is, we print a 0, otherwise we print a 1
        std::string code = "\tsltu $a0, $zero, " + src_reg + "\n";
        code += "\tli $v0, 1\n";
        code += "\tsyscall\n";
    }
    else{
        throw std::runtime_error("Invalid type for print instruction: " + src.name);
    }
    return code;
}

std::string CodeGenerator::handleBIRLine(BIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    Register src = line->operands[0];
    std::string src_reg = registerMap[src.name];
    std::string code = "";
    if(src.type == DataType::FLOAT) {
        throw std::runtime_error("Invalid type for branch instruction: " + op1.name);
    }
    if(registerMap[src.name] == "spilled") {
        code += handleSpillRead(src, "$a1");
        src_reg = "$a1";
    }
    if(line->getIsEqual()) {
        code += "\tbeq " + src_reg + ", $zero, " + line->getTargetLabel() + "\n";
    }
    else {
        code += "\tbne " + src_reg + ", $zero, " + line->getTargetLabel() + "\n";
    }
    return code;
}

std::string CodeGenerator::handleJIRLine(JIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    std::string code = "\tj " + line->getTargetLabel() + "\n";
    return code;
}

std::string CodeGenerator::handleCallIRLine(CallIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    // TODO: Implement function call instruction
    (void)line;
    (void)liveness;
    (void)lineIndex;
    return "";
}

std::string CodeGenerator::handleMathIRLine(MathIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    // TODO: Implement math instruction (+, -, *, /)
    (void)line;
    (void)liveness;
    (void)lineIndex;
    return "";
}

std::string CodeGenerator::handleCvtIntToFloatIRLine(CvtIntToFloatIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    // TODO: Implement int to float conversion instruction
    (void)line;
    (void)liveness;
    (void)lineIndex;
    return "";
}

std::string CodeGenerator::handleLabelIRLine(LabelIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    std::string code = line->getLabelName() + ": ";
    return code;
}
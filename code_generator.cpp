#include "code_generator.hpp"
#include "ir_visitor.hpp"
#include <algorithm>
#include <cstdint>
#include <climits>
#include <map>

CodeGenerator::CodeGenerator(ASTNode* ast, ScopeManager&& scopeManager, IRVisitor* irVisitor, const std::vector<FunctionLiveness>& functionLiveness) 
    : ast(ast), scopeManager(std::move(scopeManager)), irVisitor(irVisitor), functionLiveness(functionLiveness) {}

std::string CodeGenerator::generateCode() {
    std::string code = "";
    
    code += ".data\n";
    code += "_main_has_params_msg: .asciiz \"Runtime Error: Invalid definition of 'main'\\n\"\n";
    code += "_main_not_int_return_msg: .asciiz \"Runtime Error: Invalid return type for 'main'\\n\"\n";
    code += "_division_by_zero_msg: .asciiz \"Runtime Error: Division by zero\\n\"\n";
    code += "_missing_main_msg: .asciiz \"Runtime Error: Missing main function\\n\"\n";
    code += "_new_line_msg: .asciiz \"\\n\"\n";
    // Add all global variables (non-function-scope) as MIPS labels in the .data segment
    std::string main_inserts = "";
    // Create optimizer for liveness analysis of global variables
    IROptimizer optimizer;
    
    // Collect all global variable IR lines that need code generation (for register allocation)
    std::vector<IRLine*> allGlobalIRLines;
    for (const auto& globalVarEntry : irVisitor->getGlobalVariables()) {
        // Collect IR lines that need code generation (skip simple cases)
        if (globalVarEntry.second.size() > 2 || 
            (globalVarEntry.second.size() == 2 && 
             !dynamic_cast<LoadIRLine*>(globalVarEntry.second[0]) &&
             !(dynamic_cast<MathIRLine*>(globalVarEntry.second[0]) && 
               dynamic_cast<MathIRLine*>(globalVarEntry.second[0])->instruction == "-"))) {
            // Include all IR lines starting from index 0 for complex cases
            for (size_t i = 0; i < globalVarEntry.second.size(); ++i) {
                // Skip LabelIRLine as it will be handled separately
                if (!dynamic_cast<LabelIRLine*>(globalVarEntry.second[i])) {
                    allGlobalIRLines.push_back(globalVarEntry.second[i]);
                }
            }
        }
    }
    
    // Generate liveness analysis and register allocation for all global variable IR lines
    FunctionLiveness globalLiveness;
    if (!allGlobalIRLines.empty()) {
        globalLiveness = optimizer.analyzeLiveness(allGlobalIRLines);
        // Set up register allocation for global variables
        registerMap.clear();
        spilledRegisters.clear();
        registerMap["v0"] = "$v0";
        registerMap["f0"] = "$f0";
        (void)generateRegisterMap(allGlobalIRLines, globalLiveness, 16, DataType::INT);
        (void)generateRegisterMap(allGlobalIRLines, globalLiveness, 30, DataType::FLOAT);
    }
    
    // Track index in allGlobalIRLines for liveness lookup
    size_t globalIRIndex = 0;
    
    for (const auto& globalVarEntry : irVisitor->getGlobalVariables()) {
        if(globalVarEntry.second.size() == 2){
        //checking that the first instruction is a load, if not were just going to throw.
            if(dynamic_cast<LoadIRLine*>(globalVarEntry.second[0]) != nullptr) {
                if(globalVarEntry.second[0]->operands[0].type == DataType::INT) {
                    code += (*globalVarEntry.first->name) + ": .word " + globalVarEntry.second[0]->operands[1].name + "\n";
                }
                else if(globalVarEntry.second[0]->operands[0].type == DataType::FLOAT) {
                    code += (*globalVarEntry.first->name) + ": .float " + globalVarEntry.second[0]->operands[1].name + "\n";
                }
                else if(globalVarEntry.second[0]->operands[0].type == DataType::BOOL) {
                    code += (*globalVarEntry.first->name) + ": .word " + globalVarEntry.second[0]->operands[1].name + "\n";
                }
                else {
                    throw std::runtime_error("Invalid type for global variable: " + globalVarEntry.second[0]->operands[0].name);
                }
            }
            else if(dynamic_cast<MathIRLine*>(globalVarEntry.second[0]) != nullptr) {
                MathIRLine* mathLine = dynamic_cast<MathIRLine*>(globalVarEntry.second[0]);
                if(mathLine->instruction == "-") {
                    if(mathLine->operands[0].type == DataType::INT) {
                        code += (*globalVarEntry.first->name) + ": .word -" + mathLine->operands[2].name + "\n";
                    }
                    else if(mathLine->operands[0].type == DataType::FLOAT) {
                        code += (*globalVarEntry.first->name) + ": .float -" + mathLine->operands[2].name + "\n";
                    }
                }
                else {
                    code += (*globalVarEntry.first->name) + ": .word 0\n";
                    // Generate code for this global variable's IR lines using the pre-computed liveness
                    // Include all IR lines starting from index 0 for complex cases
                    for (size_t i = 0; i < globalVarEntry.second.size(); ++i) {
                        // Skip LabelIRLine as it will be handled separately
                        if (dynamic_cast<LabelIRLine*>(globalVarEntry.second[i])) {
                            continue;
                        }
                        if (globalIRIndex < globalLiveness.liveness.size()) {
                            main_inserts += generateIRLineCode(globalVarEntry.second[i], globalLiveness.liveness[globalIRIndex], globalIRIndex);
                        } else {
                            main_inserts += generateIRLineCode(globalVarEntry.second[i], LivenessInfo(), globalIRIndex);
                        }
                        globalIRIndex++;
                    }
                }
            }
            else {
                code += (*globalVarEntry.first->name) + ": .word 0\n";
                // Generate code for this global variable's IR lines using the pre-computed liveness
                // Include all IR lines starting from index 0 for complex cases
                for (size_t i = 0; i < globalVarEntry.second.size(); ++i) {
                    // Skip LabelIRLine as it will be handled separately
                    if (dynamic_cast<LabelIRLine*>(globalVarEntry.second[i])) {
                        continue;
                    }
                    if (globalIRIndex < globalLiveness.liveness.size()) {
                        main_inserts += generateIRLineCode(globalVarEntry.second[i], globalLiveness.liveness[globalIRIndex], globalIRIndex);
                    } else {
                        main_inserts += generateIRLineCode(globalVarEntry.second[i], LivenessInfo(), globalIRIndex);
                    }
                    globalIRIndex++;
                }
            }    
        }
        else {
            code += (*globalVarEntry.first->name) + ": .word 0\n";
            // Generate code for this global variable's IR lines using the pre-computed liveness
            // Include all IR lines starting from index 0 for complex cases
            for (size_t i = 0; i < globalVarEntry.second.size(); ++i) {
                // Skip LabelIRLine as it will be handled separately
                if (dynamic_cast<LabelIRLine*>(globalVarEntry.second[i])) {
                    continue;
                }
                if (globalIRIndex < globalLiveness.liveness.size()) {
                    main_inserts += generateIRLineCode(globalVarEntry.second[i], globalLiveness.liveness[globalIRIndex], globalIRIndex);
                } else {
                    main_inserts += generateIRLineCode(globalVarEntry.second[i], LivenessInfo(), globalIRIndex);
                }
                globalIRIndex++;
            }
        }
    }

    // Get functions from IR visitor
    const auto& functions = irVisitor->getFunctions();
    
    // Generate code for each function
    code += ".text\n";
    bool main_found = false;
    for (size_t i = 0; i < functions.size(); ++i) {
        if(*functions[i].first->name == "main") {
            main_found = true;
            code += ".globl main\n";\
            
            if(functions[i].first->param_list->size() > 0) {
                code += "main:\n";
                code += "\tj _main_has_params\n";
                break;
            }
            if(functions[i].first->type != DataType::INT) {
                code += "main:\n";
                code += "\tj _main_not_int_return\n";
                break;
            }
            if(!(scopeManager.getVar(functions[i].first).first)->global) {
                code = ".data\n";
                code += "_main_not_top_level_msg: .asciiz \"Runtime Error: Missing main function at top level\\n\"\n";
                code += "_main_has_params_msg: .asciiz \"Runtime Error: Invalid definition of ‘main’\\n\"\n";
                code += "_main_not_int_return_msg: .asciiz \"Runtime Error: Invalid return type for ‘main’\\n\"\n";
                code += "_division_by_zero_msg: .asciiz \"Runtime Error: Division by zero\\n\"\n";
                code += "_missing_main_msg: .asciiz \"Runtime Error: Missing main function\\n\"\n";
                code += "_new_line_msg: .asciiz \"\\n\"\n";
                code += ".text\n";
                code += ".globl main\n";
                code += "main:\n";
                code += "\tj _main_not_top_level\n";
                code += "_main_not_top_level:\n";
                code += "\tli $v0, 4\n";
                code += "\tla $a0, _main_not_top_level_msg\n";
                code += "\tsyscall\n";
                code += "\n";
                code += "\tli $v0, 10\n";
                code += "\tsyscall\n";
                break;
            }
            code += "main:\n";
            // Save $ra in a temporary register before global variable initialization
            // This is needed because global init code may call functions (via jal) which overwrites $ra
            // We'll restore it before main's prologue runs
            if (!main_inserts.empty()) {
                code += "\tmove $t9, $ra\n";  // Save $ra in $t9 (temporary register)
            }
            code += main_inserts;
            // Restore $ra before main's prologue runs (which will save it properly on the stack)
            if (!main_inserts.empty()) {
                code += "\tmove $ra, $t9\n";  // Restore $ra from $t9
            }
        }
        if (i < functionLiveness.size()) {
            code += generateFunctionCode(functions[i].second, functionLiveness[i]);
        } else {
            // If no liveness info available, create empty liveness
            FunctionLiveness emptyLiveness;
            emptyLiveness.lines = functions[i].second;
            emptyLiveness.liveness.resize(functions[i].second.size());
            code += generateFunctionCode(functions[i].second, emptyLiveness);
        }
    }
    
    if(!main_found) {
        code += ".globl main\n";
        code += "main:\n";
        code += "\tj _missing_main\n";
    }
    code += "_main_has_params:\n";
    code += "\tli $v0, 4\n";
    code += "\tla $a0, _main_has_params_msg\n";
    code += "\tsyscall\n";
    code += "\n";
    code += "\tli $v0, 10\n";
    code += "\tsyscall\n";
    
    code += "_main_not_int_return:\n";
    code += "\tli $v0, 4\n";
    code += "\tla $a0, _main_not_int_return_msg\n";
    code += "\tsyscall\n";
    code += "\n";
    code += "\tli $v0, 10\n";
    code += "\tsyscall\n";
    
    code += "_division_by_zero:\n";
    code += "\tli $v0, 4\n";
    code += "\tla $a0, _division_by_zero_msg\n";
    code += "\tsyscall\n";
    code += "\n";
    code += "\tli $v0, 10\n";
    code += "\tsyscall\n";

    code += "_missing_main:\n";
    code += "\tli $v0, 4\n";
    code += "\tla $a0, _missing_main_msg\n";
    code += "\tsyscall\n";
    code += "\n";
    code += "\tli $v0, 10\n";
    code += "\tsyscall\n";
    return code;
}
std::string CodeGenerator::load_from_mem(const std::string& reg, Var* variable, int levels_down) {
    
    if(variable == nullptr) {
        throw std::runtime_error("load_from_mem: variable is null");
    }
    // Validate name is reasonable (not corrupted) for all variables
    if(variable->name.size() > 1000) {
        throw std::runtime_error("load_from_mem: variable name appears corrupted (size: " + std::to_string(variable->name.size()) + ")");
    }
    if(variable->global) {
        return "\tlw " + reg + ", " + variable->name + "\n";
    }
    std::string instr = "\tlw ";
    if(variable->typey == DataType::FLOAT) {
        instr = "\tlwc1 ";
    }
    if(levels_down == -1) {
        // For function parameters, extract index from variable name (e.g., "arg0" -> 0, "arg1" -> 1)
        // Parameters are at positive offsets from $fp (above saved frame: $ra at 0, $fp at 4, $a2 at 8)
        // So first param is at 12($fp), second at 16($fp), etc.
        int argIndex = 0;
        if(variable->name.size() > 3 && variable->name.substr(0, 3) == "arg") {
            try {
                argIndex = std::stoi(variable->name.substr(3));
            } catch(...) {
                // If parsing fails, fall back to scope_index
                argIndex = -(variable->scope_index + 1);
            }
        } else {
            // Fall back to scope_index calculation for parameters
            argIndex = -(variable->scope_index + 1);
        }
        // Parameters are at offset 12 + (argIndex * 4) from $fp
        return instr + reg + ", " + std::to_string(12 + argIndex * 4) + "($fp)\n";
    }
    if(levels_down == 0) {
        if(variable->scope_index >= 0) {
            return instr + reg + ", -" + std::to_string(variable->scope_index * 4 + 4) + "($fp)\n";
        } 
        else {
            return instr + reg + ", " + std::to_string(variable->scope_index * -4 + 12) + "($fp)\n";
        }
    }
    else {
        std::string code = "lw $a2, 8($fp)\n";
        while(levels_down > 1) {
            code += "lw $a2, 8($a2)\n";
            levels_down--;
        }
        if(variable->scope_index >= 0) {
            code += instr + reg + ", -" + std::to_string(variable->scope_index * 4 + 4) + "($a2)\n";
        }
        else {
            code += instr + reg + ", " + std::to_string(variable->scope_index * -4 + 12) + "($a2)\n";
        }
        return code;
    }
}

std::string CodeGenerator::store_to_mem(const std::string& reg, Var* variable, int levels_down) {
     
    if(variable == nullptr) {
        throw std::runtime_error("store_to_mem: variable is null");
    }
    // Validate name is reasonable (not corrupted) for all variables
    if(variable->name.size() > 1000) {
        throw std::runtime_error("store_to_mem: variable name appears corrupted (size: " + std::to_string(variable->name.size()) + ")");
    }
    std::string instr = "\tsw ";
    if(variable->typey == DataType::FLOAT) {
        instr = "\tswc1 ";
    }
    if(variable->global) {
        return instr + reg + ", " + variable->name + "\n";
    }
    if(levels_down == -1) {
        // For function arguments, extract index from variable name (e.g., "arg0" -> 0, "arg1" -> 1)
        // Arguments are stored at offsets 0, 4, 8, ... from $sp before stack adjustment
        int argIndex = 0;
        if(variable->name.size() > 3 && variable->name.substr(0, 3) == "arg") {
            argIndex = std::stoi(variable->name.substr(3));
            
        } else {
            // Fall back to scope_index calculation for parameters
            argIndex = -(variable->scope_index + 1);
        }
        return instr + reg + ", " + std::to_string((argIndex) * -4 - 4) + "($sp)\n";
    }
    if(levels_down == 0) {
        if(variable->scope_index >= 0) {
            return instr + reg + ", -" + std::to_string(variable->scope_index * 4 + 4) + "($fp)\n";
        }
        else {
            return instr + reg + ", " + std::to_string(variable->scope_index * -4 + 12) + "($fp)\n";
        }
    }
    else {
        std::string code = "\tlw $a2, 8($fp)\n";
        while(levels_down > 1) {
            code += "\tlw $a2, 8($a2)\n";
            levels_down--;
        }
        if(variable->scope_index >= 0) {
            code += instr + reg + ", -" + std::to_string(variable->scope_index * 4 + 4) + "($a2)\n";
        }
        else {
            code += instr + reg + ", " + std::to_string(variable->scope_index * -4 + 12) + "($a2)\n";
        }
        return code;
    }
}

std::string CodeGenerator::handleSpillRead(Register reg, std::string reg_name) {
    if (spilledRegisters.find(reg.name) == spilledRegisters.end()) {
        throw std::runtime_error("handleSpillRead: register " + reg.name + " not found in spilledRegisters");
    }
    int offset = spilledOffset + 4*spilledRegisters[reg.name];

    if(reg.type == DataType::FLOAT) {
        return "\tlwc1 " + reg_name + ", " + std::to_string(offset) + "($sp)\n";
    }
    else {
        return "\tlw " + reg_name + ", " + std::to_string(offset) + "($sp)\n";
    }
}
std::string CodeGenerator::handleSpillWrite(Register reg, std::string reg_name) {
    if (spilledRegisters.find(reg.name) == spilledRegisters.end()) {
        throw std::runtime_error("handleSpillWrite: register " + reg.name + " not found in spilledRegisters");
    }
    int offset = spilledOffset + 4*spilledRegisters[reg.name];
    if(reg.type == DataType::FLOAT) {
        return "\tswc1 " + reg_name + ", " + std::to_string(offset) + "($sp)\n";
    }
    else {
        return "\tsw " + reg_name + ", " + std::to_string(offset) + "($sp)\n";
    }
}

std::string CodeGenerator::generateFunctionCode(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness) {
    std::string code = "";
    registerMap.clear();
    spilledRegisters.clear();
    std::pair<int, int> regs = generateRegisterMap(lines, liveness, 16, DataType::INT);
    int intregused = regs.first;
    int spilledregs = regs.second;
    regs = generateRegisterMap(lines, liveness, 30, DataType::FLOAT);
    int floatregused = regs.first;
    spilledregs += regs.second;
    registerMap["v0"] = "$v0";
    registerMap["f0"] = "$f0";

    if (0 < liveness.liveness.size()) {
        code += generateIRLineCode(lines[0], liveness.liveness[0], 0);
    } else {
        code += generateIRLineCode(lines[0], LivenessInfo(), 0);
    }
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
            
            if(loadMem->getLevelsDown() == 0 && loadMem->getVariable()->scope_index > maxOffset && !loadMem->getVariable()->global) {
                maxOffset = loadMem->getVariable()->scope_index;
            }
        }
        if(dynamic_cast<StoreIrLineMem*>(line) != nullptr) {
            StoreIrLineMem* storeMem = const_cast<StoreIrLineMem*>(dynamic_cast<StoreIrLineMem*>(line));
            if(storeMem->getLevelsDown() == 0 && storeMem->getVariable()->scope_index > maxOffset && !storeMem->getVariable()->global) {
                maxOffset = storeMem->getVariable()->scope_index;
            }
        }
    }
    // Each local is 4 bytes, total size is (maxOffset + 1) * 4
    // If maxOffset is still -1, there are no locals, so size is 0
    int localsSize = (maxOffset >= 0) ? (maxOffset + 1) * 4 : 0;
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
    for (size_t i = 1; i < lines.size(); ++i) {
        if (i < liveness.liveness.size()) {
            code += generateIRLineCode(lines[i], liveness.liveness[i], i);
        } else {
            code += generateIRLineCode(lines[i], LivenessInfo(), i);
        }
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
    code += "\taddiu $sp, $sp, 12\n";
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
    std::map<std::string, int> regNameToIndex;  // Maps register name to its index in regss
    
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
                regNameToIndex[operand.name] = index;
                inGraph.push_back(true);
                interferenceGraph.push_back(std::vector<int>());
                colors.push_back(-1);
            }
        }
    }
    
    // Loop over functionLiveness to process liveness data for each function
    for (size_t i = 0; i < liveness.lines.size(); ++i) {
        if (i >= liveness.liveness.size()) {
            continue;  // Skip if liveness info not available
        }
        const LivenessInfo& info = liveness.liveness[i];
        
        // Process liveIn set - add edges between all pairs
        std::vector<std::string> liveInVec(info.liveIn.begin(), info.liveIn.end());
        for (size_t j = 0; j < liveInVec.size(); ++j) {
            auto it = regNameToIndex.find(liveInVec[j]);
            if (it == regNameToIndex.end()) {
                continue;
            }
            int index = it->second;
            for (size_t k = j + 1; k < liveInVec.size(); ++k) {
                auto it2 = regNameToIndex.find(liveInVec[k]);
                if (it2 == regNameToIndex.end()) {
                    continue;
                }
                int index2 = it2->second;
                // Checking each direction to see if there already is an edge
                if (index >= 0 && index < static_cast<int>(interferenceGraph.size()) &&
                    index2 >= 0 && index2 < static_cast<int>(interferenceGraph.size())) {
                    if(std::find(interferenceGraph[index].begin(), interferenceGraph[index].end(), index2) == interferenceGraph[index].end()) {
                        interferenceGraph[index].push_back(index2);
                    }
                    if(std::find(interferenceGraph[index2].begin(), interferenceGraph[index2].end(), index) == interferenceGraph[index2].end()) {
                        interferenceGraph[index2].push_back(index);
                    }
                }
            }
        }
        
        // Process liveOut set - add edges between all pairs
        std::vector<std::string> liveOutVec(info.liveOut.begin(), info.liveOut.end());
        for (size_t j = 0; j < liveOutVec.size(); ++j) {
            auto it = regNameToIndex.find(liveOutVec[j]);
            if (it == regNameToIndex.end()) {
                continue;
            }
            int index = it->second;
            for (size_t k = j + 1; k < liveOutVec.size(); ++k) {
                auto it2 = regNameToIndex.find(liveOutVec[k]);
                if (it2 == regNameToIndex.end()) {
                    continue;
                }
                int index2 = it2->second;
                // Checking each direction to see if there already is an edge
                // Bounds check: ensure indices are within interferenceGraph size
                if (index >= 0 && index < static_cast<int>(interferenceGraph.size()) &&
                    index2 >= 0 && index2 < static_cast<int>(interferenceGraph.size())) {
                    if(std::find(interferenceGraph[index].begin(), interferenceGraph[index].end(), index2) == interferenceGraph[index].end()) {
                        interferenceGraph[index].push_back(index2);
                    }
                    if(std::find(interferenceGraph[index2].begin(), interferenceGraph[index2].end(), index) == interferenceGraph[index2].end()) {
                        interferenceGraph[index2].push_back(index);
                    }
                }
            }
        }
              
    }
    for(int i = 0; i < k; ++i) {
        colors.push_back(i);
        inGraph.push_back(true);
        interferenceGraph.push_back(std::vector<int>());
    }
    // Safety check: ensure all vectors are the same size
    if (inGraph.size() != colors.size() || inGraph.size() != interferenceGraph.size()) {
        throw std::runtime_error("Vector size mismatch in generateRegisterMap");
    }
    
    
    // For any vertex that is in the livein set of a function call. we need to add interference edges between it and regs k=0 through k=7
    for (size_t i = 0; i < liveness.lines.size(); ++i) {
        if (i >= liveness.liveness.size()) {
            continue;  // Skip if liveness info not available
        }
        const LivenessInfo& info = liveness.liveness[i];
        // Check if line at index i is a function call by dynamic_cast (works if polymorphic and RTTI enabled)
        if (i < liveness.lines.size() && liveness.lines[i]) {
            IRLine* line = liveness.lines[i];
            // Try dynamic_cast to CallIRLine*
            // Note: This requires IRLine to be polymorphic (at least one virtual method)
            if (dynamic_cast<CallIRLine*>(line) != nullptr || dynamic_cast<PrintIRLine*>(line) != nullptr) {
                for(const auto& reg : info.liveOut) {
                    auto it = regNameToIndex.find(reg);
                    if (it == regNameToIndex.end()) {
                        continue;
                    }
                    int index = it->second;
                    // Bounds check: ensure index is valid and size calculation is safe
                    if (index >= 0 && index < static_cast<int>(interferenceGraph.size())) {
                        size_t size = interferenceGraph.size() - k;
                        if (size < interferenceGraph.size()) {  // Ensure no underflow
                            for(size_t j = size; j < size + k/2 && j < interferenceGraph.size(); ++j) {
                                if(std::find(interferenceGraph[index].begin(), interferenceGraph[index].end(), static_cast<int>(j)) == interferenceGraph[index].end()) {
                                    interferenceGraph[index].push_back(static_cast<int>(j));
                                }
                                if(std::find(interferenceGraph[j].begin(), interferenceGraph[j].end(), index) == interferenceGraph[j].end()) {
                                    interferenceGraph[j].push_back(index);
                                }
                            }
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
        bool removed_any = false;
        // Bounds check: ensure we don't underflow with unsigned arithmetic
        size_t graphSize = interferenceGraph.size();
        size_t virtualRegCount = (graphSize > static_cast<size_t>(k)) ? graphSize - k : 0;
        for(size_t i = 0; i < virtualRegCount; ++i) {
            if(i < inGraph.size() && inGraph[i]) {
                int live_edges = 0;
                for(size_t j = 0; j < interferenceGraph[i].size(); ++j) {
                    int neighborIdx = interferenceGraph[i][j];
                    if(neighborIdx >= 0 && static_cast<size_t>(neighborIdx) < inGraph.size() && inGraph[neighborIdx]) {
                        live_edges++;
                    }
                }
                if(live_edges > highest_degree) {
                    highest_degree = live_edges;
                    if (i <= INT_MAX) {
                        highest_degree_index = static_cast<int>(i);
                    }
                }
                if(live_edges < k) {
                    if (i <= INT_MAX) {
                        stack.push_back(static_cast<int>(i));
                        inGraph[i] = false;
                        removed_any = true;
                    }
                }
            }
        }
        // If we removed any nodes, continue to next iteration
        if(removed_any) {
            continue;
        }
        // If no nodes left to process, we're done
        if(highest_degree_index == -1) {
            break;
        }
        // we gotta spill - no nodes with degree < k, so spill highest degree
        if (highest_degree_index >= 0 && static_cast<size_t>(highest_degree_index) < inGraph.size() &&
            static_cast<size_t>(highest_degree_index) < colors.size()) {
            inGraph[highest_degree_index] = false;
            colors[highest_degree_index] = -1;
        }
    }
    // Popping back down the stack
    while(!stack.empty()) {
        int index = stack.back();
        stack.pop_back();
        // Bounds check: ensure index is valid
        if (index < 0 || static_cast<size_t>(index) >= interferenceGraph.size() || 
            static_cast<size_t>(index) >= colors.size() || static_cast<size_t>(index) >= inGraph.size()) {
            continue;  // Skip invalid index
        }
        // Make a k wide vector of valid colors
        std::vector<bool> validColors(k, true);
        for (size_t i = 0; i < interferenceGraph[index].size(); ++i) {
            int neighbor = interferenceGraph[index][i];
            if(neighbor < 0 || static_cast<size_t>(neighbor) >= inGraph.size() || !inGraph[neighbor]) {
                continue;
            }
            if(static_cast<size_t>(neighbor) >= colors.size()) {
                continue;  // Skip if neighbor index out of bounds
            }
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
        if(valid_color - (k-8) >= intregused && valid_color < k) {
            intregused = valid_color - (k-8) + 1;
        }
        if(valid_color >= k) {
            throw std::runtime_error("Invalid color assignment in graph coloring: unexpected color value: " + std::to_string(valid_color));
        }
        colors[index] = valid_color;
        inGraph[index] = true;
    }
    // Writing it to the register map
    size_t colorsSize = colors.size();
    size_t virtualRegCount = (colorsSize > static_cast<size_t>(k)) ? colorsSize - k : 0;
    for(size_t i = 0; i < virtualRegCount && i < regss.size(); ++i) {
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
    (void)liveness;
    (void)lineIndex;
    if (line->operands.size() < 2) {
        throw std::runtime_error("LoadIRLine: expected at least 2 operands, got " + std::to_string(line->operands.size()));
    }
    Register dst = line->operands[0];
    Register src = line->operands[1];
    if(dst.type == DataType::FLOAT && src.type == DataType::FLOAT) {
        if(src.is_immediate) {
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
    (void)liveness;
    (void)lineIndex;
    if (line->operands.size() < 1) {
        throw std::runtime_error("LoadIrLineMem: expected at least 1 operand, got " + std::to_string(line->operands.size()));
    }
    Register dst = line->operands[0];
    Var* variable = line->getVariable();
    if(variable == nullptr) {
        throw std::runtime_error("handleLoadIrLineMem: variable is null");
    }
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
    (void)liveness;
    (void)lineIndex;
    if (line->operands.size() < 2) {
        throw std::runtime_error("StoreIRLine: expected at least 2 operands, got " + std::to_string(line->operands.size()));
    }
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
    (void)liveness;
    (void)lineIndex;
    if (line->operands.size() < 1) {
        throw std::runtime_error("StoreIrLineMem: expected at least 2 operands, got " + std::to_string(line->operands.size()));
    }
    Var* variable = line->getVariable();
    if(variable == nullptr) {
        throw std::runtime_error("handleStoreIrLineMem: variable is null");
    }
    Register src = line->operands[0];
    int levels_down = line->getLevelsDown();
    std::string src_reg = registerMap[src.name];
    std::string code = "";
    if(registerMap[src.name] == "spilled") {
        code += handleSpillRead(src, "$a1");
        src_reg = "$a1";
    }
    if(src.is_immediate){
        if(src.type == DataType::FLOAT) {
            union { float f; uint32_t i; } u;
            u.f = src.immediate.float_value;
            code += "\tli $a3, " + std::to_string(u.i) + "\n";
            code += "\tmtc1 $a3, $f31\n";
            src_reg = "$f31";
        }
        else {
            code += "\tli $a0, " + std::to_string(src.immediate.int_value) + "\n";
            src_reg = "$a0";
        }
    }
    code += store_to_mem(src_reg, variable, levels_down);
    return code;
}

std::string CodeGenerator::handlePrintIRLine(PrintIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    (void)liveness;
    (void)lineIndex;
    if (line->operands.size() < 1) {
        throw std::runtime_error("PrintIRLine: expected at least 1 operand, got " + std::to_string(line->operands.size()));
    }
    Register src = line->operands[0];
    if(src.is_immediate) {
        std::string code = "";
        if(src.type == DataType::FLOAT) {
            union { float f; uint32_t i; } u;
            u.f = src.immediate.float_value;
            code += "\tli $a3, " + std::to_string(u.i) + "\n";
            code += "\tmtc1 $a3, $f12\n";
            code += "\tli $v0, 2\n";
            code += "\tsyscall\n";
            code += "\tnop\n";
        }
        else {
            code = "\tli $a0, " + std::to_string(src.immediate.int_value) + "\n";
            code += "\tli $v0, 1\n";
            code += "\tsyscall\n";
            code += "\tnop\n";
        }
        code += "\tli $v0, 4\n";
        code += "\tla $a0, _new_line_msg\n";
        code += "\tsyscall\n";
        code += "\tnop\n";
        return code;
    }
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
        code += "\tnop\n";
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
        code += "\tnop\n";
    }
    else if(src.type == DataType::BOOL) {
        if(registerMap[src.name] == "spilled") {
            code += handleSpillRead(src, "$a0");
            src_reg = "$a0";
        }
        //generate the mips to check if it is a 0, if it is, we print a 0, otherwise we print a 1
        code += "\tsltu $a0, $zero, " + src_reg + "\n";
        code += "\tli $v0, 1\n";
        code += "\tsyscall\n";
        code += "\tnop\n";
    }
    else{
        throw std::runtime_error("Invalid type for print instruction: " + src.name);
    }
    code += "\tli $v0, 4\n";
    code += "\tla $a0, _new_line_msg\n";
    code += "\tsyscall\n";
    code += "\tnop\n";
    return code;
}

std::string CodeGenerator::handleBIRLine(BIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    (void)liveness;
    (void)lineIndex;
    if (line->operands.size() < 1) {
        throw std::runtime_error("BIRLine: expected at least 1 operand, got " + std::to_string(line->operands.size()));
    }
    Register src = line->operands[0];
    std::string src_reg = registerMap[src.name];
    std::string code = "";
    if(src.type == DataType::FLOAT) {
        throw std::runtime_error("Invalid type for branch instruction: " + src.name);
    }
    if(src.is_immediate) {
        code += "\tli $a1, " + std::to_string(src.immediate.int_value) + "\n";
        src_reg = "$a1";
    }
    if(registerMap[src.name] == "spilled") {
        code += handleSpillRead(src, "$a1");
        src_reg = "$a1";
    }
    if(line->getIsEqual()) {
        code += "\tbeq " + src_reg + ", $zero, " + line->getTargetLabel() + "\n";
        code += "\tnop\n";
    }
    else {
        code += "\tbne " + src_reg + ", $zero, " + line->getTargetLabel() + "\n";
        code += "\tnop\n";
    }
    return code;
}

std::string CodeGenerator::handleJIRLine(JIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    (void)liveness;
    (void)lineIndex;
    std::string code = "\tj " + line->getTargetLabel() + "\n";
    code += "\tnop\n";
    return code;
}

std::string CodeGenerator::handleCallIRLine(CallIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    (void)liveness;
    (void)lineIndex;
    std::string code = "";
    int argCount = line->getArgsCount();
    int levels_down = line->getLevelsDown();
    // Each argument is 4 bytes, so adjust stack pointer
    if (argCount > 0) {
        code += "\taddi $sp, $sp, -" + std::to_string(argCount * 4 + 4) + "\n";
    }
    if(levels_down == 0) {
        code += "\tmove $a2, $fp\n";
    }
    else{
        code += "\tlw $a2, 8($fp)\n";
        while(levels_down > 1) {
            code += "\tlw $a2, 8($a2)\n";
            levels_down--;
        }
    }

    code += "\tjal " + line->getFunctionName() + "\n";
    code += "\tnop\n";
    if (argCount > 0) {
        code += "\taddi $sp, $sp, " + std::to_string(argCount * 4 + 4) + "\n";
    }
    return code;
}

std::string CodeGenerator::handleMathIRLine(MathIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    (void)liveness;
    if (line->operands.size() < 3) {
        throw std::runtime_error("MathIRLine: expected at least 3 operands, got " + std::to_string(line->operands.size()));
    }
    Register dest = line->operands[0];
    Register op1 = line->operands[1];
    Register op2 = line->operands[2];
    std::string operation = line->instruction;
    
    bool isComparison = (operation == "==" || operation == "!=" || operation == "<" || 
                         operation == ">" || operation == "<=" || operation == ">=");
    bool isFloat = (dest.type == DataType::FLOAT || op1.type == DataType::FLOAT || op2.type == DataType::FLOAT);
    
    std::string code = "";
    
    // Determine temporary registers for spilling
    std::string temp1, temp2;
    if (isFloat) {
        temp1 = "$f30";
        temp2 = "$f31";
    } else {
        temp1 = "$a0";
        temp2 = "$a1";
    }
    
    // Handle operand 1 (load if spilled, handle immediate)
    std::string op1_reg;
    bool op1_spilled = (registerMap.find(op1.name) != registerMap.end() && registerMap[op1.name] == "spilled");
    
    if (op1.is_immediate) {
        if (isFloat) {
            union { float f; uint32_t i; } u;
            u.f = op1.immediate.float_value;
            code += "\tli $a3, " + std::to_string(u.i) + "\n";
            code += "\tmtc1 $a3, " + temp1 + "\n";
            op1_reg = temp1;
        } else {
            op1_reg = temp1;
            code += "\tli " + op1_reg + ", " + std::to_string(op1.immediate.int_value) + "\n";
        }
    } else if (op1_spilled) {
        code += handleSpillRead(op1, temp1);
        op1_reg = temp1;
    } else {
        op1_reg = registerMap[op1.name];
    }
    
    // Handle operand 2 (load if spilled, handle immediate)
    std::string op2_reg;
    bool op2_spilled = (registerMap.find(op2.name) != registerMap.end() && registerMap[op2.name] == "spilled");
    
    if (op2.is_immediate) {
        if (isFloat) {
            union { float f; uint32_t i; } u;
            u.f = op2.immediate.float_value;
            code += "\tli $a3, " + std::to_string(u.i) + "\n";
            code += "\tmtc1 $a3, " + temp2 + "\n";
            op2_reg = temp2;
        } else {
            op2_reg = temp2;
            code += "\tli " + op2_reg + ", " + std::to_string(op2.immediate.int_value) + "\n";
        }
    } else if (op2_spilled) {
        // If op1 already used temp1, use temp2 for op2
        std::string spill_temp;
        if (op1_spilled && !op1.is_immediate && op1_reg == temp1) {
            spill_temp = temp2;  // op1 uses temp1, so op2 uses temp2
        } else if (op1.is_immediate && op1_reg == temp1) {
            spill_temp = temp2;  // op1 immediate uses temp1, so op2 uses temp2
        } else {
            spill_temp = temp1;  // op1 not using temp1, so op2 can use it
        }
        code += handleSpillRead(op2, spill_temp);
        op2_reg = spill_temp;
    } else {
        op2_reg = registerMap[op2.name];
    }
    
    // Handle destination register
    std::string dest_reg;
    bool dest_spilled = (registerMap.find(dest.name) != registerMap.end() && registerMap[dest.name] == "spilled");
    bool dest_is_float = (dest.type == DataType::FLOAT);
    
    if (dest_spilled) {
        // Use a temp register that's not being used by operands
        // For comparisons, result is BOOL (int), so use integer temp
        if (isComparison) {
            // Comparison results are always integer (BOOL)
            if (op1_reg == "$a0" || op2_reg == "$a0") {
                dest_reg = "$a1";
            } else {
                dest_reg = "$a0";
            }
        } else {
            // Arithmetic - use appropriate type
            if (dest_is_float) {
                if (op1_reg == "$f30" || op2_reg == "$f30") {
                    dest_reg = "$f31";
                } else {
                    dest_reg = "$f30";
                }
            } else {
                if (op1_reg == "$a0" || op2_reg == "$a0") {
                    dest_reg = "$a1";
                } else {
                    dest_reg = "$a0";
                }
            }
        }
    } else {
        dest_reg = registerMap[dest.name];
    }
    
    // Generate the actual operation
    if (isComparison) {
        // Comparison operations - result is BOOL (0 or 1)
        if (isFloat) {
            // Float comparisons use c.eq.s, c.lt.s, etc.
            if (operation == "==") {
                code += "\tc.eq.s " + op1_reg + ", " + op2_reg + "\n";
                code += "\tli " + dest_reg + ", 1\n";
                code += "\tbc1t L_eq_" + std::to_string(lineIndex) + "\n";
                code += "\tli " + dest_reg + ", 0\n";
                code += "L_eq_" + std::to_string(lineIndex) + ":\n";
            } else if (operation == "!=") {
                code += "\tc.eq.s " + op1_reg + ", " + op2_reg + "\n";
                code += "\tli " + dest_reg + ", 0\n";
                code += "\tbc1t L_neq_" + std::to_string(lineIndex) + "\n";
                code += "\tli " + dest_reg + ", 1\n";
                code += "L_neq_" + std::to_string(lineIndex) + ":\n";
            } else if (operation == "<") {
                code += "\tc.lt.s " + op1_reg + ", " + op2_reg + "\n";
                code += "\tli " + dest_reg + ", 1\n";
                code += "\tbc1t L_lt_" + std::to_string(lineIndex) + "\n";
                code += "\tli " + dest_reg + ", 0\n";
                code += "L_lt_" + std::to_string(lineIndex) + ":\n";
            } else if (operation == ">") {
                code += "\tc.lt.s " + op2_reg + ", " + op1_reg + "\n";
                code += "\tli " + dest_reg + ", 1\n";
                code += "\tbc1t L_gt_" + std::to_string(lineIndex) + "\n";
                code += "\tli " + dest_reg + ", 0\n";
                code += "L_gt_" + std::to_string(lineIndex) + ":\n";
            } else if (operation == "<=") {
                code += "\tc.le.s " + op1_reg + ", " + op2_reg + "\n";
                code += "\tli " + dest_reg + ", 1\n";
                code += "\tbc1t L_le_" + std::to_string(lineIndex) + "\n";
                code += "\tli " + dest_reg + ", 0\n";
                code += "L_le_" + std::to_string(lineIndex) + ":\n";
            } else if (operation == ">=") {
                code += "\tc.le.s " + op2_reg + ", " + op1_reg + "\n";
                code += "\tli " + dest_reg + ", 1\n";
                code += "\tbc1t L_ge_" + std::to_string(lineIndex) + "\n";
                code += "\tli " + dest_reg + ", 0\n";
                code += "L_ge_" + std::to_string(lineIndex) + ":\n";
            }
        } else {
            // Integer comparisons
            if (operation == "==") {
                code += "\txor " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
                code += "\tsltiu " + dest_reg + ", " + dest_reg + ", 1\n";  // 1 if equal, 0 if not
            } else if (operation == "!=") {
                code += "\txor " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
                code += "\tsltu " + dest_reg + ", $zero, " + dest_reg + "\n";  // 1 if not equal, 0 if equal
            } else if (operation == "<") {
                code += "\tslt " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
            } else if (operation == ">") {
                code += "\tslt " + dest_reg + ", " + op2_reg + ", " + op1_reg + "\n";
            } else if (operation == "<=") {
                code += "\tslt " + dest_reg + ", " + op2_reg + ", " + op1_reg + "\n";
                code += "\txori " + dest_reg + ", " + dest_reg + ", 1\n";  // Invert: 1 if <=, 0 if >
            } else if (operation == ">=") {
                code += "\tslt " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
                code += "\txori " + dest_reg + ", " + dest_reg + ", 1\n";  // Invert: 1 if >=, 0 if <
            }
        }
    } else {
        // Arithmetic operations
        if (isFloat) {
            if (operation == "+") {
                code += "\tadd.s " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
            } else if (operation == "-") {
                code += "\tsub.s " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
            } else if (operation == "*") {
                code += "\tmul.s " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
            } else if (operation == "/") {
                // Check for division by zero
                // Use a dedicated temp register for zero comparison to avoid conflicts
                // $f31 might be used as temp2, so use a different approach
                std::string zero_temp = "$f29";  // Use $f29 for zero (less likely to conflict)
                code += "\tmtc1 $zero, " + zero_temp + "\n";
                code += "\tc.eq.s " + op2_reg + ", " + zero_temp + "\n";
                code += "\tbc1t _division_by_zero\n";
                code += "\tnop\n";
                code += "\tdiv.s " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
            }
        } else {
            if (operation == "+") {
                code += "\tadd " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
            } else if (operation == "-") {
                code += "\tsub " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
            } else if (operation == "*") {
                code += "\tmul " + dest_reg + ", " + op1_reg + ", " + op2_reg + "\n";
            } else if (operation == "/") {
                // Directly branch to _division_by_zero if op2_reg == 0
                code += "\tbeq " + op2_reg + ", $zero, _division_by_zero\n";
                code += "\tnop\n";
                code += "\tdiv " + op1_reg + ", " + op2_reg + "\n";
                code += "\tmflo " + dest_reg + "\n";
            }
        }
    }
    
    // Write result back if destination is spilled
    if (dest_spilled) {
        code += handleSpillWrite(dest, dest_reg);
    }
    
    return code;
}

std::string CodeGenerator::handleCvtIntToFloatIRLine(CvtIntToFloatIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    (void)liveness;
    (void)lineIndex;
    if (line->operands.size() < 2) {
        throw std::runtime_error("CvtIntToFloatIRLine: expected at least 2 operands, got " + std::to_string(line->operands.size()));
    }
    Register dest = line->operands[0];
    Register src = line->operands[1];
    
    // Check that destination is float
    if (dest.type != DataType::FLOAT) {
        throw std::runtime_error("CvtIntToFloatIRLine: destination register must be FLOAT type, got: " + std::to_string(static_cast<int>(dest.type)));
    }
    
    std::string code = "";
    
    // Handle source register (int) - load if spilled
    std::string src_reg;
    bool src_spilled = (registerMap.find(src.name) != registerMap.end() && registerMap[src.name] == "spilled");
    
    if (src.is_immediate) {
        // Immediate integer value - load directly
        union { float f; uint32_t i; } u;
        u.f = src.immediate.float_value;
        code += "\tli $a3, " + std::to_string(u.i) + "\n";
        src_reg = "$a3";
    } else if (src_spilled) {
        // Load spilled source into temp register
        src_reg = "$a0";
        code += handleSpillRead(src, src_reg);
    } else {
        src_reg = registerMap[src.name];
    }
    
    // Handle destination register (float)
    std::string dest_reg;
    bool dest_spilled = (registerMap.find(dest.name) != registerMap.end() && registerMap[dest.name] == "spilled");
    
    if (dest_spilled) {
        dest_reg = "$f31";  // Use temp float register
    } else {
        dest_reg = registerMap[dest.name];
    }
    
    // Convert int to float:
    // 1. Move integer from general purpose register to float register using mtc1
    // 2. Convert from word (integer) to single precision float using cvt.s.w
    code += "\tmtc1 " + src_reg + ", " + dest_reg + "\n";
    code += "\tcvt.s.w " + dest_reg + ", " + dest_reg + "\n";
    
    // Write result back if destination is spilled
    if (dest_spilled) {
        code += handleSpillWrite(dest, dest_reg);
    }
    
    return code;
}

std::string CodeGenerator::handleLabelIRLine(LabelIRLine* line, const LivenessInfo& liveness, size_t lineIndex) {
    (void)liveness;
    (void)lineIndex;
    if(line->getLabelName() == "main") {
        return "";
    }
    std::string code = line->getLabelName() + ": \n";
    return code;
}
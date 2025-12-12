#include "ir_optimizer.hpp"
#include <string>
#include <cctype>
#include "ir_visitor.hpp"

IROptimizer::IROptimizer() {
}

std::string IROptimizer::optimize(const std::string& ir, IRVisitor* irVisitor) {
    // TODO: Implement IR optimization passes
    // Skeleton implementation - return IR unchanged for now
    (void)irVisitor;
    return ir;
}

bool IROptimizer::isRegisterName(const std::string& name) {
    // Check if name is a register (starts with 't' followed by digits)
    if (name.empty() || name[0] != 't') {
        return false;
    }
    if (name.length() == 1) {
        return false; // Just "t" is not a register
    }
    // Check if rest are digits
    for (size_t i = 1; i < name.length(); ++i) {
        if (!std::isdigit(name[i])) {
            return false;
        }
    }
    return true;
}

void IROptimizer::extractDefUse(IRLine* line, std::set<std::string>& def, std::set<std::string>& use) {
    def.clear();
    use.clear();
    
    // Use dynamic_cast to identify the specific IR line type
    if (auto* loadLine = dynamic_cast<LoadIRLine*>(line)) {
        // load dest source: defines dest, uses source
        if (!loadLine->operands.empty()) {
            if (!loadLine->operands[0].is_immediate && isRegisterName(loadLine->operands[0].name)) {
                def.insert(loadLine->operands[0].name);
            }
        }
        if (loadLine->operands.size() > 1) {
            if (!loadLine->operands[1].is_immediate && isRegisterName(loadLine->operands[1].name)) {
                use.insert(loadLine->operands[1].name);
            }
        }
    } else if (auto* loadMemLine = dynamic_cast<LoadIrLineMem*>(line)) {
        // load_mem dest var: defines dest
        if (!loadMemLine->operands.empty()) {
            if (!loadMemLine->operands[0].is_immediate && isRegisterName(loadMemLine->operands[0].name)) {
                def.insert(loadMemLine->operands[0].name);
            }
        }
    } else if (auto* storeLine = dynamic_cast<StoreIRLine*>(line)) {
        // store dest source: uses both dest and source
        for (const auto& op : storeLine->operands) {
            if (!op.is_immediate && isRegisterName(op.name)) {
                use.insert(op.name);
            }
        }
    } else if (auto* storeMemLine = dynamic_cast<StoreIrLineMem*>(line)) {
        // store_mem var source: uses source register (the register is live)
        if (!storeMemLine->operands.empty()) {
            if (!storeMemLine->operands[0].is_immediate && isRegisterName(storeMemLine->operands[0].name)) {
                use.insert(storeMemLine->operands[0].name);
            }
        }
    } else if (auto* printLine = dynamic_cast<PrintIRLine*>(line)) {
        // print source: uses source (obviously live)
        if (!printLine->operands.empty()) {
            if (!printLine->operands[0].is_immediate && isRegisterName(printLine->operands[0].name)) {
                use.insert(printLine->operands[0].name);
            }
        }
    } else if (auto* mathLine = dynamic_cast<MathIRLine*>(line)) {
        // op dest op1 op2: defines dest, uses op1 and op2
        if (!mathLine->operands.empty()) {
            if (!mathLine->operands[0].is_immediate && isRegisterName(mathLine->operands[0].name)) {
                def.insert(mathLine->operands[0].name);
            }
        }
        for (size_t i = 1; i < mathLine->operands.size(); ++i) {
            if (!mathLine->operands[i].is_immediate && isRegisterName(mathLine->operands[i].name)) {
                use.insert(mathLine->operands[i].name);
            }
        }
    } else if (auto* branchLine = dynamic_cast<BIRLine*>(line)) {
        // beq/bne op1 op2 label: uses op1 and op2
        for (const auto& op : branchLine->operands) {
            if (!op.is_immediate && isRegisterName(op.name)) {
                use.insert(op.name);
            }
        }
    } else if (dynamic_cast<CallIRLine*>(line)) {
        // call function: defines t0 (return value)
        def.insert("t0");
    }
    // LabelIRLine and JIRLine don't define or use registers
}

void IROptimizer::buildControlFlow(const std::vector<IRLine*>& lines,
                                   std::map<std::string, size_t>& labelToIndex,
                                   std::map<size_t, std::vector<size_t>>& successors) {
    labelToIndex.clear();
    successors.clear();
    
    // First pass: build label map
    for (size_t i = 0; i < lines.size(); ++i) {
        if (dynamic_cast<LabelIRLine*>(lines[i])) {
            // Use the label field from base class (stored in IRLine)
            std::string labelName = lines[i]->label;
            // Remove trailing colon if present
            if (!labelName.empty() && labelName.back() == ':') {
                labelName.pop_back();
            }
            // Remove "function " prefix if present (for function labels)
            if (labelName.length() > 9 && labelName.substr(0, 9) == "function ") {
                labelName = labelName.substr(9);
            }
            // For function labels with unique suffixes (e.g., "main_0"), 
            // also register the base name (e.g., "main") for compatibility
            if (!labelName.empty()) {
                labelToIndex[labelName] = i;
                // If label has underscore, also register base name
                size_t underscorePos = labelName.find('_');
                if (underscorePos != std::string::npos) {
                    std::string baseName = labelName.substr(0, underscorePos);
                    if (!baseName.empty()) {
                        labelToIndex[baseName] = i;
                    }
                }
            }
        }
    }
    
    // Second pass: build successor map
    for (size_t i = 0; i < lines.size(); ++i) {
        std::vector<size_t> succs;
        
        if (dynamic_cast<JIRLine*>(lines[i])) {
            // Unconditional jump: only successor is the target label
            // Use the label field from base class
            std::string targetLabel = lines[i]->label;
            // Try exact match first, then try base name if it has underscore
            if (labelToIndex.find(targetLabel) != labelToIndex.end()) {
                succs.push_back(labelToIndex[targetLabel]);
            } else {
                // Try base name (in case target is "main" but label is "main_0")
                size_t underscorePos = targetLabel.find('_');
                if (underscorePos != std::string::npos) {
                    std::string baseName = targetLabel.substr(0, underscorePos);
                    if (labelToIndex.find(baseName) != labelToIndex.end()) {
                        succs.push_back(labelToIndex[baseName]);
                    }
                }
            }
        } else if (dynamic_cast<BIRLine*>(lines[i])) {
            // Conditional branch: successor is target label AND next instruction
            // Use the label field from base class
            std::string targetLabel = lines[i]->label;
            // Try exact match first, then try base name if it has underscore
            if (labelToIndex.find(targetLabel) != labelToIndex.end()) {
                succs.push_back(labelToIndex[targetLabel]);
            } else {
                // Try base name (in case target is "main" but label is "main_0")
                size_t underscorePos = targetLabel.find('_');
                if (underscorePos != std::string::npos) {
                    std::string baseName = targetLabel.substr(0, underscorePos);
                    if (labelToIndex.find(baseName) != labelToIndex.end()) {
                        succs.push_back(labelToIndex[baseName]);
                    }
                }
            }
            // Also add next instruction as successor (fall-through)
            if (i + 1 < lines.size()) {
                succs.push_back(i + 1);
            }
        } else if (dynamic_cast<CallIRLine*>(lines[i])) {
            // Function call: continue to next instruction
            if (i + 1 < lines.size()) {
                succs.push_back(i + 1);
            }
        } else if (dynamic_cast<LabelIRLine*>(lines[i])) {
            // Label: continue to next instruction
            if (i + 1 < lines.size()) {
                succs.push_back(i + 1);
            }
        } else {
            // Regular instruction: continue to next
            if (i + 1 < lines.size()) {
                succs.push_back(i + 1);
            }
        }
        
        successors[i] = succs;
    }
}

FunctionLiveness IROptimizer::analyzeLiveness(const std::vector<IRLine*>& functionLines) {
    FunctionLiveness result;
    result.lines = functionLines;
    result.liveness.resize(functionLines.size());
    
    // Build control flow graph
    buildControlFlow(functionLines, result.labelToIndex, result.successors);
    
    // Initialize def/use sets for each line
    for (size_t i = 0; i < functionLines.size(); ++i) {
        extractDefUse(functionLines[i], result.liveness[i].def, result.liveness[i].use);
    }
    
    // Initialize liveOut sets: anything printed or returned is live
    // Also, anything used in store_mem is live
    for (size_t i = 0; i < functionLines.size(); ++i) {
        if (dynamic_cast<PrintIRLine*>(functionLines[i])) {
            // Print uses a register - it's live out
            if (!functionLines[i]->operands.empty()) {
                std::string regName = functionLines[i]->operands[0].name;
                if (isRegisterName(regName)) {
                    result.liveness[i].liveOut.insert(regName);
                }
            }
        } else if (auto* storeMemLine = dynamic_cast<StoreIrLineMem*>(functionLines[i])) {
            // store_mem uses a register - it's live out
            if (!storeMemLine->operands.empty()) {
                std::string regName = storeMemLine->operands[0].name;
                if (isRegisterName(regName)) {
                    result.liveness[i].liveOut.insert(regName);
                }
            }
        }
    }
    
    // Check for return statements - t0 is live out at the end
    // (We'll mark t0 as live out for the last line if it's a return)
    if (!functionLines.empty()) {
        // Check if last instruction involves t0 (return value)
        // Actually, any line that defines t0 means it's a return value
        for (size_t i = 0; i < functionLines.size(); ++i) {
            if (result.liveness[i].def.find("t0") != result.liveness[i].def.end()) {
                // This line defines t0, so t0 is live out
                result.liveness[i].liveOut.insert("t0");
            }
        }
    }
    
    // Iterative dataflow analysis (backward)
    bool changed = true;
    while (changed) {
        changed = false;
        
        // Process lines in reverse order
        for (int i = static_cast<int>(functionLines.size()) - 1; i >= 0; --i) {
            size_t idx = static_cast<size_t>(i);
            
            // Live-out[i] = union of live-in of all successors
            std::set<std::string> newLiveOut;
            if (result.successors.find(idx) != result.successors.end()) {
                for (size_t succIdx : result.successors[idx]) {
                    newLiveOut.insert(result.liveness[succIdx].liveIn.begin(),
                                     result.liveness[succIdx].liveIn.end());
                }
            }
            
            // Live-in[i] = use[i] ∪ (live-out[i] - def[i])
            std::set<std::string> newLiveIn = result.liveness[idx].use;
            for (const auto& liveVar : newLiveOut) {
                if (result.liveness[idx].def.find(liveVar) == result.liveness[idx].def.end()) {
                    newLiveIn.insert(liveVar);
                }
            }
            
            // Check if anything changed
            if (newLiveIn != result.liveness[idx].liveIn ||
                newLiveOut != result.liveness[idx].liveOut) {
                changed = true;
                result.liveness[idx].liveIn = newLiveIn;
                result.liveness[idx].liveOut = newLiveOut;
            }
        }
    }
    
    return result;
}


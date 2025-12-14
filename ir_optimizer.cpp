#include "ir_optimizer.hpp"
#include <string>
#include <cctype>
#include <sstream>
#include "ir_visitor.hpp"

IROptimizer::IROptimizer() {
}

// Helper function to convert IR lines to string for comparison
static std::string irLinesToString(const std::vector<IRLine*>& lines) {
    std::ostringstream oss;
    std::streambuf* oldCout = std::cout.rdbuf();
    std::cout.rdbuf(oss.rdbuf());
    for (IRLine* line : lines) {
        if (line) {
            line->print(0);
        }
    }
    std::cout.rdbuf(oldCout);
    return oss.str();
}

// Helper function to check if two IR line vectors are equivalent
static bool irLinesEqual(const std::vector<IRLine*>& lines1, const std::vector<IRLine*>& lines2) {
    if (lines1.size() != lines2.size()) {
        return false;
    }
    return irLinesToString(lines1) == irLinesToString(lines2);
}

std::string IROptimizer::optimize(const std::string& ir, IRVisitor* irVisitor) {
    (void)ir;
    (void)irVisitor;
    
    
    // Get non-const reference to functions so we can modify them
    std::vector<std::pair<FunDecNode*, std::vector<IRLine*>>>& functions = irVisitor->getFunctions();
    
    // Run optimizations in a loop until no more changes occur (fixed point)
    bool changed = true;
    int iterations = 0;
    const int maxIterations = 100; // Safety limit to prevent infinite loops
    
    while (changed && iterations < maxIterations) {
        changed = false;
        iterations++;
        
        for(auto& function : functions) {
            // Store original for comparison
            std::vector<IRLine*> original = function.second;
            
            // Run all optimization passes
            FunctionLiveness liveness = analyzeLiveness(function.second);
            std::vector<IRLine*> optimizedLines = function.second;
            optimizedLines = copyPropagation(function.second, liveness);
            optimizedLines = deadCodeElimination(optimizedLines, liveness);
            optimizedLines = constantFolding(optimizedLines);
            optimizedLines = commonSubexpressionElimination(optimizedLines);
            
            // Check if anything changed
            if (!irLinesEqual(original, optimizedLines)) {
                changed = true;
            }
            
            // Update the function's IR lines
            function.second.swap(optimizedLines);
        }
    }
    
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
    } else if (auto* cvtLine = dynamic_cast<CvtIntToFloatIRLine*>(line)) {
        // cvt_int_to_float dest src: defines dest, uses src
        if (!cvtLine->operands.empty()) {
            if (!cvtLine->operands[0].is_immediate && isRegisterName(cvtLine->operands[0].name)) {
                def.insert(cvtLine->operands[0].name);
            }
        }
        if (cvtLine->operands.size() > 1) {
            if (!cvtLine->operands[1].is_immediate && isRegisterName(cvtLine->operands[1].name)) {
                use.insert(cvtLine->operands[1].name);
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

// Copy Propagation: Replace uses of a register with its source if it's a simple copy
// 
// Algorithm: Forward dataflow analysis to track which registers are copies of other registers.
// When we see "load t1 t2" (t1 is a copy of t2), we track that t1 -> t2.
// Subsequent uses of t1 can be replaced with t2, UNLESS:
//   1. t1 or t2 is redefined (the copy is no longer valid)
//   2. At merge points, only propagate if the copy is available on ALL paths
// 
// Note: We assume registers persist across function calls, so function calls do not
// invalidate copies. Only explicit register definitions kill copies.
std::vector<IRLine*> IROptimizer::copyPropagation(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness) {
    if (lines.empty()) {
        return lines;
    }
    
    (void)liveness; // We'll use control flow analysis instead
    
    // Build control flow graph
    std::map<std::string, size_t> labelToIndex;
    std::map<size_t, std::vector<size_t>> successors;
    buildControlFlow(lines, labelToIndex, successors);
    
    // Build predecessors map
    std::map<size_t, std::vector<size_t>> predecessors;
    for (const auto& succPair : successors) {
        size_t from = succPair.first;
        for (size_t to : succPair.second) {
            predecessors[to].push_back(from);
        }
    }
    
    // Track available copies: register name -> source register name
    // copyIn[i] = copies available before instruction i
    // copyOut[i] = copies available after instruction i
    std::vector<std::map<std::string, std::string>> copyIn(lines.size());
    std::vector<std::map<std::string, std::string>> copyOut(lines.size());
    
    // Forward dataflow analysis: compute available copies
    bool changed = true;
    while (changed) {
        changed = false;
        
        for (size_t i = 0; i < lines.size(); ++i) {
            // Copy-in[i] = intersection of copy-out of all predecessors
            std::map<std::string, std::string> newCopyIn;
            
            if (predecessors.find(i) != predecessors.end() && !predecessors[i].empty()) {
                // Start with first predecessor
                size_t firstPred = predecessors[i][0];
                newCopyIn = copyOut[firstPred];
                
                // Intersect with all other predecessors
                for (size_t j = 1; j < predecessors[i].size(); ++j) {
                    size_t predIdx = predecessors[i][j];
                    std::map<std::string, std::string> intersection;
                    for (const auto& entry : newCopyIn) {
                        auto it = copyOut[predIdx].find(entry.first);
                        // Copy must exist and point to same source on this path
                        if (it != copyOut[predIdx].end() && it->second == entry.second) {
                            intersection[entry.first] = entry.second;
                        }
                    }
                    newCopyIn = intersection;
                }
            }
            
            // Compute copy-out[i] based on instruction
            // Start with copies from before this instruction
            std::map<std::string, std::string> newCopyOut = newCopyIn;
            
            // First, kill old copies that are invalidated by register definitions
            // (Do this BEFORE adding new copies, so we don't kill the ones we just created)
            std::set<std::string> defs;
            std::set<std::string> uses; // Not needed, but required by extractDefUse signature
            extractDefUse(lines[i], defs, uses);
            for (const std::string& def : defs) {
                // Kill old copies where def is the destination (from newCopyIn)
                newCopyOut.erase(def);
                // Kill old copies where def is the source (the source was redefined)
                for (auto it = newCopyOut.begin(); it != newCopyOut.end();) {
                    if (it->second == def) {
                        it = newCopyOut.erase(it);
                    } else {
                        ++it;
                    }
                }
            }
            
            // Now check if this instruction creates a new copy: load dest, source (where source is a register)
            if (auto* loadLine = dynamic_cast<LoadIRLine*>(lines[i])) {
                if (loadLine->operands.size() >= 2) {
                    Register dest = loadLine->operands[0];
                    Register src = loadLine->operands[1];
                    
                    // Only track if dest and src are registers (not immediates)
                    if (!dest.is_immediate && isRegisterName(dest.name) &&
                        !src.is_immediate && isRegisterName(src.name)) {
                        // Check if source is itself a copy - if so, track dest as copy of the ultimate source
                        // This handles chains iteratively: if src -> ultimateSrc, then dest -> ultimateSrc
                        // Note: We use newCopyIn here (before killing) to check if src was a copy
                        auto srcIt = newCopyIn.find(src.name);
                        if (srcIt != newCopyIn.end()) {
                            // Source is a copy, so dest is a copy of the same ultimate source
                            newCopyOut[dest.name] = srcIt->second;
                        } else {
                            // Source is not a copy, so dest is a copy of src
                            newCopyOut[dest.name] = src.name;
                        }
                    }
                }
            }
            
            // Note: We assume registers persist across function calls, so we don't
            // invalidate copies on function calls. Only explicit register definitions kill copies.
            
            // Check if anything changed
            if (newCopyIn != copyIn[i] || newCopyOut != copyOut[i]) {
                changed = true;
                copyIn[i] = newCopyIn;
                copyOut[i] = newCopyOut;
            }
        }
    }
    
    // Now use the analysis to optimize: replace uses with their source
    std::vector<IRLine*> optimizedLines;
    for (size_t i = 0; i < lines.size(); ++i) {
        IRLine* line = lines[i];
        
        // Replace uses of registers with their source (if available)
        if (auto* loadLine = dynamic_cast<LoadIRLine*>(line)) {
            LoadIRLine* newLine = new LoadIRLine(loadLine->operands[0], loadLine->operands[1]);
            // Replace source if it's a copy
            if (!newLine->operands[1].is_immediate && isRegisterName(newLine->operands[1].name)) {
                auto it = copyIn[i].find(newLine->operands[1].name);
                if (it != copyIn[i].end()) {
                    newLine->operands[1].name = it->second;
                }
            }
            optimizedLines.push_back(newLine);
        } else if (auto* mathLine = dynamic_cast<MathIRLine*>(line)) {
            // Get operation from instruction field (it's stored there)
            std::string op = mathLine->instruction;
            MathIRLine* newLine = new MathIRLine(op, 
                                                 mathLine->operands[0],
                                                 mathLine->operands[1],
                                                 mathLine->operands[2]);
            // Replace operands if they're copies
            for (size_t j = 1; j < newLine->operands.size(); ++j) {
                if (!newLine->operands[j].is_immediate && isRegisterName(newLine->operands[j].name)) {
                    auto it = copyIn[i].find(newLine->operands[j].name);
                    if (it != copyIn[i].end()) {
                        newLine->operands[j].name = it->second;
                    }
                }
            }
            optimizedLines.push_back(newLine);
        } else if (auto* branchLine = dynamic_cast<BIRLine*>(line)) {
            BIRLine* newLine = new BIRLine(branchLine->operands[0],
                                           branchLine->operands[1],
                                           branchLine->label,
                                           branchLine->getIsEqual());
            // Replace operands if they're copies
            for (size_t j = 0; j < newLine->operands.size(); ++j) {
                if (!newLine->operands[j].is_immediate && isRegisterName(newLine->operands[j].name)) {
                    auto it = copyIn[i].find(newLine->operands[j].name);
                    if (it != copyIn[i].end()) {
                        newLine->operands[j].name = it->second;
                    }
                }
            }
            optimizedLines.push_back(newLine);
        } else if (auto* printLine = dynamic_cast<PrintIRLine*>(line)) {
            PrintIRLine* newLine = new PrintIRLine(printLine->operands[0]);
            // Replace operand if it's a copy
            if (!newLine->operands[0].is_immediate && isRegisterName(newLine->operands[0].name)) {
                auto it = copyIn[i].find(newLine->operands[0].name);
                if (it != copyIn[i].end()) {
                    newLine->operands[0].name = it->second;
                }
            }
            optimizedLines.push_back(newLine);
        } else if (auto* storeMemLine = dynamic_cast<StoreIrLineMem*>(line)) {
            StoreIrLineMem* newLine = new StoreIrLineMem(storeMemLine->getVariable(),
                                                         storeMemLine->operands[0],
                                                         storeMemLine->getLevelsDown());
            // Replace source if it's a copy
            if (!newLine->operands[0].is_immediate && isRegisterName(newLine->operands[0].name)) {
                auto it = copyIn[i].find(newLine->operands[0].name);
                if (it != copyIn[i].end()) {
                    newLine->operands[0].name = it->second;
                }
            }
            optimizedLines.push_back(newLine);
        } else if (auto* storeLine = dynamic_cast<StoreIRLine*>(line)) {
            StoreIRLine* newLine = new StoreIRLine(storeLine->operands[0], storeLine->operands[1]);
            // Replace both operands if they're copies
            for (size_t j = 0; j < newLine->operands.size(); ++j) {
                if (!newLine->operands[j].is_immediate && isRegisterName(newLine->operands[j].name)) {
                    auto it = copyIn[i].find(newLine->operands[j].name);
                    if (it != copyIn[i].end()) {
                        newLine->operands[j].name = it->second;
                    }
                }
            }
            optimizedLines.push_back(newLine);
        } else if (auto* cvtLine = dynamic_cast<CvtIntToFloatIRLine*>(line)) {
            CvtIntToFloatIRLine* newLine = new CvtIntToFloatIRLine(cvtLine->operands[0], cvtLine->operands[1]);
            // Replace source if it's a copy
            if (!newLine->operands[1].is_immediate && isRegisterName(newLine->operands[1].name)) {
                auto it = copyIn[i].find(newLine->operands[1].name);
                if (it != copyIn[i].end()) {
                    newLine->operands[1].name = it->second;
                }
            }
            optimizedLines.push_back(newLine);
        } else {
            // Other instructions (LoadIrLineMem, CallIRLine, JIRLine, LabelIRLine) pass through unchanged
            optimizedLines.push_back(line);
        }
    }
    
    return optimizedLines;
}

// Dead Code Elimination: Remove instructions whose results are never used
// 
// Algorithm: Use liveness analysis to identify dead definitions.
// A definition is dead if the defined register is not in liveOut.
// We can remove instructions that only define dead registers, but must be careful
// with instructions that have side effects (print, store_mem, call, branches, jumps, labels).
std::vector<IRLine*> IROptimizer::deadCodeElimination(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness) {
    if (lines.empty()) {
        return lines;
    }
    
    std::vector<IRLine*> optimizedLines;
    
    for (size_t i = 0; i < lines.size(); ++i) {
        IRLine* line = lines[i];
        bool shouldKeep = true;
        
        // Get the set of registers defined by this instruction
        std::set<std::string> defs;
        std::set<std::string> uses;
        extractDefUse(line, defs, uses);
        
        // Check if this instruction has side effects (must always keep)
        bool hasSideEffects = 
            dynamic_cast<PrintIRLine*>(line) != nullptr ||
            dynamic_cast<StoreIrLineMem*>(line) != nullptr ||
            dynamic_cast<CallIRLine*>(line) != nullptr ||
            dynamic_cast<BIRLine*>(line) != nullptr ||
            dynamic_cast<JIRLine*>(line) != nullptr ||
            dynamic_cast<LabelIRLine*>(line) != nullptr;
        
        if (!hasSideEffects && !defs.empty()) {
            // Check if all defined registers are dead
            bool allDead = true;
            for (const std::string& def : defs) {
                // Check if this register is live out (used later)
                if (i < liveness.liveness.size()) {
                    if (liveness.liveness[i].liveOut.find(def) != liveness.liveness[i].liveOut.end()) {
                        allDead = false;
                        break;
                    }
                }
            }
            
            // If all definitions are dead and no side effects, we can remove this instruction
            if (allDead) {
                shouldKeep = false;
            }
        }
        
        if (shouldKeep) {
            optimizedLines.push_back(line);
        }
        // Otherwise, we skip this instruction (it's dead code)
    }
    
    return optimizedLines;
}

// Constant Folding: Evaluate constant expressions at compile time
std::vector<IRLine*> IROptimizer::constantFolding(const std::vector<IRLine*>& lines) {
    // TODO: Implement constant folding
    // Algorithm:
    // 1. Identify instructions with immediate operands
    // 2. For math operations with both operands immediate, compute result
    // 3. Replace instruction with load of computed constant
    // 4. For comparisons with immediate operands, compute boolean result
    
    return lines; // Return unchanged for now
}

// Common Subexpression Elimination: Reuse results of identical expressions
// 
// Algorithm: Forward dataflow analysis to track which variables are cached in registers.
// 
// Key idea: When we load a variable from memory (load_mem), we cache it in a register.
// Subsequent loads of the same variable can reuse the cached register instead of
// reloading from memory, UNLESS:
//   1. The variable was stored to (store_mem) - cache is invalidated
//   2. A function was called (call) - all caches invalidated (function might modify any variable)
//   3. At merge points (where control flow paths join), we only keep caches that are
//      available on ALL incoming paths (intersection)
//
// This handles loops correctly: if a variable is modified in a loop, the cache is killed,
// so when we loop back, the cache won't be available at the merge point.
std::vector<IRLine*> IROptimizer::commonSubexpressionElimination(const std::vector<IRLine*>& lines) {
    if (lines.empty()) {
        return lines;
    }
    
    // Step 1: Build control flow graph (which instructions can reach which others)
    std::map<std::string, size_t> labelToIndex;
    std::map<size_t, std::vector<size_t>> successors;
    buildControlFlow(lines, labelToIndex, successors);
    
    // Step 2: Build predecessors map (reverse of successors - which instructions can reach this one)
    std::map<size_t, std::vector<size_t>> predecessors;
    for (const auto& succPair : successors) {
        size_t from = succPair.first;
        for (size_t to : succPair.second) {
            predecessors[to].push_back(from);
        }
    }
    
    // Data structure to represent a cached variable: (Var*, levels_down) -> register name
    using VarKey = std::pair<const Var*, int>;
    
    // For each instruction, track available variable caches
    // availableIn[i] = variables available (cached) before instruction i
    // availableOut[i] = variables available (cached) after instruction i
    std::vector<std::map<VarKey, std::string>> availableIn(lines.size());
    std::vector<std::map<VarKey, std::string>> availableOut(lines.size());
    
    // Forward dataflow analysis: compute available variable caches
    bool changed = true;
    while (changed) {
        changed = false;
        
        for (size_t i = 0; i < lines.size(); ++i) {
            // Available-in[i] = intersection of available-out of all predecessors
            // At merge points, only keep caches available on ALL paths
            std::map<VarKey, std::string> newAvailableIn;
            
            if (predecessors.find(i) != predecessors.end() && !predecessors[i].empty()) {
                // Start with the first predecessor's available-out
                size_t firstPred = predecessors[i][0];
                newAvailableIn = availableOut[firstPred];
                
                // Intersect with all other predecessors
                for (size_t j = 1; j < predecessors[i].size(); ++j) {
                    size_t predIdx = predecessors[i][j];
                    std::map<VarKey, std::string> intersection;
                    for (const auto& entry : newAvailableIn) {
                        auto it = availableOut[predIdx].find(entry.first);
                        if (it != availableOut[predIdx].end() && it->second == entry.second) {
                            // Same variable cached in same register on this path
                            intersection[entry.first] = entry.second;
                        }
                    }
                    newAvailableIn = intersection;
                }
            }
            // If no predecessors (entry point), start with empty set
            
            // Compute available-out[i] based on instruction
            std::map<VarKey, std::string> newAvailableOut = newAvailableIn;
            
            if (auto* loadMemLine = dynamic_cast<LoadIrLineMem*>(lines[i])) {
                // load_mem generates a cache entry
                Var* var = loadMemLine->getVariable();
                int levelsDown = loadMemLine->getLevelsDown();
                VarKey cacheKey(var, levelsDown);
                Register dest = loadMemLine->operands[0];
                newAvailableOut[cacheKey] = dest.name;
            } else if (dynamic_cast<CallIRLine*>(lines[i])) {
                // Function call kills all caches (might modify any variable)
                newAvailableOut.clear();
            } else if (auto* storeMemLine = dynamic_cast<StoreIrLineMem*>(lines[i])) {
                // store_mem kills cache for this specific variable
                Var* var = storeMemLine->getVariable();
                int levelsDown = storeMemLine->getLevelsDown();
                VarKey cacheKey(var, levelsDown);
                newAvailableOut.erase(cacheKey);
            }
            // Other instructions don't affect variable caches
            
            // Check if anything changed
            if (newAvailableIn != availableIn[i] || newAvailableOut != availableOut[i]) {
                changed = true;
                availableIn[i] = newAvailableIn;
                availableOut[i] = newAvailableOut;
            }
        }
    }
    
    // Now use the analysis results to optimize the code
    std::vector<IRLine*> optimizedLines;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (auto* loadMemLine = dynamic_cast<LoadIrLineMem*>(lines[i])) {
            Var* var = loadMemLine->getVariable();
            int levelsDown = loadMemLine->getLevelsDown();
            VarKey cacheKey(var, levelsDown);
            
            // Check if this variable is available (cached) before this instruction
            auto it = availableIn[i].find(cacheKey);
            if (it != availableIn[i].end()) {
                // Variable is cached - replace load_mem with load from cached register
                Register dest = loadMemLine->operands[0];
                Register cachedSrc;
                cachedSrc.name = it->second;
                cachedSrc.type = dest.type;
                cachedSrc.is_immediate = false;
                
                LoadIRLine* newLoad = new LoadIRLine(dest, cachedSrc);
                optimizedLines.push_back(newLoad);
            } else {
                // Variable not cached - keep the original load_mem
                optimizedLines.push_back(lines[i]);
            }
        } else {
            // Other instructions - pass through unchanged
            optimizedLines.push_back(lines[i]);
        }
    }
    
    return optimizedLines;
}


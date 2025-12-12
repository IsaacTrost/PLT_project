#include "code_generator.hpp"
#include <algorithm>

CodeGenerator::CodeGenerator(ASTNode* ast, ScopeManager&& scopeManager, IRVisitor* irVisitor, const std::vector<FunctionLiveness>& functionLiveness) 
    : ast(ast), scopeManager(std::move(scopeManager)), irVisitor(irVisitor), functionLiveness(functionLiveness) {}

std::string CodeGenerator::generateCode() {
    std::string code = "";
    // for (const auto& function : functionLiveness) {
    //     code += generateFunctionCode(irVisitor->getFunctions()[function.first], function.second);
    // }
    return code;
}

std::string CodeGenerator::generateFunctionCode(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness) {
    std::string code = "";
    generateRegisterMap(lines, liveness);
    for (const auto& line : lines) {
    }
    return code;
}

int extractIndex(const std::string& name) {
    // Checking to ensure the first character is a 't'
    if (name.empty() || name[0] != 't') {
        return -1;
    }
    return std::stoi(name.substr(1));
}
void CodeGenerator::generateRegisterMap(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness) {
    // TODO: Implement register mapping logic
    // This function should analyze the IR lines and populate registerMap
    // which maps virtual registers (e.g., "t0") to MIPS registers (e.g., "$t0")
    
    // Clear existing register map
    registerMap.clear();
    registerMap["a0"] = "$a0";
    int k = 16;

    std::vector<bool> inGraph;
    std::vector<std::vector<int>> interferenceGraph;
    std::vector<int> colors;
    
    // Iterate through IR lines and identify virtual registers
    for (const auto& line : lines) {
        for (const auto& operand : line->operands) {
            if (operand.name.find("t") != std::string::npos) {
                int index = extractIndex(operand.name);
                if (inGraph.size() <= index) {
                    inGraph.resize(index + 1);
                    interferenceGraph.resize(index + 1);
                    colors.resize(index + 1);
                }
                inGraph[index] = true;
                interferenceGraph[index] = std::vector<int>();
                colors[index] = -1;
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
        // Check if line at index i is a function call by dynamic_cast (works if polymorphic and RTTI enabled)
        if (i < liveness.lines.size() && liveness.lines[i]) {
            IRLine* line = liveness.lines[i];
            // Try dynamic_cast to CallIRLine*
            // Note: This requires IRLine to be polymorphic (at least one virtual method)
            if (dynamic_cast<CallIRLine*>(line) != nullptr) {
                for(const auto& reg : info.liveIn) {
                    int index = extractIndex(reg);
                    if (index == -1) {
                        continue;
                    }
                    int size = interferenceGraph.size()-k;
                    for(int j = size; j < size+8; ++j) {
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
                if(live_edges < k) {
                    stack.push_back(i);
                }
                if(live_edges > highest_degree) {
                    highest_degree = live_edges;
                    highest_degree_index = i;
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
        colors[index] = valid_color;
        inGraph[index] = true;
    }
    // Writing it to the register map
    for(int i = 0; i < colors.size()-k; ++i) {
        if(colors[i] == -1) {
            registerMap["t" + std::to_string(i)] = "none";
        }
        registerMap["t" + std::to_string(i)] = "$t" + std::to_string(colors[i]);
    }
}
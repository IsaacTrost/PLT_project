#ifndef IR_OPTIMIZER_HPP
#define IR_OPTIMIZER_HPP

#include <string>
#include <vector>
#include <set>
#include <map>
#include "ir_visitor.hpp"

// Data structure to hold liveness information for each IR line
struct LivenessInfo {
    std::set<std::string> liveIn;   // Registers/variables live before this line
    std::set<std::string> liveOut;  // Registers/variables live after this line
    std::set<std::string> def;      // Registers/variables defined (written) by this line
    std::set<std::string> use;       // Registers/variables used (read) by this line
};

// Liveness analysis result for a function
struct FunctionLiveness {
    std::vector<IRLine*> lines;                    // The IR lines in order
    std::vector<LivenessInfo> liveness;           // Liveness info for each line (same index)
    std::map<std::string, size_t> labelToIndex;    // Map from label name to line index
    std::map<size_t, std::vector<size_t>> successors; // Map from line index to successor indices
};

class IROptimizer {
public:
    IROptimizer();
    std::string optimize(const std::string& ir, IRVisitor* irVisitor);
    
    // Perform liveness analysis on a function
    FunctionLiveness analyzeLiveness(const std::vector<IRLine*>& functionLines);
    
private:
    // Helper functions for liveness analysis
    void extractDefUse(IRLine* line, std::set<std::string>& def, std::set<std::string>& use);
    void buildControlFlow(const std::vector<IRLine*>& lines, 
                         std::map<std::string, size_t>& labelToIndex,
                         std::map<size_t, std::vector<size_t>>& successors);
    bool isRegisterName(const std::string& name);
    
    // Optimization passes
    std::vector<IRLine*> copyPropagation(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness);
    std::vector<IRLine*> deadCodeElimination(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness);
    std::vector<IRLine*> constantFolding(const std::vector<IRLine*>& lines);
    std::vector<IRLine*> commonSubexpressionElimination(const std::vector<IRLine*>& lines);
};

#endif /* IR_OPTIMIZER_HPP */


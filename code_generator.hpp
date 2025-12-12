#ifndef CODE_GENERATOR_HPP
#define CODE_GENERATOR_HPP

#include "astnode.hpp"
#include <string>
#include <vector>
#include <map>
#include <set>
#include "scope_manager.hpp"
#include "ir_visitor.hpp"
#include "ir_optimizer.hpp"

class CodeGenerator {
public:
    CodeGenerator(ASTNode* ast, ScopeManager&& scopeManager, 
                  IRVisitor* irVisitor, const std::vector<FunctionLiveness>& functionLiveness);
    std::string generateCode();
    
private:
    ASTNode* ast;
    ScopeManager scopeManager;
    IRVisitor* irVisitor;
    const std::vector<FunctionLiveness>& functionLiveness;
    
    // Register allocation
    std::map<std::string, std::string> registerMap;  // Maps virtual register (t0) to MIPS register ($t0)
    std::map<std::string, int> variableStackOffset;  // Maps variable name to stack offset
    int stackOffset;
    
    // MIPS register pools
    std::vector<std::string> tempRegisters;  // $t0-$t9
    std::vector<std::string> savedRegisters;  // $s0-$s7
    std::set<std::string> usedRegisters;      // Currently allocated registers
    
    // Helper methods
    void generateRegisterMap(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness);
    std::string allocateRegister(const std::string& virtualReg, const std::set<std::string>& liveSet);
    void freeRegister(const std::string& mipsReg);
    std::string getMIPSRegister(const std::string& virtualReg);
    std::string generateFunctionCode(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness);
    std::string generateIRLineCode(IRLine* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string getVariableStackLocation(const std::string& varName);
};

#endif /* CODE_GENERATOR_HPP */
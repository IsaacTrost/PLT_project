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
    int spilledOffset;
    // MIPS register pools
    std::vector<std::string> tempRegisters;  // $t0-$t9
    std::vector<std::string> savedRegisters;  // $s0-$s7
    std::set<std::string> usedRegisters;      // Currently allocated registers
    std::map<std::string, int> spilledRegisters;   // Registers that have been spilled to memory
    
    // Helper methods
    std::pair<int, int> generateRegisterMap(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness, int k, DataType typey);
    std::string allocateRegister(const std::string& virtualReg, const std::set<std::string>& liveSet);
    void freeRegister(const std::string& mipsReg);
    std::string getMIPSRegister(const std::string& virtualReg);
    std::string generateFunctionCode(const std::vector<IRLine*>& lines, const FunctionLiveness& liveness);
    std::string generateIRLineCode(IRLine* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string getVariableStackLocation(const std::string& varName);
    std::string load_from_mem(const std::string& reg, Var* variable, int levels_down);
    std::string store_to_mem(const std::string& reg, Var* variable, int levels_down);
    std::string handleSpillRead(Register reg, std::string reg_name);
    std::string handleSpillWrite(Register reg, std::string reg_name);
    // IR line type handlers (skeletons)
    std::string handleLoadIRLine(LoadIRLine* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string handleLoadIrLineMem(LoadIrLineMem* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string handleStoreIRLine(StoreIRLine* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string handleStoreIrLineMem(StoreIrLineMem* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string handlePrintIRLine(PrintIRLine* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string handleBIRLine(BIRLine* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string handleJIRLine(JIRLine* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string handleCallIRLine(CallIRLine* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string handleMathIRLine(MathIRLine* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string handleCvtIntToFloatIRLine(CvtIntToFloatIRLine* line, const LivenessInfo& liveness, size_t lineIndex);
    std::string handleLabelIRLine(LabelIRLine* line, const LivenessInfo& liveness, size_t lineIndex);
};

#endif /* CODE_GENERATOR_HPP */
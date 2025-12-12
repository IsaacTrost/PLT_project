#ifndef COMPILER_CONTEXT_HPP
#define COMPILER_CONTEXT_HPP

#include <string>
#include <vector>
#include "astnode.hpp"
#include "scope_manager.hpp"
#include "ir_visitor.hpp"
#include "ir_optimizer.hpp"

struct CompilerContext {
    std::string inputFile;
    std::string outputFile;
    ScopeManager scopeManager;
    
    ASTNode* ast = nullptr;
    std::string ir;  // Intermediate Representation (string format)
    IRVisitor* irVisitor = nullptr;  // IR visitor with functions and globalVariables arrays
    
    // Liveness analysis results for each function
    std::vector<FunctionLiveness> functionLiveness;
};

#endif /* COMPILER_CONTEXT_HPP */
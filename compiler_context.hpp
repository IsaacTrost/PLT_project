#ifndef COMPILER_CONTEXT_HPP
#define COMPILER_CONTEXT_HPP

#include <string>
#include "astnode.hpp"
#include "scope_manager.hpp"

struct CompilerContext {
    std::string inputFile;
    std::string outputFile;
    ScopeManager scopeManager;
    
    ASTNode* ast = nullptr;
    std::string ir;  // Intermediate Representation
};

#endif /* COMPILER_CONTEXT_HPP */
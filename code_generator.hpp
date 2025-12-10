#ifndef CODE_GENERATOR_HPP
#define CODE_GENERATOR_HPP

#include "astnode.hpp"
#include <string>
#include "scope_manager.hpp"

class CodeGenerator {
    public:
    CodeGenerator(ASTNode* ast, ScopeManager scopeManager);
    std::string generateCode();
    
private:
    ASTNode* ast;
    ScopeManager scopeManager;
};

#endif /* CODE_GENERATOR_HPP */
#ifndef IR_GENERATOR_HPP
#define IR_GENERATOR_HPP

#include "astnode.hpp"
#include "scope_manager.hpp"
#include <string>

class IRGenerator {
private:
    ASTNode* ast;
    ScopeManager scopeManager;
    
public:
    IRGenerator(ASTNode* ast, ScopeManager scopeManager);
    std::string generateIR();
};

#endif /* IR_GENERATOR_HPP */


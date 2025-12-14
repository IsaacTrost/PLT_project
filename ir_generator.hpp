#ifndef IR_GENERATOR_HPP
#define IR_GENERATOR_HPP

#include "astnode.hpp"
#include "scope_manager.hpp"
#include "ir_visitor.hpp"
#include <string>

class IRGenerator {
private:
    ASTNode* ast;
    ScopeManager scopeManager;
    IRVisitor* visitor;  // Store the visitor so it can be accessed later
    
public:
    IRGenerator(ASTNode* ast, ScopeManager&& scopeManager);
    ~IRGenerator();
    std::string generateIR();
    IRVisitor* getVisitor() const { return visitor; }
    ScopeManager moveScopeManager() { return std::move(scopeManager); }
};

#endif /* IR_GENERATOR_HPP */


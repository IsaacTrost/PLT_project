#include "ir_generator.hpp"
#include "ir_visitor.hpp"
#include "astnode.hpp"
#include "scope_manager.hpp"
#include <string>

IRGenerator::IRGenerator(ASTNode* ast, ScopeManager scopeManager) 
    : ast(ast), scopeManager(scopeManager) {
}

std::string IRGenerator::generateIR() {
    // TODO: Implement IR generation from AST
    if (!ast) {
        return "";
    }
    
    // Use IR visitor to generate IR from AST
    IRVisitor visitor(&scopeManager);
    ast->accept(&visitor);
    return visitor.getIR();
}


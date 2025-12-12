#include "ir_generator.hpp"
#include "ir_visitor.hpp"
#include "astnode.hpp"
#include "scope_manager.hpp"
#include <string>

IRGenerator::IRGenerator(ASTNode* ast, ScopeManager&& scopeManager) 
    : ast(ast), scopeManager(std::move(scopeManager)), visitor(nullptr) {
}

IRGenerator::~IRGenerator() {
    // Visitor is owned by CompilerContext after getVisitor() is called
    // Don't delete here - it will be cleaned up by CompilerContext
}

std::string IRGenerator::generateIR() {
    // TODO: Implement IR generation from AST
    if (!ast) {
        return "";
    }
    
    // Use IR visitor to generate IR from AST
    // Store visitor as member so it can be accessed later for optimization
    visitor = new IRVisitor(&scopeManager);
    ast->accept(visitor);
    return visitor->getIR();
}


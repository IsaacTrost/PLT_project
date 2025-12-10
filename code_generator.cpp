#include "code_generator.hpp"

CodeGenerator::CodeGenerator(ASTNode* ast, ScopeManager scopeManager) 
    : ast(ast), scopeManager(scopeManager) {}

std::string CodeGenerator::generateCode() {
    // TODO: Implement code generation from IR or AST
    return "";
} 
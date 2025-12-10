#include "astnode.hpp"
#include <iostream>


void printIndent(int indent) {
    for (int i = 0; i < indent; ++i) std::cout << " ";
}

// ProgramNode implementation
ProgramNode::~ProgramNode() {
    for (auto& decl : declarations) delete decl;
}

void ProgramNode::addDecl(DeclNode* decl) {
    declarations.push_back(decl);
}

void ProgramNode::print(int indent) const {
    printIndent(indent);
    std::cout << "ProgramNode:\n";
    for (auto& decl : declarations) decl->print(indent + 2);
}

void ProgramNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// ParamNode implementation
ParamNode::~ParamNode() {
    delete name;
}

void ParamNode::print(int indent) const {
    printIndent(indent);
    std::cout << "Param: " << *name << " : " << type << "\n";
}

void ParamNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// FunDecNode implementation
FunDecNode::~FunDecNode(){
    for(auto& c : *code) delete c;
    for(auto& param : *param_list) delete param;
    delete name;
}

void FunDecNode::print(int indent) const {
    printIndent(indent);
    std::cout << "FunctionDeclaration: " << *name << " : " << type << "\n";
    printIndent(indent + 2);
    std::cout << "Parameters:\n";
    for (auto& param : *param_list) {
        param->print(indent + 4);
    }
    printIndent(indent + 2);
    std::cout << "Body:\n";
    for (auto& c : *code) {
        c->print(indent + 4);
    }
}

void FunDecNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// VarDecNode implementation
VarDecNode::~VarDecNode() {
    delete name;
    delete expr;
}



void VarDecNode::print(int indent) const {
    printIndent(indent);
    std::cout << "VarDeclaration: " << *name << " : " << (type) << "\n";
    printIndent(indent + 2);
    std::cout << "Initializer:\n";
    expr->print(indent + 4);
}

void VarDecNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// LetDecNode implementation
LetDecNode::~LetDecNode() {
    delete name;
    delete expr;
}

void LetDecNode::print(int indent) const {
    printIndent(indent);
    std::cout << "LetDeclaration: " << *name << " : " << (type) << "\n";
    printIndent(indent + 2);
    std::cout << "Initializer:\n";
    expr->print(indent + 4);
}

void LetDecNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// LiteralExprNode implementation
LiteralExprNode::~LiteralExprNode() {}

void LiteralExprNode::print(int indent) const {
    printIndent(indent);
    std::cout << "Literal: ";
    switch(type) {
        case DataType::INT:
            std::cout << value.i << " (int)\n";
            break;
        case DataType::FLOAT:
            std::cout << value.f << " (float)\n";
            break;
        case DataType::BOOL:
            std::cout << (value.b ? "true" : "false") << " (bool)\n";
            break;
        default:
            std::cout << "Unknown type\n";
            break;
    }
}

void LiteralExprNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// BinaryExprNode implementation
BinaryExprNode::~BinaryExprNode() {
    delete left;
    delete right;
    delete op;
}

void BinaryExprNode::print(int indent) const {
    printIndent(indent);
    std::cout << "BinaryExpr: " << *op << "\n";
    printIndent(indent + 2);
    std::cout << "Left:\n";
    left->print(indent + 4);
    printIndent(indent + 2);
    std::cout << "Right:\n";
    right->print(indent + 4);
}

void BinaryExprNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// UnaryExprNode implementation
UnaryExprNode::~UnaryExprNode() {
    delete expr;
    delete op;
}

void UnaryExprNode::print(int indent) const {
    printIndent(indent);
    std::cout << "UnaryExpr: " << *op << "\n";
    expr->print(indent + 2);
}

void UnaryExprNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// IdentifierExprNode implementation
IdentifierExprNode::~IdentifierExprNode() {
    delete name;
}

void IdentifierExprNode::print(int indent) const {
    printIndent(indent);
    std::cout << "Identifier: " << *name << "\n";
}

void IdentifierExprNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// FunctionCallExprNode implementation
FunctionCallExprNode::~FunctionCallExprNode() {
    delete name;
    for (auto& arg : *args) delete arg;
    delete args;
}

void FunctionCallExprNode::print(int indent) const {
    printIndent(indent);
    std::cout << "FunctionCall: " << *name << "\n";
    printIndent(indent + 2);
    std::cout << "Arguments:\n";
    for (auto& arg : *args) {
        arg->print(indent + 4);
    }
}   

void FunctionCallExprNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// PrintStmtNode implementation
PrintStmtNode::~PrintStmtNode() {
    delete expr;
}

void PrintStmtNode::print(int indent) const {
    printIndent(indent);
    std::cout << "PrintStatement:\n";
    expr->print(indent + 2);
}

void PrintStmtNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// AssignmentStmtNode implementation
AssignmentStmtNode::~AssignmentStmtNode() {
    delete name;
    delete expr;
}

void AssignmentStmtNode::print(int indent) const {
    printIndent(indent);
    std::cout << "Assignment: " << *name << "\n";
    printIndent(indent + 2);
    std::cout << "Value:\n";
    expr->print(indent + 4);
}

void AssignmentStmtNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// IfStmtNode implementation
IfStmtNode::~IfStmtNode() {
    delete condition;
    if (then_block) {
        for (auto& item : *then_block) delete item;
        delete then_block;
    }
    if (else_block) {
        for (auto& item : *else_block) delete item;
        delete else_block;
    }
}

void IfStmtNode::print(int indent) const {
    printIndent(indent);
    std::cout << "IfStatement:\n";
    printIndent(indent + 2);
    std::cout << "Condition:\n";
    condition->print(indent + 4);
    printIndent(indent + 2);
    std::cout << "Then:\n";
    if (then_block) {
        for (auto& item : *then_block) {
            item->print(indent + 4);
        }
    }
    if (else_block) {
        printIndent(indent + 2);
        std::cout << "Else:\n";
        for (auto& item : *else_block) {
            item->print(indent + 4);
        }
    }
}

void IfStmtNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// WhileStmtNode implementation
WhileStmtNode::~WhileStmtNode() {
    delete condition;
    if (block) {
        for (auto& item : *block) delete item;
        delete block;
    }
}

void WhileStmtNode::print(int indent) const {
    printIndent(indent);
    std::cout << "WhileStatement:\n";
    printIndent(indent + 2);
    std::cout << "Condition:\n";
    condition->print(indent + 4);
    printIndent(indent + 2);
    std::cout << "Body:\n";
    if (block) {
        for (auto& item : *block) {
            item->print(indent + 4);
        }
    }
}

void WhileStmtNode::accept(Visitor* visitor) {
    visitor->visit(this);
}

// ReturnStmtNode implementation
ReturnStmtNode::~ReturnStmtNode() {
    delete expr;
}

void ReturnStmtNode::print(int indent) const {
    printIndent(indent);
    std::cout << "ReturnStatement:\n";
    expr->print(indent + 2);
}

void ReturnStmtNode::accept(Visitor* visitor) {
    visitor->visit(this);
}
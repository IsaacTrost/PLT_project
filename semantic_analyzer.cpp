#include "semantic_analyzer.hpp"

// Scope constructor and destructor implementations
Scope::Scope() {
  // Default constructor - map will initialize itself
}

Scope::~Scope() {
  // Note: We don't delete pointers in vars map because ScopeManager owns them
  // The pointers are stored in ScopeManager::uuids and deleted there
}

// Base visitor methods
void scopeVisitor::visit(ASTNode* node) {
  // Default implementation for base ASTNode
  (void)node;
}

void scopeVisitor::visit(DeclNode* node) {
  // Default implementation - this should not normally be called directly
  // DeclNode is abstract, specific types (FunDecNode, VarDecNode, etc.) are visited instead
  (void)node;
}

void scopeVisitor::visit(CodeItemNode* node) {
  // Default implementation - this should not normally be called directly
  // CodeItemNode is abstract, specific types (statements, declarations) are visited instead
  (void)node;
}

void scopeVisitor::visit(ProgramNode* node) {
  scopeManager->addScope(false);
  for(auto& decl : node->declarations) {
    decl->accept(this);
  }
  scopeManager->exitScope();
}

void scopeVisitor::visit(ParamNode* node) {
  scopeManager->addVar(*node);
}

void scopeVisitor::visit(FunDecNode* node) {
  scopeManager->addFun(node, false);
  scopeManager->addScope(true);
  scopeManager->setCurrentReturnType(node);
  for(auto& param : *node->param_list) {
    
    param->accept(this);
  }
  for(auto& code : *node->code) {
    code->accept(this);
  }
  scopeManager->exitScope();
}

void scopeVisitor::visit(VarDecNode* node) {
  node->expr->accept(this);
  scopeManager->addVar(*node);
  scopeManager->addDeclarationToNode(node);
}

void scopeVisitor::visit(LetDecNode* node) {
  node->expr->accept(this);
  scopeManager->addVar(*node);
  scopeManager->addDeclarationToNode(node);
}

void scopeVisitor::visit(LiteralExprNode* node) {
  // do nothing
  (void)node;
}

void scopeVisitor::visit(BinaryExprNode* node) {
  node->left->accept(this);
  node->right->accept(this);
}

void scopeVisitor::visit(UnaryExprNode* node) {
  node->expr->accept(this);
}

void scopeVisitor::visit(IdentifierExprNode* node) {
  scopeManager->addVarToNode(node);
}

void scopeVisitor::visit(FunctionCallExprNode* node) {
  scopeManager->addFunctionToNode(node);
  for(auto& arg : *node->args) {
    arg->accept(this);
  }
}

void scopeVisitor::visit(PrintStmtNode* node) {
  node->expr->accept(this);
}

void scopeVisitor::visit(AssignmentStmtNode* node) {
  scopeManager->addAssignmentToNode(node);
  node->expr->accept(this);
}

void scopeVisitor::visit(IfStmtNode* node) {
  scopeManager->addScope(false);
  node->condition->accept(this);
  for(auto& code : *node->then_block) {
    code->accept(this);
  }
  scopeManager->exitScope();
  scopeManager->addScope(false);
  if(node->else_block) {
    for(auto& code : *node->else_block) {
      code->accept(this);
    }
  }
  scopeManager->exitScope();
}

void scopeVisitor::visit(WhileStmtNode* node) {
  scopeManager->addScope(false);
  node->condition->accept(this);
  for(auto& code : *node->block) {
    code->accept(this);
  }
  scopeManager->exitScope();
}

void scopeVisitor::visit(ReturnStmtNode* node) {
  scopeManager->addReturnToNode(node);
  node->expr->accept(this);
}

void scopeVisitor::visit(StatementNode* node) {
  node->accept(this);
} 

ScopeManager SemanticAnalyzer::analyze() {
    // fill code here
    ScopeManager scopeManager;
    scopeVisitor visitor(&scopeManager);
    root->accept(&visitor);
    TypeVisitor typeVisitor(&scopeManager);
    root->accept(&typeVisitor);
    CtrlFlowVisitor ctrlFlowVisitor;
    root->accept(&ctrlFlowVisitor);
    return scopeManager;

}

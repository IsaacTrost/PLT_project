#include "ctrl_flow_visitor.hpp"

#include "scope_manager.hpp"

// Base visitor methods
void CtrlFlowVisitor::visit(ASTNode* node) {
  // Default implementation for base ASTNode
  (void)node;
}

void CtrlFlowVisitor::visit(DeclNode* node) {
  // Default implementation - this should not normally be called directly
  // DeclNode is abstract, specific types (FunDecNode, VarDecNode, etc.) are visited instead
  (void)node;
}

void CtrlFlowVisitor::visit(CodeItemNode* node) {
  // Default implementation - this should not normally be called directly
  // CodeItemNode is abstract, specific types (statements, declarations) are visited instead
  (void)node;
}

void CtrlFlowVisitor::visit(ProgramNode* node) {
  for(auto& decl : node->declarations) {
    decl->accept(this);
  }
}

void CtrlFlowVisitor::visit(ParamNode* node) {
    // do nothing
    (void)node;
}

void CtrlFlowVisitor::visit(FunDecNode* node) {
  for(auto& param : *node->param_list) {
    param->accept(this);
  }
  bool returned = false;
  for(auto& code : *node->code) {
    if(returned){
      throw SemanticException(SemanticErrorType::UNREACHABLE_CODE, SemanticErrorContext::Identifier(*node->name));
    }
    returned_map[code] = false;
    code->accept(this);
    if(returned_map[code]){
        returned = true;
    }
  }
  if(!returned){
    throw SemanticException(SemanticErrorType::MISSING_RETURN, SemanticErrorContext::Function(*node->name));
  }
}

void CtrlFlowVisitor::visit(VarDecNode* node) {
  (void)node;
}

void CtrlFlowVisitor::visit(LetDecNode* node) {
  (void)node;
}

void CtrlFlowVisitor::visit(LiteralExprNode* node) {
  // do nothing
  (void)node;
}

void CtrlFlowVisitor::visit(BinaryExprNode* node) {
  (void)node;
}

void CtrlFlowVisitor::visit(UnaryExprNode* node) {
  (void)node;
}

void CtrlFlowVisitor::visit(IdentifierExprNode* node) {
  (void)node;
}

void CtrlFlowVisitor::visit(FunctionCallExprNode* node) {
  (void)node;
}

void CtrlFlowVisitor::visit(PrintStmtNode* node) {
  (void)node;
}

void CtrlFlowVisitor::visit(AssignmentStmtNode* node) {
  (void)node;
}

void CtrlFlowVisitor::visit(IfStmtNode* node) {
  returned_map[node] = false;
  bool returned_if = false;
  for(auto& code : *node->then_block) {
    if(returned_if){
      throw SemanticException(SemanticErrorType::UNREACHABLE_CODE, SemanticErrorContext::Identifier("unknown"));
    }
    code->accept(this);
    if(returned_map[code]){
      returned_if = true;
    }
  }
  bool returned_else = false;
  if(node->else_block) {
    for(auto& code : *node->else_block) {
      if(returned_else){
        throw SemanticException(SemanticErrorType::UNREACHABLE_CODE, SemanticErrorContext::Identifier("unknown"));
      }
      code->accept(this);
      if(returned_map[code]){
        returned_else = true;
      }
    }
  }
  if(returned_if && returned_else){
    returned_map[node] = true;
  }
}

void CtrlFlowVisitor::visit(WhileStmtNode* node) {
  returned_map[node] = false;
  bool returned_while = false;
  for(auto& code : *node->block) {
    if(returned_while){
      throw SemanticException(SemanticErrorType::UNREACHABLE_CODE, SemanticErrorContext::Identifier("unknown"));
    }
    code->accept(this);
    if(returned_map[code]){
      returned_while = true;
    }
  }
}

void CtrlFlowVisitor::visit(ReturnStmtNode* node) {
  node->expr->accept(this);
  returned_map[node] = true;
}

void CtrlFlowVisitor::visit(StatementNode* node) {
  node->accept(this);
} 
#include "type_visitor.hpp"

bool isTypeCompatible(DataType target, DataType source) {
    if(target == source) {
        return true;
    }
    if(source == DataType::INT){
        return true;
    }
    if(target == DataType::INT && source == DataType::BOOL){
        return true;
    }
    return false;
}

// Base visitor methods
void TypeVisitor::visit(ASTNode* node) {
  // Default implementation for base ASTNode
  (void)node;
}

void TypeVisitor::visit(DeclNode* node) {
  // Default implementation - this should not normally be called directly
  // DeclNode is abstract, specific types (FunDecNode, VarDecNode, etc.) are visited instead
  (void)node;
}

void TypeVisitor::visit(CodeItemNode* node) {
  // Default implementation - this should not normally be called directly
  // CodeItemNode is abstract, specific types (statements, declarations) are visited instead
  (void)node;
}

void TypeVisitor::visit(ProgramNode* node) {
  for(auto& decl : node->declarations) {
    decl->accept(this);
  }
}

void TypeVisitor::visit(ParamNode* node) {
    // do nothing
    (void)node;
}

void TypeVisitor::visit(FunDecNode* node) {
  for(auto& param : *node->param_list) {
    param->accept(this);
  }
  for(auto& code : *node->code) {
    code->accept(this);
  }
}

void TypeVisitor::visit(VarDecNode* node) {
  node->expr->accept(this);
  type_map[node] = node->type;
  if(!isTypeCompatible(node->type, type_map[node->expr])){
    throw SemanticException(SemanticErrorType::VAR_DECL_TYPE_MISMATCH, SemanticErrorContext::IdentifierTypeMismatch(*node->name, node->type, type_map[node->expr]));
  }
}

void TypeVisitor::visit(LetDecNode* node) {
  node->expr->accept(this);
  type_map[node] = node->type;
  if(!isTypeCompatible(node->type, type_map[node->expr])){
    throw SemanticException(SemanticErrorType::VAR_DECL_TYPE_MISMATCH, SemanticErrorContext::IdentifierTypeMismatch(*node->name, node->type, type_map[node->expr]));
  }
}

void TypeVisitor::visit(LiteralExprNode* node) {
  type_map[node] = node->type;
}

void TypeVisitor::visit(BinaryExprNode* node) {
  node->left->accept(this);
  node->right->accept(this);
  if(*node->op == "+" || *node->op == "-" || *node->op == "*" || *node->op == "/"){
    if(type_map[node->left] == DataType::BOOL || type_map[node->right] == DataType::BOOL){
      throw SemanticException(SemanticErrorType::INVALID_BINARY_OPERATION, SemanticErrorContext::InvalidOperationBetweenTypes(*node->op, type_map[node->left], type_map[node->right]));
    }
    if(type_map[node->left] == DataType::FLOAT || type_map[node->right] == DataType::FLOAT){
      type_map[node] = DataType::FLOAT;
    }
    else{
      type_map[node] = DataType::INT;
    }
  }
  else if(*node->op == "==" || *node->op == "!=" || *node->op == "<" || *node->op == ">" || *node->op == "<=" || *node->op == ">="){
    if((type_map[node->left] == DataType::BOOL || type_map[node->right] == DataType::BOOL) && type_map[node->left] != type_map[node->right]){
      throw SemanticException(SemanticErrorType::INVALID_BINARY_OPERATION, SemanticErrorContext::InvalidOperationBetweenTypes(*node->op, type_map[node->left], type_map[node->right]));
    }
    type_map[node] = DataType::BOOL;
  }
  else{
    throw SemanticException(SemanticErrorType::INVALID_BINARY_OPERATION, SemanticErrorContext::InvalidOperationBetweenTypes(*node->op, type_map[node->left], type_map[node->right]));
  }
}

void TypeVisitor::visit(UnaryExprNode* node) {
  node->expr->accept(this);
  if(*node->op == "-"){
    if(type_map[node->expr] == DataType::BOOL){
      throw SemanticException(SemanticErrorType::INVALID_UNARY_OPERATION, SemanticErrorContext::ActualType(type_map[node->expr]));
    }
    if(type_map[node->expr] == DataType::FLOAT){
      type_map[node] = DataType::FLOAT;
    }
    else{
      type_map[node] = DataType::INT;
    }
  }
  else{
    throw SemanticException(SemanticErrorType::INVALID_UNARY_OPERATION, SemanticErrorContext::ActualType(type_map[node->expr]));
  }
}

void TypeVisitor::visit(IdentifierExprNode* node) {
  type_map[node] = scopeManager->getVar(node).first->typey;
}

void TypeVisitor::visit(FunctionCallExprNode* node) {
  type_map[node] = scopeManager->getVar(node).first->typey;
  if(node->args->size() != ((Function *)scopeManager->getVar(node).first)->args_types.size()){
    throw SemanticException(SemanticErrorType::WRONG_NUMBER_OF_ARGUMENTS, SemanticErrorContext::ArgCount(*node->name, ((Function *)scopeManager->getVar(node).first)->args_types.size(), node->args->size()));
  }
  for(auto& arg : *node->args) {
    arg->accept(this);
  }
  for(long unsigned int i = 0; i < node->args->size(); i++){
    if(!isTypeCompatible(((Function *)scopeManager->getVar(node).first)->args_types[i], type_map[node->args->at(i)])){
      std::vector<DataType> got_types;
      for(auto& arg : *node->args){
        got_types.push_back(type_map[arg]);
      }
      throw SemanticException(SemanticErrorType::INVALID_SIGNATURE, SemanticErrorContext::Signature(*node->name, ((Function *)scopeManager->getVar(node).first)->args_types, got_types));
    }
  }
  
}

void TypeVisitor::visit(PrintStmtNode* node) {
  node->expr->accept(this);
}

void TypeVisitor::visit(AssignmentStmtNode* node) {
  node->expr->accept(this);
  DataType varType = scopeManager->getVar(node).first->typey;
  if(!isTypeCompatible(varType, type_map[node->expr])){
    throw SemanticException(SemanticErrorType::VAR_ASSIGN_TYPE_MISMATCH, SemanticErrorContext::IdentifierTypeMismatch(*node->name, varType, type_map[node->expr]));
  }
}

void TypeVisitor::visit(IfStmtNode* node) {
  node->condition->accept(this);
  if(type_map[node->condition] != DataType::BOOL){
    throw SemanticException(SemanticErrorType::CONDITION_NOT_BOOL, SemanticErrorContext::Identifier("if condition"));
  }
  for(auto& code : *node->then_block) {
    code->accept(this);
  }
  if(node->else_block) {
    for(auto& code : *node->else_block) {
      code->accept(this);
    }
  }
}

void TypeVisitor::visit(WhileStmtNode* node) {
  node->condition->accept(this);
  if(type_map[node->condition] != DataType::BOOL){
    throw SemanticException(SemanticErrorType::CONDITION_NOT_BOOL, SemanticErrorContext::Identifier("while condition"));
  }
  for(auto& code : *node->block) {
    code->accept(this);
  }
}

void TypeVisitor::visit(ReturnStmtNode* node) {
  node->expr->accept(this);
  type_map[node] = scopeManager->getVar(node).first->typey;
  if(!isTypeCompatible(type_map[node], type_map[node->expr])){
    throw SemanticException(SemanticErrorType::RETURN_TYPE_MISMATCH, SemanticErrorContext::ReturnTypeMismatch(scopeManager->getVar(node).first->name, type_map[node], type_map[node->expr]));
  }
}

void TypeVisitor::visit(StatementNode* node) {
  node->accept(this);
} 
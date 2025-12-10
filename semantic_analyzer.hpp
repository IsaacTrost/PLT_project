#ifndef SEMANTIC_ANALYZER_HPP
#define SEMANTIC_ANALYZER_HPP

#include "astnode.hpp"
#include <strings.h>
#include <map>
#include "astnode.hpp"
#include "exception.hpp"
#include "visitor.hpp"
#include "type_visitor.hpp"
#include "ctrl_flow_visitor.hpp"
#include "scope_manager.hpp"

class SemanticAnalyzer {
 private:
    ASTNode* root;
 public:
    explicit SemanticAnalyzer(ASTNode* root) : root(root) {}
    ScopeManager analyze();
};

class debugVisitor : public Visitor {
  public:
    void visit(ASTNode* node) override {
      std::cout << "ProgramNode" << std::endl;
      node->print(0);
    }
};

class scopeVisitor : public Visitor {
  public:
    explicit scopeVisitor(ScopeManager* scopeManager) : scopeManager(scopeManager) {}
    void visit(ASTNode* node) override;
    void visit(ProgramNode* node) override;
    void visit(DeclNode* node) override;
    void visit(CodeItemNode* node) override;
    void visit(ParamNode* node) override;
    void visit(FunDecNode* node) override;
    void visit(VarDecNode* node) override;
    void visit(LetDecNode* node) override;
    void visit(LiteralExprNode* node) override;
    void visit(BinaryExprNode* node) override;
    void visit(UnaryExprNode* node) override;
    void visit(IdentifierExprNode* node) override;
    void visit(FunctionCallExprNode* node) override;
    void visit(PrintStmtNode* node) override;
    void visit(AssignmentStmtNode* node) override;
    void visit(IfStmtNode* node) override;
    void visit(WhileStmtNode* node) override;
    void visit(ReturnStmtNode* node) override;
    void visit(StatementNode* node) override;
  private:
    ScopeManager* scopeManager;
};


#endif // SEMANTIC_ANALYZER_HPP

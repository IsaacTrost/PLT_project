#ifndef TYPE_VISITOR_HPP
#define TYPE_VISITOR_HPP

#include "astnode.hpp"
#include "visitor.hpp"
#include "semantic_analyzer.hpp"
#include "scope_manager.hpp"
#include <map>

class TypeVisitor : public Visitor {
  public:
    TypeVisitor(ScopeManager* scopeManager) : scopeManager(scopeManager) {}
    ~TypeVisitor() = default;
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
    std::map<ASTNode*, DataType> type_map;


};

#endif
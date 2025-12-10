#ifndef VISITOR_HPP
#define VISITOR_HPP

class ASTNode;
class ProgramNode;
class DeclNode;
class CodeItemNode;
class ParamNode;
class FunDecNode;
class VarDecNode;
class LetDecNode;
class LiteralExprNode;
class BinaryExprNode;
class UnaryExprNode;
class IdentifierExprNode;
class FunctionCallExprNode;
class PrintStmtNode;
class AssignmentStmtNode;
class IfStmtNode;
class WhileStmtNode;
class ReturnStmtNode;
class StatementNode;

class Visitor {
 public:
    virtual ~Visitor() = default;

    virtual void visit(ASTNode* node) = 0;
    virtual void visit(ProgramNode* node) = 0;
    virtual void visit(DeclNode* node) = 0;
    virtual void visit(CodeItemNode* node) = 0;
    virtual void visit(ParamNode* node) = 0;
    virtual void visit(FunDecNode* node) = 0;
    virtual void visit(VarDecNode* node) = 0;
    virtual void visit(LetDecNode* node) = 0;
    virtual void visit(LiteralExprNode* node) = 0;
    virtual void visit(BinaryExprNode* node) = 0;
    virtual void visit(UnaryExprNode* node) = 0;
    virtual void visit(IdentifierExprNode* node) = 0;
    virtual void visit(FunctionCallExprNode* node) = 0;
    virtual void visit(PrintStmtNode* node) = 0;
    virtual void visit(AssignmentStmtNode* node) = 0;
    virtual void visit(IfStmtNode* node) = 0;
    virtual void visit(WhileStmtNode* node) = 0;
    virtual void visit(ReturnStmtNode* node) = 0;
    virtual void visit(StatementNode* node) = 0;
};



#endif /* VISITOR_HPP */

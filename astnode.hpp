#ifndef ASTNODE_HPP
#define ASTNODE_HPP

#include <vector>
#include <string>
#include "visitor.hpp"
#include "data_type.hpp"

// Base ASTNode class
class ASTNode {
 public:
    virtual ~ASTNode() = default;
    virtual void print(int indent = 0) const = 0;
    virtual void accept(Visitor* visitor) = 0;
};


enum Var_type{
    LET,
    VAR,
    FUNCTION
};

union Constant{
    float f;
    int i;
    bool b;
};

class CodeItemNode : public ASTNode {};
class DeclNode : public CodeItemNode {};

class ProgramNode : public ASTNode {
 public:
    std::vector<DeclNode*> declarations;
    ~ProgramNode();
    void addDecl(DeclNode* decl);
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class ParamNode: ASTNode {
    public:
    std::string *name;
    DataType type;
    ~ParamNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};
class FunDecNode : public DeclNode {
    public:
    ~FunDecNode();
    std::vector<CodeItemNode*>* code;
    std::string *name;
    std::vector<ParamNode*>* param_list;
    DataType type;
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};


class ExprNode : public ASTNode {
    public:
    virtual void accept(Visitor* visitor) = 0;
};

class VarDecNode : public DeclNode {
    public:
    std::string *name;
    DataType type;
    ExprNode *expr;
    ~VarDecNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class LetDecNode : public VarDecNode {
    public:
    ~LetDecNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class LiteralExprNode : public ExprNode {
    public:
    Constant value;
    DataType type;
    ~LiteralExprNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class BinaryExprNode : public ExprNode {
    public:
    ExprNode *left;
    ExprNode *right;
    std::string *op;
    ~BinaryExprNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class UnaryExprNode : public ExprNode {
    public:
    ExprNode *expr;
    std::string *op;
    ~UnaryExprNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class IdentifierExprNode : public ExprNode {
    public:
    std::string *name;
    ~IdentifierExprNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class FunctionCallExprNode : public ExprNode {
    public:
    std::string *name;
    std::vector<ExprNode*>* args;
    ~FunctionCallExprNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class StatementNode : public CodeItemNode {};

class PrintStmtNode : public StatementNode {
    public:
    ExprNode *expr;
    ~PrintStmtNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class AssignmentStmtNode : public StatementNode {
    public:
    std::string *name;
    ExprNode *expr;
    ~AssignmentStmtNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class IfStmtNode : public StatementNode {
    public:
    ExprNode *condition;
    std::vector<CodeItemNode*> *then_block;
    std::vector<CodeItemNode*> *else_block;
    ~IfStmtNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class WhileStmtNode : public StatementNode {
    public:
    ExprNode *condition;
    std::vector<CodeItemNode*> *block;
    ~WhileStmtNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};

class ReturnStmtNode : public StatementNode {
    public:
    ExprNode *expr;
    ~ReturnStmtNode();
    void print(int indent = 0) const override;
    void accept(Visitor* visitor) override;
};






#endif // ASTNODE_HPP
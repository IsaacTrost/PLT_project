#ifndef IR_VISITOR_HPP
#define IR_VISITOR_HPP

#include "visitor.hpp"
#include "scope_manager.hpp"
#include "astnode.hpp"
#include <string>
#include <vector>

// Forward declarations
class FunDecNode;
class VarDecNode;

struct Register {
    std::string name;
    DataType type;
    bool is_immediate;
    union {
        int int_value;
        float float_value;
    } immediate;
};

class IRLine{
public:
    std::string instruction;
    std::vector<Register> operands;
    std::vector<std::string> real_registers;
    std::string label;  // For branch labels, function labels, etc. (defaults to "")
    virtual ~IRLine();
    virtual void print(int indent = 0) const;
    void accept(Visitor* visitor);
};

// Load instruction: load value into register
class LoadIRLine : public IRLine {
public:
    LoadIRLine(const Register& dest, const Register& source);
    void print(int indent = 0) const override;
private:
    
};

class LoadIrLineMem : public IRLine {
public:
    LoadIrLineMem(const Register& dest, const Var* variable, int levels_down);
    void print(int indent = 0) const override;
    Var* getVariable() const { return variable; }
    int getLevelsDown() const { return levels_down; }
private:
    Var* variable;
    int levels_down;
};

// Store instruction: store value from register
class StoreIRLine : public IRLine {
public:
    StoreIRLine(const Register& dest, const Register& source);
    void print(int indent = 0) const override;
};

class StoreIrLineMem : public IRLine {
public:
    StoreIrLineMem(const Var* variable, const Register& source, int levels_down);
    void print(int indent = 0) const override;
    Var* getVariable() const { return variable; }
    int getLevelsDown() const { return levels_down; }
private:
    Var* variable;
    int levels_down;
};
// Print instruction: print value from register
class PrintIRLine : public IRLine {
public:
    PrintIRLine(const Register& source);
    void print(int indent = 0) const override;
};

// Branch instruction
class BIRLine : public IRLine {
public:
    BIRLine(const Register& op1, const Register& op2, const std::string& label, bool is_equal);
    void print(int indent = 0) const override;
    std::string getTargetLabel() const { return targetLabel; }
    bool getIsEqual() const { return is_equal; }
private:
    std::string targetLabel;
    bool is_equal;
};


// Jump instruction: unconditional jump
class JIRLine : public IRLine {
public:
    JIRLine(const std::string& label);
    void print(int indent = 0) const override;
    std::string getTargetLabel() const { return targetLabel; }
private:
    std::string targetLabel;
};

// Function call instruction
class CallIRLine : public IRLine {
public:
    CallIRLine(const std::string& functionName, int args_count, int levels_down); //args have to be handled before this, and result is always in the first register
    void print(int indent = 0) const override;
    std::string getFunctionName() const { return functionName; };
    int getArgsCount() const { return args_count; };
    int getLevelsDown() const { return levels_down; };
private:
    std::string functionName;
    int args_count;
    int levels_down;
};


// Int math instruction: performs integer arithmetic operations (+, -, *, /)
class MathIRLine : public IRLine {
public:
    MathIRLine(const std::string& operation, const Register& dest, const Register& op1, const Register& op2);
    void print(int indent = 0) const override;
private:
    std::string operation; // "+", "-", "*", "/"
};

// Convert instruction: converts int to float
class CvtIntToFloatIRLine : public IRLine {
public:
    CvtIntToFloatIRLine(const Register& dest, const Register& source);
    void print(int indent = 0) const override;
};

// Label instruction: for function labels and branch target labels
class LabelIRLine : public IRLine {
public:
    LabelIRLine(const std::string& labelName, bool isFunction = false);
    void print(int indent = 0) const override;
    std::string getLabelName() const { return labelName; }
    bool getIsFunction() const { return isFunction; }
private:
    std::string labelName;
    bool isFunction;
};

class IRVisitor : public Visitor {
public:
    IRVisitor(ScopeManager* scopeManager);
    ~IRVisitor();
    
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
    
    // Get the generated IR
    std::string getIR() const;
    
    // Get lists of functions and global variables
    const std::vector<std::pair<FunDecNode*, std::vector<IRLine*>>>& getFunctions() const;
    std::vector<std::pair<FunDecNode*, std::vector<IRLine*>>>& getFunctions();
    const std::vector<std::pair<VarDecNode*, std::vector<IRLine*>>>& getGlobalVariables() const;
    
    // Update the scopeManager pointer (needed when ScopeManager is moved)
    void setScopeManager(ScopeManager* sm) { scopeManager = sm; }
    
private:
    ScopeManager* scopeManager;
    std::string ir;
    int tempCounter;
    int labelCounter;
    // Lists of functions and global variables
    std::vector<std::pair<FunDecNode*, std::vector<IRLine*>>> functions;
    std::vector<std::pair<VarDecNode*, std::vector<IRLine*>>> globalVariables;
    
    // Store temporary Var objects (e.g., for function call arguments) to prevent them from being freed
    std::vector<Var*> temporaryVars;
    
    int currentFunctionIndex;
    // Track if we're at the program level (for identifying global variables)
    bool isProgramLevel;
    
    // Helper methods
    std::string newTemp();
    std::string newLabel();
    void emit(const std::string& instruction);
    
    // Expression evaluation - generates IR and returns Register containing result
    Register evaluateExpr(ExprNode* node);  // Main dispatcher
    Register evaluateLiteral(LiteralExprNode* node);
    Register evaluateBinary(BinaryExprNode* node);
    Register evaluateUnary(UnaryExprNode* node);
    Register evaluateIdentifier(IdentifierExprNode* node);
    Register evaluateFunctionCall(FunctionCallExprNode* node);
    
    // Helper to create a Register for a temp variable
    Register newRegister(DataType type);
    
    // Helper to create a Register for an immediate value
    Register newImmediateRegister(int value, DataType type);
    Register newImmediateRegister(float value, DataType type);
    
    // Helper to get Register for a variable (loads from memory if needed)
    Register getVarRegister(const Var* var, int levels_down);
    
    // Helper to add IRLine to current function/global scope
    void addIRLine(IRLine* line);
};

#endif /* IR_VISITOR_HPP */


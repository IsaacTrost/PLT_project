#include "ir_visitor.hpp"
#include "astnode.hpp"
#include "scope_manager.hpp"
#include <iostream>
#include <sstream>

IRVisitor::IRVisitor(ScopeManager* scopeManager) 
    : scopeManager(scopeManager), tempCounter(0), labelCounter(0), currentFunctionIndex(-1), isProgramLevel(false) {
}

std::string IRVisitor::getIR() const {
    std::string result = ir;  // Start with function labels from emit()
    
    // Serialize global variables' IR lines
    for (const auto& globalVar : globalVariables) {
        for (IRLine* line : globalVar.second) {
            // Create a stringstream to capture print output
            std::ostringstream oss;
            std::streambuf* oldCout = std::cout.rdbuf();
            std::cout.rdbuf(oss.rdbuf());
            line->print(0);
            std::cout.rdbuf(oldCout);
            result += oss.str();
        }
    }
    
    // Serialize functions' IR lines
    for (const auto& func : functions) {
        for (IRLine* line : func.second) {
            // Create a stringstream to capture print output
            std::ostringstream oss;
            std::streambuf* oldCout = std::cout.rdbuf();
            std::cout.rdbuf(oss.rdbuf());
            line->print(0);
            std::cout.rdbuf(oldCout);
            result += oss.str();
        }
    }
    
    return result;
}

const std::vector<std::pair<FunDecNode*, std::vector<IRLine*>>>& IRVisitor::getFunctions() const {
    return functions;
}

const std::vector<std::pair<VarDecNode*, std::vector<IRLine*>>>& IRVisitor::getGlobalVariables() const {
    return globalVariables;
}

std::string IRVisitor::newTemp() {
    return "t" + std::to_string(tempCounter++);
}

std::string IRVisitor::newLabel() {
    return "L" + std::to_string(labelCounter++);
}

void IRVisitor::emit(const std::string& instruction) {
    ir += instruction + "\n";
}

// Helper to create a Register for a temp variable
Register IRVisitor::newRegister(DataType type) {
    Register reg;
    reg.name = newTemp();
    reg.type = type;
    reg.is_immediate = false;
    return reg;
}

// Helper to create a Register for an immediate integer value
Register IRVisitor::newImmediateRegister(int value, DataType type) {
    Register reg;
    reg.name = std::to_string(value);
    reg.type = type;
    reg.is_immediate = true;
    reg.immediate.int_value = value;
    return reg;
}

// Helper to create a Register for an immediate float value
Register IRVisitor::newImmediateRegister(float value, DataType type) {
    Register reg;
    reg.name = std::to_string(value);
    reg.type = type;
    reg.is_immediate = true;
    reg.immediate.float_value = value;
    return reg;
}

// Helper to get Register for a variable (loads from memory if needed)
Register IRVisitor::getVarRegister(const Var* var) {
    Register result = newRegister(var->typey);
    // Create a load instruction to get the variable value
    LoadIrLineMem* loadLine = new LoadIrLineMem(result, var);
    addIRLine(loadLine);
    return result;
}

// Helper to add IRLine to current function/global scope
void IRVisitor::addIRLine(IRLine* line) {
    // Check global scope first (when at program level)
    if (isProgramLevel && !globalVariables.empty()) {
        // Add to the last global variable's IR list
        globalVariables.back().second.push_back(line);
        return;
    }
    // Then check function scope
    if (currentFunctionIndex >= 0 && currentFunctionIndex < static_cast<int>(functions.size())) {
        functions[currentFunctionIndex].second.push_back(line);
        return;
    }
    // INSERT_YOUR_CODE
    throw std::runtime_error("IRVisitor::addIRLine called with no valid current function or global variable scope");
    // If neither, we might want to store it somewhere else or handle error
}

// Base visitor methods
void IRVisitor::visit(ASTNode* node) {
    // Default implementation for base ASTNode
    (void)node;
}

void IRVisitor::visit(DeclNode* node) {
    // Default implementation - this should not normally be called directly
    // DeclNode is abstract, specific types (FunDecNode, VarDecNode, etc.) are visited instead
    (void)node;
}

void IRVisitor::visit(CodeItemNode* node) {
    // Default implementation - this should not normally be called directly
    // CodeItemNode is abstract, specific types (statements, declarations) are visited instead
    (void)node;
}

void IRVisitor::visit(ProgramNode* node) {
    isProgramLevel = true;
    for(auto& decl : node->declarations) {
        decl->accept(this);
    }
    isProgramLevel = false;
}

void IRVisitor::visit(ParamNode* node) {
    // TODO: Generate IR for parameter
    (void)node;
}

void IRVisitor::visit(FunDecNode* node) {
    // TODO: Generate IR for function declaration
    // Emit function label
    emit("function " + *node->name + ":");

    functions.push_back(std::make_pair(node, std::vector<IRLine*>()));
    int last_function_index = currentFunctionIndex;
    currentFunctionIndex = functions.size() - 1;
    // Visit parameters
    for(auto& param : *node->param_list) {
        param->accept(this);
    }
    
    // Visit function body
    bool wasProgramLevel = isProgramLevel;
    isProgramLevel = false;  // Inside function, not at program level
    for(auto& code : *node->code) {
        code->accept(this);
    }
    isProgramLevel = wasProgramLevel;
    currentFunctionIndex = last_function_index;
    // TODO: Emit function end
}

void IRVisitor::visit(VarDecNode* node) {
    // Evaluate the expression
    Register exprResult = evaluateExpr(node->expr);
    
    // If at program level, add to global variables list
    if (isProgramLevel) {
        int last_function_index = currentFunctionIndex;
        currentFunctionIndex = -1;  // Use -1 to indicate global scope
        globalVariables.push_back(std::make_pair(node, std::vector<IRLine*>()));
        // Store result in global variable
        std::pair<Var*, int> varInfo = scopeManager->getVar(node);
        Var* var = varInfo.first;
        if (var) {
            StoreIrLineMem* storeLine = new StoreIrLineMem(var, exprResult);
            addIRLine(storeLine);
        }
        currentFunctionIndex = last_function_index;
    } else {
        // Store result in local variable
        std::pair<Var*, int> varInfo = scopeManager->getVar(node);
        Var* var = varInfo.first;
        if (var) {
            StoreIrLineMem* storeLine = new StoreIrLineMem(var, exprResult);
            addIRLine(storeLine);
        }
    }
}

void IRVisitor::visit(LetDecNode* node) {
    // LetDecNode inherits from VarDecNode, so treat it as a global variable if at program level
    if (isProgramLevel) {
        int last_function_index = currentFunctionIndex;
        currentFunctionIndex = -1;  // Use -1 to indicate global scope
        globalVariables.push_back(std::make_pair(node, std::vector<IRLine*>()));
        Register exprResult = evaluateExpr(node->expr);
        // Get the variable
        std::pair<Var*, int> varInfo = scopeManager->getVar(node);
        Var* var = varInfo.first;
        if (var) {
            StoreIrLineMem* storeLine = new StoreIrLineMem(var, exprResult);
            addIRLine(storeLine);
        }
        currentFunctionIndex = last_function_index;
    } else {
        Register exprResult = evaluateExpr(node->expr);
        std::pair<Var*, int> varInfo = scopeManager->getVar(node);
        Var* var = varInfo.first;
        if (var) {
            StoreIrLineMem* storeLine = new StoreIrLineMem(var, exprResult);
            addIRLine(storeLine);
        }
    }
}

void IRVisitor::visit(LiteralExprNode* node) {
    // Literal expressions are handled by evaluateExpr
    // This visit method is called for statements that contain literals
    evaluateLiteral(node);
}

// Main dispatcher for expression evaluation
Register IRVisitor::evaluateExpr(ExprNode* node) {
    if (auto* lit = dynamic_cast<LiteralExprNode*>(node)) {
        return evaluateLiteral(lit);
    } else if (auto* bin = dynamic_cast<BinaryExprNode*>(node)) {
        return evaluateBinary(bin);
    } else if (auto* un = dynamic_cast<UnaryExprNode*>(node)) {
        return evaluateUnary(un);
    } else if (auto* id = dynamic_cast<IdentifierExprNode*>(node)) {
        return evaluateIdentifier(id);
    } else if (auto* call = dynamic_cast<FunctionCallExprNode*>(node)) {
        return evaluateFunctionCall(call);
    }
    // Fallback - should not happen if AST is well-formed
    throw std::runtime_error("IRVisitor::evaluateExpr called with unknown expression type");
}

Register IRVisitor::evaluateLiteral(LiteralExprNode* node) {
    Register result;
    if (node->type == DataType::INT) {
        result = newImmediateRegister(node->value.i, DataType::INT);
    } else if (node->type == DataType::FLOAT) {
        result = newImmediateRegister(node->value.f, DataType::FLOAT);
    } else if (node->type == DataType::BOOL) {
        result = newImmediateRegister(node->value.b ? 1 : 0, DataType::BOOL);
    } else {
        result = newRegister(node->type);
    }
    return result;
}

void IRVisitor::visit(BinaryExprNode* node) {
    // Binary expressions are handled by evaluateBinary
    evaluateBinary(node);
}

Register IRVisitor::evaluateBinary(BinaryExprNode* node) {
    // Recursively evaluate left and right operands
    Register leftResult = evaluateExpr(node->left);
    Register rightResult = evaluateExpr(node->right);
    
    // Determine result type (float if either operand is float, else int)
    // For comparison operators (==, !=, <, >, <=, >=), result is always bool
    std::string op = *node->op;
    DataType resultType;
    if (op == "==" || op == "!=" || op == "<" || op == ">" || op == "<=" || op == ">=") {
        resultType = DataType::BOOL;
    } else {
        resultType = (leftResult.type == DataType::FLOAT || rightResult.type == DataType::FLOAT) 
                     ? DataType::FLOAT : DataType::INT;
    }
    
    // Create result register
    Register result = newRegister(resultType);
    
    // Create math instruction (or comparison instruction)
    MathIRLine* mathLine = new MathIRLine(op, result, leftResult, rightResult);
    addIRLine(mathLine);
    
    return result;
}

void IRVisitor::visit(UnaryExprNode* node) {
    // Unary expressions are handled by evaluateUnary
    evaluateUnary(node);
}

Register IRVisitor::evaluateUnary(UnaryExprNode* node) {
    // Evaluate the operand
    Register operandResult = evaluateExpr(node->expr);
    
    // For unary minus, create a math instruction with 0 - operand
    if (*node->op == "-") {
        Register zeroReg = newImmediateRegister(0, operandResult.type);
        Register result = newRegister(operandResult.type);
        MathIRLine* mathLine = new MathIRLine("-", result, zeroReg, operandResult);
        addIRLine(mathLine);
        return result;
    }
    // For other unary operators, handle as needed
    return operandResult;
}

void IRVisitor::visit(IdentifierExprNode* node) {
    // Identifier expressions are handled by evaluateIdentifier
    evaluateIdentifier(node);
}

Register IRVisitor::evaluateIdentifier(IdentifierExprNode* node) {
    // Get the variable from scope manager
    std::pair<Var*, int> varInfo = scopeManager->getVar(node);
    Var* var = varInfo.first;
    
    if (!var) {
        throw std::runtime_error("IRVisitor::evaluateIdentifier called with no variable found");
    }
    
    // Load the variable value into a register
    return getVarRegister(var);
}

void IRVisitor::visit(FunctionCallExprNode* node) {
    // Function calls are handled by evaluateFunctionCall
    evaluateFunctionCall(node);
}

Register IRVisitor::evaluateFunctionCall(FunctionCallExprNode* node) {
    // Evaluate all arguments first
    std::vector<Register> argRegs;
    for (auto& arg : *node->args) {
        Register argReg = evaluateExpr(arg);
        argRegs.push_back(argReg);
        // TODO: Move arguments to appropriate registers/stack positions before call
    }
    
    // Get function info
    std::pair<Var*, int> varInfo = scopeManager->getVar(node);
    Function* func = dynamic_cast<Function*>(varInfo.first);
    
    if (!func) {
        throw std::runtime_error("IRVisitor::evaluateFunctionCall called with no function found");
    }
    
    // Create result register
    Register result = newRegister(func->typey);
    
    // Create call instruction
    CallIRLine* callLine = new CallIRLine(*node->name);
    addIRLine(callLine);
    
    // TODO: Result is in first register (as per comment in CallIRLine)
    // You may need to handle this differently based on your calling convention
    
    return result;
}

void IRVisitor::visit(PrintStmtNode* node) {
    // Evaluate expression and print result
    Register exprResult = evaluateExpr(node->expr);
    PrintIRLine* printLine = new PrintIRLine(exprResult);
    addIRLine(printLine);
}

void IRVisitor::visit(AssignmentStmtNode* node) {
    // Evaluate expression
    Register exprResult = evaluateExpr(node->expr);
    
    // Get the variable being assigned to
    std::pair<Var*, int> varInfo = scopeManager->getVar(node);
    Var* var = varInfo.first;
    if (var) {
        StoreIrLineMem* storeLine = new StoreIrLineMem(var, exprResult);
        addIRLine(storeLine);
    }
}

void IRVisitor::visit(IfStmtNode* node) {
    // Evaluate condition
    Register conditionResult = evaluateExpr(node->condition);
    
    std::string elseLabel = newLabel();
    std::string endLabel = newLabel();
    
    // Create a zero register for comparison
    Register zeroReg = newImmediateRegister(0, conditionResult.type);
    
    // Generate conditional jump: if condition == 0, jump to else or end
    BIRLine* branchLine = new BIRLine(conditionResult, zeroReg, elseLabel.empty() ? endLabel : elseLabel, true);
    addIRLine(branchLine);
    
    // Generate then block
    for(auto& code : *node->then_block) {
        code->accept(this);
    }
    
    // Jump to end if there's an else block
    if(node->else_block) {
        JIRLine* jumpLine = new JIRLine(endLabel);
        addIRLine(jumpLine);
        // Emit else label
        // TODO: Add label IR line if you have one
        for(auto& code : *node->else_block) {
            code->accept(this);
        }
    }
    
    // Emit end label
    // TODO: Add label IR line if you have one
}

void IRVisitor::visit(WhileStmtNode* node) {
    std::string loopLabel = newLabel();
    std::string endLabel = newLabel();
    
    // Emit loop label
    // TODO: Add label IR line if you have one
    
    // Evaluate condition
    Register conditionResult = evaluateExpr(node->condition);
    
    // Create a zero register for comparison
    Register zeroReg = newImmediateRegister(0, conditionResult.type);
    
    // Generate conditional jump: if condition == 0, jump to end
    BIRLine* branchLine = new BIRLine(conditionResult, zeroReg, endLabel, true);
    addIRLine(branchLine);
    
    // Generate loop body
    for(auto& code : *node->block) {
        code->accept(this);
    }
    
    // Jump back to loop label
    JIRLine* jumpLine = new JIRLine(loopLabel);
    addIRLine(jumpLine);
    
    // Emit end label
    // TODO: Add label IR line if you have one
}

void IRVisitor::visit(ReturnStmtNode* node) {
    // Evaluate expression
    Register exprResult = evaluateExpr(node->expr);
    // TODO: Generate return instruction (may need to move result to return register)
    // For now, the result is in exprResult register
}

void IRVisitor::visit(StatementNode* node) {
    node->accept(this);
}

// IRLine base class implementations
IRLine::~IRLine() = default;

void IRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << instruction;
    for (const auto& op : operands) {
        std::cout << " " << op.name;
    }
    std::cout << std::endl;
}

// LoadIRLine implementations
LoadIRLine::LoadIRLine(const Register& dest, const Register& source) {
    instruction = "load";
    operands.push_back(dest);
    operands.push_back(source);
}

void LoadIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << "load " << operands[0].name << " " << operands[1].name << std::endl;
}

// StoreIRLine implementations
StoreIRLine::StoreIRLine(const Register& dest, const Register& source) {
    instruction = "store";
    operands.push_back(dest);
    operands.push_back(source);
}

void StoreIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << "store " << operands[0].name << " " << operands[1].name << std::endl;
}

// PrintIRLine implementations
PrintIRLine::PrintIRLine(const Register& source) {
    instruction = "print";
    operands.push_back(source);
}

void PrintIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << "print " << operands[0].name << std::endl;
}

// LoadIrLineMem implementations
LoadIrLineMem::LoadIrLineMem(const Register& dest, const Var* variable) 
    : variable(const_cast<Var*>(variable)) {
    instruction = "load_mem";
    operands.push_back(dest);
}

void LoadIrLineMem::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << "load_mem " << operands[0].name << " " << variable->name << std::endl;
}

// StoreIrLineMem implementations
StoreIrLineMem::StoreIrLineMem(const Var* variable, const Register& source) 
    : variable(const_cast<Var*>(variable)) {
    instruction = "store_mem";
    operands.push_back(source);
}

void StoreIrLineMem::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << "store_mem " << variable->name << " " << operands[0].name << std::endl;
}

// BIRLine implementations
BIRLine::BIRLine(const Register& op1, const Register& op2, const std::string& label, bool is_equal) 
    : targetLabel(label), is_equal(is_equal) {
    instruction = is_equal ? "beq" : "bne";
    operands.push_back(op1);
    operands.push_back(op2);
}

void BIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::string op = is_equal ? "beq" : "bne";
    std::cout << indentStr << op << " " << operands[0].name << " " << operands[1].name << " " << targetLabel << std::endl;
}

// JIRLine implementations
JIRLine::JIRLine(const std::string& label) : targetLabel(label) {
    instruction = "j";
}

void JIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << "j " << targetLabel << std::endl;
}

// CallIRLine implementations
CallIRLine::CallIRLine(const std::string& functionName) 
    : functionName(functionName) {
    instruction = "call";
}

void CallIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << "call " << functionName << std::endl;
}

// MathIRLine implementations
MathIRLine::MathIRLine(const std::string& operation, const Register& dest, const Register& op1, const Register& op2) 
    : operation(operation) {
    instruction = operation;
    operands.push_back(dest);
    operands.push_back(op1);
    operands.push_back(op2);
}

void MathIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << operation << " " << operands[0].name << " " << operands[1].name << " " << operands[2].name << std::endl;
}


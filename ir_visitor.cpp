#include "ir_visitor.hpp"
#include "astnode.hpp"
#include "scope_manager.hpp"
#include <iostream>
#include <sstream>

IRVisitor::IRVisitor(ScopeManager* scopeManager) 
    : scopeManager(scopeManager), tempCounter(0), labelCounter(0), currentFunctionIndex(-1), isProgramLevel(false) {
}

IRVisitor::~IRVisitor() {
    // Clean up temporary Var objects created for function call arguments
    for(Var* var : temporaryVars) {
        delete var;
    }
    temporaryVars.clear();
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

std::vector<std::pair<FunDecNode*, std::vector<IRLine*>>>& IRVisitor::getFunctions() {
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
Register IRVisitor::getVarRegister(const Var* var, int levels_down) {
    Register result = newRegister(var->typey);
    // Create a load instruction to get the variable value
    LoadIrLineMem* loadLine = new LoadIrLineMem(result, var, levels_down);
    addIRLine(loadLine);
    return result;
}

// Helper to add IRLine to current function/global scope
void IRVisitor::addIRLine(IRLine* line) {
    // Check function scope first (when inside a function)
    if (currentFunctionIndex >= 0 && currentFunctionIndex < static_cast<int>(functions.size())) {
        functions[currentFunctionIndex].second.push_back(line);
        return;
    }
    // Then check global scope (when at program level and not in a function)
    if (isProgramLevel && !globalVariables.empty()) {
        // Add to the last global variable's IR list
        globalVariables.back().second.push_back(line);
        return;
    }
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
    (void)node;
}

void IRVisitor::visit(FunDecNode* node) {
    // function is already assured to be unique by scope manager, so we can just get the name.
    std::string functionLabel = (dynamic_cast<Function*>(scopeManager->getVar(node).first))->function_real_name;
    
    functions.push_back(std::make_pair(node, std::vector<IRLine*>()));
    int last_function_index = currentFunctionIndex;
    currentFunctionIndex = functions.size() - 1;
    
    bool wasProgramLevel = isProgramLevel;
    isProgramLevel = false;  
    
    // Create and add function label IR line (marked as function)
    // The label field will store the unique identifier if needed
    LabelIRLine* labelLine = new LabelIRLine(functionLabel, true);
    labelLine->label = functionLabel;  // Store unique label
    addIRLine(labelLine);
    
    // Visit parameters
    for(auto& param : *node->param_list) {
        param->accept(this);
    }
    
    // Visit function body
    for(auto& code : *node->code) {
        code->accept(this);
    }
    // Emit function end
    LabelIRLine* endLabelLine = new LabelIRLine(functionLabel + "_end", true);
    addIRLine(endLabelLine);
    
    isProgramLevel = wasProgramLevel;
    currentFunctionIndex = last_function_index;

    
}

void IRVisitor::visit(VarDecNode* node) {
    // Get the variable first to ensure it exists
    std::pair<Var*, int> varInfo = scopeManager->getVar(node);
    Var* var = varInfo.first;
    // node->print(0);
    if (!var) {
        throw std::runtime_error("IRVisitor::visit(VarDecNode*) called with variable not found in scope");
    }
    
    if (isProgramLevel) {
        int last_function_index = currentFunctionIndex;
        currentFunctionIndex = -1;  
        globalVariables.push_back(std::make_pair(node, std::vector<IRLine*>()));
        
        // Now evaluate the expression (this may create IR lines that go to globals)
        Register exprResult = evaluateExpr(node->expr);
        
        // If the result is an immediate, we need to load it into a register first
        // because store operations typically need a register, not a raw immediate
        Register storeReg = exprResult;
        if (exprResult.is_immediate) {
            // Create a temp register and load the immediate into it
            storeReg = newRegister(exprResult.type);
            // For immediates, we create a load instruction from immediate to register
            // The immediate register name is the value itself (e.g., "10")
            LoadIRLine* loadLine = new LoadIRLine(storeReg, exprResult);
            addIRLine(loadLine);
        }
        
        // Store result in global variable
        StoreIrLineMem* storeLine = new StoreIrLineMem(var, storeReg, varInfo.second);
        addIRLine(storeLine);
        
        currentFunctionIndex = last_function_index;
    } else {
        // We're inside a function - make sure currentFunctionIndex is valid
        if (currentFunctionIndex < 0 || currentFunctionIndex >= static_cast<int>(functions.size())) {
            throw std::runtime_error("IRVisitor::visit(VarDecNode*) called inside function but currentFunctionIndex is invalid");
        }
        
        // Evaluate the expression for local variable
        Register exprResult = evaluateExpr(node->expr);
        
        // If the result is an immediate, load it into a register first
        Register storeReg = exprResult;
        if (exprResult.is_immediate) {
            // Create a temp register and load the immediate into it
            storeReg = newRegister(exprResult.type);
            LoadIRLine* loadLine = new LoadIRLine(storeReg, exprResult);
            addIRLine(loadLine);
        }
        
        // Store result in local variable
        StoreIrLineMem* storeLine = new StoreIrLineMem(var, storeReg, varInfo.second);
        addIRLine(storeLine);
    }
}

void IRVisitor::visit(LetDecNode* node) {
    // Get the variable first
    std::pair<Var*, int> varInfo = scopeManager->getVar(node);
    Var* var = varInfo.first;
    
    if (!var) {
        throw std::runtime_error("IRVisitor::visit(LetDecNode*) called with variable not found in scope");
    }
    
    // LetDecNode inherits from VarDecNode, so treat it as a global variable if at program level
    if (isProgramLevel) {
        int last_function_index = currentFunctionIndex;
        currentFunctionIndex = -1;  // Use -1 to indicate global scope
        
        // Push to globalVariables BEFORE evaluating expression
        globalVariables.push_back(std::make_pair(node, std::vector<IRLine*>()));
        
        // Evaluate the expression
        Register exprResult = evaluateExpr(node->expr);
        
        // If the result is an immediate, load it into a register first
        Register storeReg = exprResult;
        if (exprResult.is_immediate) {
            storeReg = newRegister(exprResult.type);
            LoadIRLine* loadLine = new LoadIRLine(storeReg, exprResult);
            addIRLine(loadLine);
        }
        
        // Store result in global variable
        StoreIrLineMem* storeLine = new StoreIrLineMem(var, storeReg, varInfo.second);
        addIRLine(storeLine);
        
        currentFunctionIndex = last_function_index;
    } else {
        // We're inside a function
        if (currentFunctionIndex < 0 || currentFunctionIndex >= static_cast<int>(functions.size())) {
            throw std::runtime_error("IRVisitor::visit(LetDecNode*) called inside function but currentFunctionIndex is invalid");
        }
        
        Register exprResult = evaluateExpr(node->expr);
        
        // If the result is an immediate, load it into a register first
        Register storeReg = exprResult;
        if (exprResult.is_immediate) {
            storeReg = newRegister(exprResult.type);
            LoadIRLine* loadLine = new LoadIRLine(storeReg, exprResult);
            addIRLine(loadLine);
        }
        
        StoreIrLineMem* storeLine = new StoreIrLineMem(var, storeReg, varInfo.second);
        addIRLine(storeLine);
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
    bool isFloatOperation = false;
    if (op == "==" || op == "!=" || op == "<" || op == ">" || op == "<=" || op == ">=") {
        resultType = DataType::BOOL;
        // For comparisons, check if either operand is float (makes it a float comparison)
        isFloatOperation = (leftResult.type == DataType::FLOAT || rightResult.type == DataType::FLOAT);
    } else {
        resultType = (leftResult.type == DataType::FLOAT || rightResult.type == DataType::FLOAT) 
                     ? DataType::FLOAT : DataType::INT;
        isFloatOperation = (resultType == DataType::FLOAT);
    }
    
    // For float operations (arithmetic or comparison), ensure operands are float type
    if (isFloatOperation) {
        // Convert left operand to float if it's int
        if (leftResult.type == DataType::INT) {
            Register floatLeft = newRegister(DataType::FLOAT);
            CvtIntToFloatIRLine* cvtLeft = new CvtIntToFloatIRLine(floatLeft, leftResult);
            addIRLine(cvtLeft);
            leftResult = floatLeft;
        }
        // Convert right operand to float if it's int
        if (rightResult.type == DataType::INT) {
            Register floatRight = newRegister(DataType::FLOAT);
            CvtIntToFloatIRLine* cvtRight = new CvtIntToFloatIRLine(floatRight, rightResult);
            addIRLine(cvtRight);
            rightResult = floatRight;
        }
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
    return getVarRegister(var, varInfo.second);
}

void IRVisitor::visit(FunctionCallExprNode* node) {
    // Function calls are handled by evaluateFunctionCall
    evaluateFunctionCall(node);
}

Register IRVisitor::evaluateFunctionCall(FunctionCallExprNode* node) {
    // Evaluate all arguments first
    // std::cout << "Evaluating function call: " << *node->name << std::endl;
    // node->print(0);
    
    // Get function info first to know expected argument types
    std::pair<Var*, int> varInfo = scopeManager->getVar(node);
    Function* func = dynamic_cast<Function*>(varInfo.first);
    
    if (!func) {
        throw std::runtime_error("IRVisitor::evaluateFunctionCall called with no function found");
    }
    
    std::vector<Register> argRegs;
    for (size_t i = 0; i < node->args->size(); ++i) {
        Register argReg = evaluateExpr((*node->args)[i]);
        // std::cout << "Argument " << i << " type: " << argReg.type << std::endl;
        // std::cout << "Function argument type: " << func->args_types[i] << std::endl;
        // Check if conversion is needed: function expects float but argument is int
        if (i < func->args_types.size() && 
            func->args_types[i] == DataType::FLOAT && 
            argReg.type == DataType::INT) {
            // std::cout << "Converting int to float for argument " << i << std::endl;
            // Convert int to float
            Register floatReg = newRegister(DataType::FLOAT);
            CvtIntToFloatIRLine* cvtLine = new CvtIntToFloatIRLine(floatReg, argReg);
            addIRLine(cvtLine);
            argReg = floatReg;
        }
        
        argRegs.push_back(argReg);
        // Create name string explicitly to ensure it's stable (not a temporary)
        std::string argName = "arg" + std::to_string(node->args->size() - i - 1);
        Var* argVar = new Var(argName, func->args_types[i], Var_type::VAR, 0, -1);
        temporaryVars.push_back(argVar);  // Store to prevent it from being freed
        StoreIrLineMem* storeArgLine = new StoreIrLineMem(argVar, argReg, -1);
        addIRLine(storeArgLine);
    }

    
    // Create result register
    Register result = newRegister(func->typey);
    
    // Create call instruction
    CallIRLine* callLine = new CallIRLine(dynamic_cast<Function*>(scopeManager->getVar(node).first)->function_real_name, argRegs.size(), scopeManager->getVar(node).second);
    addIRLine(callLine);
    
    // According to calling convention, result is in first register (v0)
    // Move the return value from v0 to our result register
    Register returnReg;
    if(func->typey == DataType::FLOAT) {
        returnReg.name = "f0";
    }
    else {
        returnReg.name = "v0";
    }
    returnReg.type = func->typey;
    returnReg.is_immediate = false;
    LoadIRLine* loadReturnLine = new LoadIRLine(result, returnReg);
    addIRLine(loadReturnLine);
    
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
        // If the result is an immediate, load it into a register first
        // because store operations need a register, not a raw immediate
        Register storeReg = exprResult;
        if (exprResult.is_immediate) {
            storeReg = newRegister(exprResult.type);
            LoadIRLine* loadLine = new LoadIRLine(storeReg, exprResult);
            addIRLine(loadLine);
        }
        
        StoreIrLineMem* storeLine = new StoreIrLineMem(var, storeReg, varInfo.second);
        addIRLine(storeLine);
    }
}

void IRVisitor::visit(IfStmtNode* node) {
    // Evaluate condition
    Register conditionResult = evaluateExpr(node->condition);
    
    std::string endLabel = newLabel();
    std::string elseLabel = node->else_block ? newLabel() : "";  // Only create else label if there's an else block
    
    // Create a zero register for comparison
    Register zeroReg = newImmediateRegister(0, conditionResult.type);
    
    // Generate conditional jump: if condition == 0, jump to else (if exists) or end
    std::string targetLabel = node->else_block ? elseLabel : endLabel;
    BIRLine* branchLine = new BIRLine(conditionResult, zeroReg, targetLabel, true);
    addIRLine(branchLine);
    
    // Generate then block
    for(auto& code : *node->then_block) {
        code->accept(this);
    }
    
    // Jump to end if there's an else block (to skip the else block)
    if(node->else_block) {
        JIRLine* jumpLine = new JIRLine(endLabel);
        addIRLine(jumpLine);
        // Emit else label
        // std::cout << "Else label: " << elseLabel << std::endl;
        LabelIRLine* elseLabelLine = new LabelIRLine(elseLabel);
        addIRLine(elseLabelLine);
        for(auto& code : *node->else_block) {
            code->accept(this);
        }
    }
    
    // std::cout << "End label: " << endLabel << std::endl;
    // Emit end label
    LabelIRLine* endLabelLine = new LabelIRLine(endLabel);
    addIRLine(endLabelLine);
}

void IRVisitor::visit(WhileStmtNode* node) {
    std::string loopLabel = newLabel();
    std::string endLabel = newLabel();
    
    // Emit loop label
    LabelIRLine* loopLabelLine = new LabelIRLine(loopLabel);
    addIRLine(loopLabelLine);
    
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
    LabelIRLine* endLabelLine = new LabelIRLine(endLabel);
    addIRLine(endLabelLine);
}

void IRVisitor::visit(ReturnStmtNode* node) {
    // Evaluate expression
    Register exprResult = evaluateExpr(node->expr);
    
    // Get the function's return type
    DataType functionReturnType = DataType::INT; // Default
    if (currentFunctionIndex >= 0 && currentFunctionIndex < static_cast<int>(functions.size())) {
        FunDecNode* currentFunc = functions[currentFunctionIndex].first;
        functionReturnType = currentFunc->type;
    }
    
    // Check if conversion is needed: function returns float but expression is int
    Register finalResult = exprResult;
    if (functionReturnType == DataType::FLOAT && exprResult.type == DataType::INT) {
        // Convert int to float
        Register floatReg = newRegister(DataType::FLOAT);
        CvtIntToFloatIRLine* cvtLine = new CvtIntToFloatIRLine(floatReg, exprResult);
        addIRLine(cvtLine);
        finalResult = floatReg;
    }
    
    // If the result is an immediate, load it into a register first
    Register storeReg = finalResult;
    if (finalResult.is_immediate) {
        storeReg = newRegister(finalResult.type);
        LoadIRLine* loadLine = new LoadIRLine(storeReg, finalResult);
        addIRLine(loadLine);
    }
    
    // Move the result to the return register (v0 for int/bool, f0 for float)
    Register returnReg;
    if(functionReturnType == DataType::FLOAT) {
        returnReg.name = "f0";
    }
    else {
        returnReg.name = "v0";
    }
    returnReg.type = functionReturnType;
    returnReg.is_immediate = false;
    LoadIRLine* loadReturnLine = new LoadIRLine(returnReg, storeReg);
    addIRLine(loadReturnLine);
    // After moving return value, jump to function end label
    // Find current function label (use functionRealName + "_end")
    if (currentFunctionIndex >= 0 && currentFunctionIndex < static_cast<int>(functions.size())) {
        FunDecNode* currentFunc = functions[currentFunctionIndex].first;
        std::string functionLabel = (dynamic_cast<Function*>(scopeManager->getVar(currentFunc).first))->function_real_name;
        JIRLine* jumpEnd = new JIRLine(functionLabel + "_end");
        addIRLine(jumpEnd);
    }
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
LoadIrLineMem::LoadIrLineMem(const Register& dest, const Var* variable, int levels_down) 
    : variable(const_cast<Var*>(variable)), levels_down(levels_down) {
    instruction = "load_mem";
    operands.push_back(dest);
}

void LoadIrLineMem::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << "load_mem " << operands[0].name << " " << variable->name << std::endl;
}

// StoreIrLineMem implementations
StoreIrLineMem::StoreIrLineMem(const Var* variable, const Register& source, int levels_down) 
    : variable(const_cast<Var*>(variable)), levels_down(levels_down) {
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
    this->label = label;  // Store label in IRLine base class
}

void BIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::string op = is_equal ? "beq" : "bne";
    std::cout << indentStr << op << " " << operands[0].name << " " << operands[1].name << " " << targetLabel << std::endl;
}

// JIRLine implementations
JIRLine::JIRLine(const std::string& label) : targetLabel(label) {
    instruction = "j";
    this->label = label;  // Store label in IRLine base class
}

void JIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << "j " << targetLabel << std::endl;
}

// CallIRLine implementations
CallIRLine::CallIRLine(const std::string& functionName, int args_count, int levels_down) 
    : functionName(functionName), args_count(args_count), levels_down(levels_down) {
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

// CvtIntToFloatIRLine implementations
CvtIntToFloatIRLine::CvtIntToFloatIRLine(const Register& dest, const Register& source) {
    instruction = "cvt_int_to_float";
    operands.push_back(dest);
    operands.push_back(source);
}

void CvtIntToFloatIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    std::cout << indentStr << "cvt_int_to_float " << operands[0].name << " " << operands[1].name << std::endl;
}

// LabelIRLine implementations
LabelIRLine::LabelIRLine(const std::string& labelName, bool isFunction) 
    : labelName(labelName), isFunction(isFunction) {
    instruction = "label";
    label = labelName;  // Store label in IRLine base class
}

void LabelIRLine::print(int indent) const {
    std::string indentStr(indent, ' ');
    if (isFunction) {
        std::cout << indentStr << "function " << labelName << ":" << std::endl;
    } else {
        std::cout << indentStr << labelName << ":" << std::endl;
    }
}


# AST Testing Guide

I've created focused test files to verify the AST structure. Run each one and examine the output to confirm the parser is working correctly.

## Test Files and What to Verify

### 1. ast_test_simple_expr.minilang
Tests basic expressions with operator precedence.
```bash
./parser test/input/ast_test_simple_expr.minilang
```
**What to check:**
- The expression `2 + 3 * 4` should show multiplication happening before addition (right child should be BinaryExpr with *, then that result is added to 2)
- Unary minus on `-10` should show UnaryExpr with "-" operator
- Comparison `x > y` should show BinaryExpr with ">" and identifier operands

### 2. ast_test_literals.minilang
Tests all literal types (int, float, bool) including negative numbers.
```bash
./parser test/input/ast_test_literals.minilang
```
**What to check:**
- LiteralExpr nodes with correct types (INT, FLOAT, BOOL)
- Negative number should show UnaryExpr wrapping a LiteralExpr

### 3. ast_test_operators.minilang
Tests all operators and their precedence.
```bash
./parser test/input/ast_test_operators.minilang
```
**What to check:**
- `5 + 3 * 2` should show multiplication first (nested BinaryExpr)
- Comparison operators (==, >=, !=) should have correct BinaryExpr nodes
- Division and subtraction in `a / 2 - 1` should respect precedence (division first)

### 4. ast_test_function.minilang
Tests function declarations with various parameter counts.
```bash
./parser test/input/ast_test_function.minilang
```
**What to check:**
- FunDecNode with name "add", 2 parameters (a and b), return type INT
- FunDecNode with name "noArgs", 0 parameters (empty param_list), return type BOOL
- Each function should have a code block with statements

### 5. ast_test_control_flow.minilang
Tests if and while statements.
```bash
./parser test/input/ast_test_control_flow.minilang
```
**What to check:**
- IfStmt node with condition expression and then_block
- WhileStmt node with condition expression and block
- Print statement inside if block
- Assignment statement inside while block

### 6. ast_test_nested.minilang
Tests nested blocks and if-else.
```bash
./parser test/input/ast_test_nested.minilang
```
**What to check:**
- IfStmt with both then_block and else_block
- Nested variable declarations (VarDecNode, LetDecNode) inside blocks
- WhileStmt nested inside if block
- Proper block structure showing code_item_list hierarchy

### 7. ast_test_function_call.minilang
Tests function calls with arguments.
```bash
./parser test/input/ast_test_function_call.minilang
```
**What to check:**
- FunctionCallExpr node with name "compute" and 2 argument expressions
- Arguments should be LiteralExpr nodes (5 and 3)
- Function call result assigned to variable

## Quick Test All
```bash
for file in test/input/ast_test_*.minilang; do
    echo "=== Testing $file ==="
    ./parser "$file"
    echo ""
done
```

## What to Look For in AST Output

### Good Signs:
- Proper nesting/indentation in the tree
- Operator precedence is correct (multiplication/division before addition/subtraction)
- All node types appear (FunDecNode, VarDecNode, BinaryExprNode, etc.)
- Parameters and arguments are in the right order
- Blocks contain their statements/declarations
- Types are correct (INT, FLOAT, BOOL)

### Common Issues to Watch For:
- Reversed precedence (addition before multiplication)
- Missing parameters or arguments
- Incorrect operator strings
- Wrong types on literals
- Missing else blocks
- Empty blocks that should have content


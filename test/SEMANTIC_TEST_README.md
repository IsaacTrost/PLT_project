# Semantic Analysis Test Suite

This directory contains comprehensive tests for all semantic analysis rules in MiniLang.

## Test Categories

### 1. Scoping and Declaration Tests

| Test File | Error Type | Description |
|-----------|------------|-------------|
| `semantic_redeclared_identifier.minilang` | REDECLARED_IDENTIFIER | Variable declared twice in same scope |
| `semantic_redeclared_function.minilang` | REDECLARED_FUNCTION | Function declared twice in same scope |
| `semantic_undeclared_identifier.minilang` | UNDECLARED_IDENTIFIER | Variable used but not declared |
| `semantic_undeclared_function.minilang` | UNDECLARED_FUNCTION | Function called but not declared |
| `semantic_not_a_function.minilang` | NOT_A_FUNCTION | Variable used in function call context |
| `semantic_function_used_as_variable.minilang` | FUNCTION_USED_AS_VARIABLE | Function used in assignment lhs |
| `semantic_assign_to_constant.minilang` | VAR_ASSIGN_TO_CONSTANT | Reassignment to `let` variable |
| `semantic_param_redeclaration.minilang` | REDECLARED_IDENTIFIER | Variable declared with same name as parameter |

### 2. Type System Tests

#### Type Checking Errors
| Test File | Error Type | Description |
|-----------|------------|-------------|
| `semantic_invalid_unary_operation.minilang` | INVALID_UNARY_OPERATION | Unary minus on BOOL |
| `semantic_invalid_binary_arithmetic.minilang` | INVALID_BINARY_OPERATION | Arithmetic with BOOL operand |
| `semantic_invalid_binary_comparison.minilang` | INVALID_BINARY_OPERATION | Comparing BOOL with numeric |
| `semantic_var_decl_type_mismatch.minilang` | VAR_DECL_TYPE_MISMATCH | FLOAT assigned to INT declaration |
| `semantic_var_assign_type_mismatch.minilang` | VAR_ASSIGN_TYPE_MISMATCH | FLOAT assigned to INT variable |
| `semantic_condition_not_bool_if.minilang` | CONDITION_NOT_BOOL | If condition is not BOOL |
| `semantic_condition_not_bool_while.minilang` | CONDITION_NOT_BOOL | While condition is not BOOL |
| `semantic_wrong_number_of_arguments.minilang` | WRONG_NUMBER_OF_ARGUMENTS | Function call with wrong arg count |
| `semantic_invalid_signature.minilang` | INVALID_SIGNATURE | Function call with wrong arg types |
| `semantic_return_type_mismatch.minilang` | RETURN_TYPE_MISMATCH | Return type doesn't match function |

#### Type Compatibility (Should Pass)
| Test File | Description |
|-----------|-------------|
| `semantic_type_compatible_int_to_float.minilang` | INT → FLOAT assignment (allowed) |
| `semantic_type_compatible_int_to_bool.minilang` | INT → BOOL assignment (allowed) |
| `semantic_bool_comparison.minilang` | BOOL == BOOL comparison (allowed) |
| `semantic_float_arithmetic.minilang` | FLOAT arithmetic results in FLOAT |

### 3. Control Flow Analysis Tests

| Test File | Error Type | Description |
|-----------|------------|-------------|
| `semantic_unreachable_code.minilang` | UNREACHABLE_CODE | Code after return in sequence |
| `semantic_unreachable_in_if.minilang` | UNREACHABLE_CODE | Code after return in if block |
| `semantic_dead_code_example.minilang` | DEAD_CODE or UNREACHABLE_CODE | Code after all branches return |
| `semantic_missing_return.minilang` | MISSING_RETURN | Not all paths return |
| `semantic_infinite_loop.minilang` | INFINITE_LOOP_DETECTED | while(true) with no exit |
| `semantic_all_paths_return.minilang` | (Should Pass) | All branches return correctly |

### 4. Scoping Tests (Should Pass)

| Test File | Description |
|-----------|-------------|
| `semantic_shadowing_allowed.minilang` | Shadowing in nested scopes is allowed |
| `semantic_nested_function_scope.minilang` | Nested functions can access outer scope |

## Running Tests

### Individual Test
```bash
./semanticanalyzer test/input/<test_file>.minilang
```

### Batch Testing
Create a simple test runner:

```bash
#!/bin/bash
# run_semantic_tests.sh

PASS=0
FAIL=0

for file in test/input/semantic_*.minilang; do
    echo "Testing: $file"
    ./semanticanalyzer "$file" > /dev/null 2>&1
    if [ $? -eq 0 ]; then
        echo "  ✓ PASS"
        ((PASS++))
    else
        echo "  ✗ FAIL"
        ((FAIL++))
    fi
done

echo ""
echo "Results: $PASS passed, $FAIL failed"
```

## Expected Behaviors

### Error Tests
These tests should **exit with an error** and print a semantic error message:
- All files starting with `semantic_` that test error conditions

### Success Tests
These tests should **pass semantic analysis** (no error):
- `semantic_shadowing_allowed.minilang`
- `semantic_type_compatible_*.minilang`
- `semantic_bool_comparison.minilang`
- `semantic_float_arithmetic.minilang`
- `semantic_all_paths_return.minilang`
- `semantic_nested_function_scope.minilang` (if nested functions are supported)

## Type Compatibility Reference

According to the semantic rules:

| Target Type | Source Type | Compatible? |
|-------------|-------------|-------------|
| FLOAT | INT | ✓ Yes (widening) |
| BOOL | INT | ✓ Yes (tolerated) |
| INT | BOOL | ✓ Yes (tolerated) |
| Any | Same Type | ✓ Yes |
| INT | FLOAT | ✗ No |
| BOOL | FLOAT | ✗ No |

## Expression Type Rules

### Arithmetic Operators (+, -, *, /)
- Both operands must be INT or FLOAT
- Result is FLOAT if either operand is FLOAT
- Result is INT if both operands are INT

### Comparison Operators (<, >, <=, >=, ==, !=)
- Both operands must be numeric OR both same type
- Result is always BOOL
- Cannot compare BOOL with numeric types

### Unary Minus (-)
- Operand must be INT or FLOAT
- Result type is same as operand type

## Debugging Tips

1. **Check scope levels**: Use debug prints to verify which scope variables are added to
2. **Verify type propagation**: Ensure binary/unary expressions assign types to `type_map`
3. **Object slicing**: Make sure containers use pointers (`Var*`, `Function*`) not values
4. **Visit order**: Expression should be visited before type checking in most cases


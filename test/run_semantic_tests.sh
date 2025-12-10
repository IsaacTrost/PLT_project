#!/bin/bash
# Semantic Test Runner for MiniLang
# Tests all semantic error conditions

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

ANALYZER="../semanticanalyzer"
INPUT_DIR="input"

# Check if analyzer exists
if [ ! -f "$ANALYZER" ]; then
    echo -e "${RED}Error: semanticanalyzer not found. Please run 'make' first.${NC}"
    exit 1
fi

TOTAL=0
PASS=0
FAIL=0

# Error tests - should fail with semantic error
declare -a ERROR_TESTS=(
    "semantic_redeclared_identifier.minilang:REDECLARED_IDENTIFIER"
    "semantic_redeclared_function.minilang:REDECLARED_FUNCTION"
    "semantic_undeclared_identifier.minilang:UNDECLARED_IDENTIFIER"
    "semantic_undeclared_function.minilang:UNDECLARED_FUNCTION"
    "semantic_not_a_function.minilang:NOT_A_FUNCTION"
    "semantic_function_used_as_variable.minilang:FUNCTION_USED_AS_VARIABLE"
    "semantic_assign_to_constant.minilang:VAR_ASSIGN_TO_CONSTANT"
    "semantic_param_redeclaration.minilang:REDECLARED_IDENTIFIER"
    "semantic_invalid_unary_operation.minilang:INVALID_UNARY_OPERATION"
    "semantic_invalid_binary_arithmetic.minilang:INVALID_BINARY_OPERATION"
    "semantic_invalid_binary_comparison.minilang:INVALID_BINARY_OPERATION"
    "semantic_var_decl_type_mismatch.minilang:VAR_DECL_TYPE_MISMATCH"
    "semantic_var_assign_type_mismatch.minilang:VAR_ASSIGN_TYPE_MISMATCH"
    "semantic_condition_not_bool_if.minilang:CONDITION_NOT_BOOL"
    "semantic_condition_not_bool_while.minilang:CONDITION_NOT_BOOL"
    "semantic_wrong_number_of_arguments.minilang:WRONG_NUMBER_OF_ARGUMENTS"
    "semantic_invalid_signature.minilang:INVALID_SIGNATURE"
    "semantic_return_type_mismatch.minilang:RETURN_TYPE_MISMATCH"
    "semantic_unreachable_code.minilang:UNREACHABLE_CODE"
    "semantic_unreachable_in_if.minilang:UNREACHABLE_CODE"
    "semantic_dead_code_example.minilang:UNREACHABLE_CODE"
    "semantic_missing_return.minilang:MISSING_RETURN"
)

# Success tests - should pass
declare -a SUCCESS_TESTS=(
    "semantic_shadowing_allowed.minilang"
    "semantic_type_compatible_int_to_float.minilang"
    "semantic_type_compatible_int_to_bool.minilang"
    "semantic_bool_comparison.minilang"
    "semantic_float_arithmetic.minilang"
    "semantic_all_paths_return.minilang"
)

echo "========================================"
echo "  MiniLang Semantic Analysis Test Suite"
echo "========================================"
echo ""

# Run error tests
echo -e "${YELLOW}Testing Error Detection:${NC}"
echo "----------------------------------------"

for test_spec in "${ERROR_TESTS[@]}"; do
    IFS=':' read -r test_file expected_error <<< "$test_spec"
    file_path="$INPUT_DIR/$test_file"
    
    ((TOTAL++))
    
    if [ ! -f "$file_path" ]; then
        echo -e "${RED}✗${NC} $test_file - FILE NOT FOUND"
        ((FAIL++))
        continue
    fi
    
    output=$($ANALYZER "$file_path" 2>&1)
    
    # Check if output contains "Semantic error"
    if echo "$output" | grep -q "Semantic error"; then
        # Check if it's the right type of error (case insensitive, flexible matching)
        error_lower=$(echo "$expected_error" | tr '[:upper:]' '[:lower:]' | tr '_' ' ')
        output_lower=$(echo "$output" | tr '[:upper:]' '[:lower:]')
        
        if echo "$output_lower" | grep -q "$error_lower"; then
            echo -e "${GREEN}✓${NC} $test_file"
            ((PASS++))
        else
            echo -e "${YELLOW}?${NC} $test_file - Wrong error type"
            echo "   Expected: $expected_error"
            echo "   Got: $output"
            ((FAIL++))
        fi
    else
        echo -e "${RED}✗${NC} $test_file - Should have failed but passed"
        echo "   Output: $output"
        ((FAIL++))
    fi
done

echo ""
echo -e "${YELLOW}Testing Valid Programs:${NC}"
echo "----------------------------------------"

for test_file in "${SUCCESS_TESTS[@]}"; do
    file_path="$INPUT_DIR/$test_file"
    
    ((TOTAL++))
    
    if [ ! -f "$file_path" ]; then
        echo -e "${RED}✗${NC} $test_file - FILE NOT FOUND"
        ((FAIL++))
        continue
    fi
    
    output=$($ANALYZER "$file_path" 2>&1)
    
    # Check that output does NOT contain "Semantic error", "Lexer error", or "Parser error"
    if echo "$output" | grep -qE "(Semantic error|Lexer error|Parser error|error:)"; then
        echo -e "${RED}✗${NC} $test_file - Should have passed but failed"
        echo "   Error: $output"
        ((FAIL++))
    else
        echo -e "${GREEN}✓${NC} $test_file"
        ((PASS++))
    fi
done

# Summary
echo ""
echo "========================================"
echo "  Test Results"
echo "========================================"
echo "Total:  $TOTAL"
echo -e "${GREEN}Passed: $PASS${NC}"
echo -e "${RED}Failed: $FAIL${NC}"
echo ""

if [ $FAIL -eq 0 ]; then
    echo -e "${GREEN}All tests passed! 🎉${NC}"
    exit 0
else
    echo -e "${RED}Some tests failed.${NC}"
    exit 1
fi


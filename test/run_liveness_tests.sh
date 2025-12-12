#!/bin/bash

# Script to run liveness analysis tests
# Usage: ./run_liveness_tests.sh

COMPILER="./compiler"
TEST_DIR="test/input"
OUTPUT_DIR="test/output"

# Create output directory if it doesn't exist
mkdir -p "$OUTPUT_DIR"

# Colors for output
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo "Running Liveness Analysis Tests"
echo "================================"
echo ""

# Find all liveness test files
TESTS=$(find "$TEST_DIR" -name "liveness_test_*.minilang" | sort)

if [ -z "$TESTS" ]; then
    echo -e "${RED}No liveness test files found!${NC}"
    exit 1
fi

PASSED=0
FAILED=0

for test_file in $TESTS; do
    test_name=$(basename "$test_file" .minilang)
    output_file="$OUTPUT_DIR/${test_name}.out"
    
    echo -e "${YELLOW}Testing: $test_name${NC}"
    
    # Run the compiler and capture stderr (where liveness info is printed)
    if $COMPILER "$test_file" "$output_file" 2>&1 | grep -q "Live In\|Live Out"; then
        echo -e "${GREEN}✓ $test_name - Liveness analysis output found${NC}"
        PASSED=$((PASSED + 1))
    else
        echo -e "${RED}✗ $test_name - No liveness analysis output${NC}"
        FAILED=$((FAILED + 1))
    fi
    echo ""
done

echo "================================"
echo -e "Results: ${GREEN}$PASSED passed${NC}, ${RED}$FAILED failed${NC}"
echo ""

if [ $FAILED -eq 0 ]; then
    exit 0
else
    exit 1
fi


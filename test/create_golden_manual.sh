#!/bin/bash

# Helper script to manually create golden outputs
# Usage: ./test/create_golden_manual.sh <test_file.minilang>

# Colors
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

COMPILER="./compiler"
GOLDEN_DIR="test/golden"
OUTPUT_ASM="output.S"

if [ $# -lt 1 ]; then
    echo "Usage: $0 <test_file.minilang>"
    echo "Example: $0 test/input/complex_test_1.minilang"
    exit 1
fi

test_file="$1"
test_name=$(basename "$test_file" .minilang)
golden_file="$GOLDEN_DIR/${test_name}.golden"

# Check if test file exists
if [ ! -f "$test_file" ]; then
    echo "Error: Test file not found: $test_file"
    exit 1
fi

# Check if compiler exists
if [ ! -f "$COMPILER" ]; then
    echo "Error: Compiler not found. Run 'make' first."
    exit 1
fi

mkdir -p "$GOLDEN_DIR"

echo -e "${BLUE}Compiling: $test_file${NC}"
if ! $COMPILER "$test_file" > /dev/null 2>&1; then
    echo "Error: Compilation failed"
    exit 1
fi

if [ ! -f "$OUTPUT_ASM" ]; then
    echo "Error: No output.S generated"
    exit 1
fi

# Find MIPS simulator
if command -v spim &> /dev/null; then
    echo -e "${BLUE}Running with spim...${NC}"
    OUTPUT=$(spim -file "$OUTPUT_ASM" 2>&1 | \
        grep -v "^SPIM" | \
        grep -v "^Copyright" | \
        grep -v "^All Rights" | \
        grep -v "^See the file README" | \
        grep -v "^SPIM is distributed" | \
        grep -v "^Loading" | \
        grep -v "^\(MIPS\)" | \
        sed '/^$/d')
elif command -v mars &> /dev/null; then
    echo -e "${BLUE}Running with mars...${NC}"
    if [ -f "/usr/share/mars/Mars.jar" ]; then
        OUTPUT=$(java -jar /usr/share/mars/Mars.jar nc "$OUTPUT_ASM" 2>&1 | \
            grep -v "^MARS" | \
            grep -v "^Copyright" | \
            sed '/^$/d')
    else
        OUTPUT=$(mars nc "$OUTPUT_ASM" 2>&1 | \
            grep -v "^MARS" | \
            grep -v "^Copyright" | \
            sed '/^$/d')
    fi
else
    echo "Error: No MIPS simulator found (spim or mars)"
    exit 1
fi

# Normalize output
NORMALIZED_OUTPUT=$(echo "$OUTPUT" | \
    tr -d '\r' | \
    grep -E '^-?[0-9]+(\.[0-9]+)?$|^[0-9]+\.[0-9]+$' | \
    tr '\n' ' ' | \
    sed 's/  */ /g' | \
    sed 's/^[[:space:]]*//' | \
    sed 's/[[:space:]]*$//')

if [ -z "$NORMALIZED_OUTPUT" ]; then
    NORMALIZED_OUTPUT=$(echo "$OUTPUT" | \
        tr -d '\r' | \
        grep -v -E '^(SPIM|MARS|Copyright|All Rights|See the|Loading|Version|Runtime Error)' | \
        grep -v '^$' | \
        tr '\n' ' ' | \
        sed 's/  */ /g' | \
        sed 's/^[[:space:]]*//' | \
        sed 's/[[:space:]]*$//')
fi

echo ""
echo -e "${YELLOW}Raw output:${NC}"
echo "$OUTPUT"
echo ""
echo -e "${YELLOW}Normalized output:${NC}"
if [ -z "$NORMALIZED_OUTPUT" ]; then
    echo "(empty)"
else
    echo "$NORMALIZED_OUTPUT"
fi
echo ""

read -p "Save this as golden output? (y/n): " confirm
if [[ $confirm =~ ^[Yy]$ ]]; then
    echo "$NORMALIZED_OUTPUT" > "$golden_file"
    echo -e "${GREEN}✓ Saved to $golden_file${NC}"
else
    echo "Not saved."
fi

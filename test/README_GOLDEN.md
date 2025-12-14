# Golden Output Testing

This directory contains golden outputs for regression testing.

## Important Note

**There is no reference compiler for this language.** Golden outputs are generated from your current compiler implementation. You must manually verify they are correct before using them for regression testing.

## Usage

### Option 1: Generate and Manually Verify

Generate golden outputs from your current compiler:

```bash
./test_golden.sh --generate
```

This will:
1. Compile each test file with your compiler
2. Run the generated MIPS assembly
3. Save the output to `test/golden/<test_name>.golden`

**You must then manually verify each golden file is correct** by:
- Reviewing the test source code
- Manually calculating expected outputs
- Running the test manually and comparing
- Editing the `.golden` files if needed

### Option 2: Interactive Verification

Use interactive mode to verify outputs one by one:

```bash
./test_golden.sh --verify
```

This will:
1. Compile and run each test
2. Show you the output
3. Ask if it's correct (y/n/skip)
4. Only save outputs you confirm as correct

### Run Tests Against Golden Outputs

Once you have verified golden outputs:

```bash
./test_golden.sh
```

This will:
1. Compile each test file
2. Run the generated MIPS assembly
3. Compare output with golden files
4. Report pass/fail status

### Manual Golden Output Creation

You can also manually create/edit golden output files:

1. Run a test manually: `./compiler test/input/test_name.minilang && spim -file output.S`
2. Copy the output (numbers only, space-separated)
3. Save to `test/golden/test_name.golden`
4. Normalize: remove extra whitespace, one number per space

## Requirements

- MIPS simulator: `spim` or `mars`
- Compiler built: run `make` first

## Test Files Included

The script tests all non-error test files:
- `complex_test_*.minilang` - Complex nested function tests
- `float_*.minilang` - Float operation tests
- `nested_scope_*.minilang` - Nested scope tests
- `loop_termination_test_*.minilang` - Loop termination tests
- `ast_test_*.minilang` - AST tests
- `semantic_*_allowed.minilang` - Semantic tests that should pass
- Basic language feature tests

## Output Format

Golden outputs are normalized:
- Extra whitespace removed
- Newlines converted to spaces
- Empty lines removed
- Output is a single line of space-separated values

This makes comparison robust against minor formatting differences.

## Troubleshooting

### Timeouts
If a test times out, it may indicate an infinite loop bug. Check the generated `output.S` for the test.

### Output Mismatches
If output doesn't match:
1. Check if the test logic changed
2. Verify the MIPS simulator is working correctly
3. Manually run: `spim -file output.S` to see actual output

### Missing Golden Files
If golden files are missing, run with `--generate` first.

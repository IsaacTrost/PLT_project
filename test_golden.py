#!/usr/bin/env python3
"""
Script to test all non-error tests against golden outputs
Usage: 
  python3 test_golden.py              # Run tests and compare against golden outputs
  python3 test_golden.py --generate    # Generate golden outputs from current compiler (verify manually!)
  python3 test_golden.py --verify      # Interactive mode: show output and confirm each one
"""

import os
import sys
import subprocess
import re
import shutil
from pathlib import Path
from typing import Optional, Tuple

# Configuration
COMPILER = "./compiler"
TEST_DIR = "test/input"
GOLDEN_DIR = "test/golden"
OUTPUT_ASM = "output.S"
TIMEOUT = 10  # Timeout in seconds

# ANSI color codes
class Colors:
    GREEN = '\033[0;32m'
    RED = '\033[0;31m'
    YELLOW = '\033[1;33m'
    BLUE = '\033[0;34m'
    CYAN = '\033[0;36m'
    NC = '\033[0m'  # No Color

# Test files that should pass (non-error tests)
PASS_TESTS = [
    "complex_test_1.minilang",
    "complex_test_2.minilang",
    "complex_test_3.minilang",
    "complex_test_4.minilang",
    "complex_test_5.minilang",
    "float_comparison_test.minilang",
    "float_comparison_test1.minilang",
    "float_immediate_test.minilang",
    "float_operations_test.minilang",
    "nested_scope_test.minilang",
    "nested_scope_chain_test.minilang",
    "nested_scope_closure_test.minilang",
    "nested_scope_modify_test.minilang",
    "nested_scope_bool_test.minilang",
    "nested_scope_float_test.minilang",
    "nested_scope_float_chain_test.minilang",
    "loop_termination_test_1.minilang",
    "loop_termination_test_2.minilang",
    "loop_termination_test_3.minilang",
    "loop_termination_test_4.minilang",
    "loop_termination_test_5.minilang",
    "loop_termination_test_6.minilang",
    "loop_termination_test_7.minilang",
    "loop_termination_test_8.minilang",
    "loop_termination_test_9.minilang",
    "loop_termination_test_10.minilang",
    "loop_termination_test_11.minilang",
    "loop_termination_test_12.minilang",
    "ast_test_control_flow.minilang",
    "ast_test_function_call.minilang",
    "ast_test_function.minilang",
    "ast_test_literals.minilang",
    "ast_test_nested.minilang",
    "ast_test_simple_expr.minilang",
    "expr.minilang",
    "function_definition_and_assignment.minilang",
    "operators.minilang",
]

# SPIM error patterns to filter out



def find_mips_simulator() -> Tuple[Optional[str], Optional[list]]:
    """Find available MIPS simulator and return (name, command_list)."""
    if shutil.which("spim"):
        # Use -quiet to suppress warnings (but keep -exception for runtime error handling)
        return ("spim", ["spim", "-quiet", "-file"])
    elif shutil.which("mars"):
        # Try to find mars jar
        if os.path.exists("/usr/share/mars/Mars.jar"):
            return ("mars", ["java", "-jar", "/usr/share/mars/Mars.jar", "nc"])
        elif os.path.exists("Mars.jar"):
            return ("mars", ["java", "-jar", "Mars.jar", "nc"])
        else:
            return ("mars", ["mars", "nc"])
    return (None, None)


def filter_spim_output(raw_output: str) -> str:
    """Filter out SPIM error messages and keep only program output."""
    lines = raw_output.split('\n')
    filtered_lines = []
    
    for line in lines:
        line = line.strip()
        if not line:
            continue
        
        # Check if line matches any error pattern
        is_error = False
        if "error" in line:
            is_error = True
        
        if not is_error:
            filtered_lines.append(line)
    
    return '\n'.join(filtered_lines)


def extract_numbers(output: str) -> str:
    """Extract only numbers (integers, floats, bools) from output, removing all whitespace."""
    if not output:
        return ""
    
    # First, try to find clean lines that are just numbers
    lines = output.split('\n')
    clean_numbers = []
    
    for line in lines:
        line = line.strip()
        # Match: integers, floats, negative numbers, bools (0/1)
        if re.match(r'^-?\d+(\.\d+)?$|^\d+\.\d+$|^[01]$', line):
            clean_numbers.append(line)
    
    if clean_numbers:
        # Join all numbers and remove whitespace
        return ''.join(clean_numbers)
    
    # If no clean lines, extract all number sequences from the output
    numbers = re.findall(r'\d+(?:\.\d+)?', output)
    return ''.join(numbers)


def normalize_output(output: str, is_spim: bool) -> str:
    """Normalize output by filtering errors and extracting numbers."""
    if is_spim:
        filtered = filter_spim_output(output)
    else:
        filtered = output
    
    normalized = extract_numbers(filtered)
    # Final cleanup: remove any non-numeric characters except decimal points and minus signs
    normalized = re.sub(r'[^0-9.\-]', '', normalized)
    return normalized


def has_spim_errors(raw_output: str) -> bool:
    """Check if SPIM output contains parser/execution errors."""
    error_patterns = [
        r'syntax error',
        r'Label is defined',
        r'undefined symbol',
        r'Instruction references undefined',
        r'Attempt to execute non-instruction',
    ]
    
    for pattern in error_patterns:
        if re.search(pattern, raw_output, re.IGNORECASE):
            return True
    return False


def run_test(test_path: str, sim_cmd: list, sim_name: str, timeout: int) -> Tuple[Optional[str], int, bool]:
    """
    Run a test and return (normalized_output, exit_code, timed_out).
    Returns (None, exit_code, timed_out) if there was an error.
    """
    try:
        result = subprocess.run(
            sim_cmd + [OUTPUT_ASM],
            capture_output=True,
            text=True,
            timeout=timeout,
        )
        
        # Combine stdout and stderr (SPIM outputs to stderr)
        raw_output = result.stdout + result.stderr
        exit_code = result.returncode
        timed_out = False
        
        return raw_output, exit_code, timed_out
        
    except subprocess.TimeoutExpired:
        return None, 124, True
    except Exception as e:
        print(f"{Colors.RED}Error running simulator: {e}{Colors.NC}")
        return None, 1, False


def main():
    # Parse command line arguments
    generate_mode = False
    verify_mode = False
    
    if len(sys.argv) > 1:
        if sys.argv[1] == "--generate":
            generate_mode = True
        elif sys.argv[1] == "--verify":
            generate_mode = True
            verify_mode = True
    
    # Find MIPS simulator
    sim_name, sim_cmd = find_mips_simulator()
    if sim_name is None:
        print(f"{Colors.RED}Error: No MIPS simulator found!{Colors.NC}")
        print("Please install one of: spim or mars")
        sys.exit(1)
    
    # Check if compiler exists
    if not os.path.exists(COMPILER):
        print(f"{Colors.RED}Error: Compiler not found at {COMPILER}{Colors.NC}")
        print("Please run 'make' first.")
        sys.exit(1)
    
    # Create golden directory if generating
    if generate_mode:
        os.makedirs(GOLDEN_DIR, exist_ok=True)
        if verify_mode:
            print(f"{Colors.CYAN}Interactive golden output generation...{Colors.NC}")
            print(f"{Colors.YELLOW}For each test, you'll see the output and can confirm if it's correct.{Colors.NC}")
        else:
            print(f"{Colors.CYAN}Generating golden outputs from current compiler...{Colors.NC}")
            print(f"{Colors.YELLOW}NOTE: These outputs are generated from YOUR compiler.{Colors.NC}")
            print(f"{Colors.YELLOW}Please verify they are correct before using as golden outputs!{Colors.NC}")
        print()
    else:
        if not os.path.exists(GOLDEN_DIR):
            print(f"{Colors.RED}Error: Golden directory not found: {GOLDEN_DIR}{Colors.NC}")
            print("Run with --generate to create golden outputs from current compiler.")
            print("Or run with --verify for interactive verification.")
            sys.exit(1)
    
    # Statistics
    passed = 0
    failed = 0
    timeout_count = 0
    compile_error = 0
    mismatch = 0
    
    if not generate_mode:
        print(f"{Colors.BLUE}Using MIPS simulator: {sim_name}{Colors.NC}")
        print(f"{Colors.BLUE}Timeout: {TIMEOUT}s{Colors.NC}")
        print()
        print("Testing against golden outputs")
        print("==============================")
        print()
    else:
        print(f"{Colors.BLUE}Using MIPS simulator: {sim_name}{Colors.NC}")
        print()
    
    # Process each test
    for test_file in PASS_TESTS:
        test_path = os.path.join(TEST_DIR, test_file)
        test_name = os.path.splitext(test_file)[0]
        golden_file = os.path.join(GOLDEN_DIR, f"{test_name}.golden")
        
        # Skip if test file doesn't exist
        if not os.path.exists(test_path):
            if not generate_mode:
                print(f"{Colors.YELLOW}⚠ {test_name} - Test file not found, skipping{Colors.NC}")
            continue
        
        if not generate_mode:
            print(f"{Colors.YELLOW}Testing: {test_name}{Colors.NC}")
        else:
            print(f"{Colors.CYAN}Generating: {test_name}{Colors.NC}")
        
        # Compile the test
        try:
            result = subprocess.run(
                [COMPILER, test_path],
                capture_output=True,
                timeout=30,
            )
            if result.returncode != 0:
                if not generate_mode:
                    print(f"{Colors.RED}✗ {test_name} - COMPILATION FAILED{Colors.NC}")
                    compile_error += 1
                    failed += 1
                else:
                    print(f"{Colors.RED}  ⚠ Compilation failed, skipping{Colors.NC}")
                print()
                continue
        except Exception as e:
            if not generate_mode:
                print(f"{Colors.RED}✗ {test_name} - COMPILATION ERROR: {e}{Colors.NC}")
                compile_error += 1
                failed += 1
            else:
                print(f"{Colors.RED}  ⚠ Compilation error, skipping{Colors.NC}")
            print()
            continue
        
        if not os.path.exists(OUTPUT_ASM):
            if not generate_mode:
                print(f"{Colors.RED}✗ {test_name} - NO OUTPUT GENERATED{Colors.NC}")
                compile_error += 1
                failed += 1
            else:
                print(f"{Colors.RED}  ⚠ No output generated, skipping{Colors.NC}")
            print()
            continue
        
        # Run the program
        raw_output, exit_code, timed_out = run_test(test_path, sim_cmd, sim_name, TIMEOUT)
        
        # Check for timeout
        if timed_out:
            if not generate_mode:
                print(f"{Colors.RED}✗ {test_name} - TIMEOUT (infinite loop?){Colors.NC}")
                timeout_count += 1
                failed += 1
            else:
                print(f"{Colors.RED}  ⚠ Timeout, skipping{Colors.NC}")
            print()
            continue
        
        if raw_output is None:
            if not generate_mode:
                print(f"{Colors.RED}✗ {test_name} - SIMULATOR ERROR{Colors.NC}")
                compile_error += 1
                failed += 1
            else:
                print(f"{Colors.RED}  ⚠ Simulator error, skipping{Colors.NC}")
            print()
            continue
        
        # Normalize output
        normalized_output = normalize_output(raw_output, sim_name == "spim")
        
        # Check if SPIM had parser/loading errors and no valid output was extracted
        if sim_name == "spim" and not normalized_output:
            if has_spim_errors(raw_output):
                if not generate_mode:
                    print(f"{Colors.RED}✗ {test_name} - SPIM PARSER/EXECUTION ERROR{Colors.NC}")
                    print(f"{Colors.YELLOW}  SPIM failed to parse or execute the generated assembly{Colors.NC}")
                    compile_error += 1
                    failed += 1
                else:
                    print(f"{Colors.RED}  ⚠ SPIM parser/execution error, skipping{Colors.NC}")
                print()
                continue
        
        if generate_mode:
            # Generate golden output
            if verify_mode:
                # Interactive verification
                print(f"{Colors.CYAN}Output for {test_name} (no whitespace):{Colors.NC}")
                if not normalized_output:
                    print(f"{Colors.YELLOW}  (No output - program may not print anything){Colors.NC}")
                else:
                    print(f"{Colors.BLUE}  {normalized_output}{Colors.NC}")
                print()
                confirm = input("Is this output correct? (y/n/skip): ").strip().lower()
                if confirm in ['y', 'yes']:
                    with open(golden_file, 'w') as f:
                        f.write(normalized_output)
                    print(f"{Colors.GREEN}  ✓ Saved as golden output (whitespace-stripped){Colors.NC}")
                else:
                    print(f"{Colors.YELLOW}  ⚠ Skipped - output not saved{Colors.NC}")
            else:
                # Auto-generate
                with open(golden_file, 'w') as f:
                    f.write(normalized_output)
                if not normalized_output:
                    print(f"{Colors.YELLOW}  ⚠ Generated (empty output - verify this is correct){Colors.NC}")
                else:
                    print(f"{Colors.GREEN}  ✓ Generated (no whitespace): {normalized_output}{Colors.NC}")
        else:
            # Compare with golden
            if not os.path.exists(golden_file):
                print(f"{Colors.RED}✗ {test_name} - GOLDEN FILE NOT FOUND{Colors.NC}")
                failed += 1
                print()
                continue
            
            with open(golden_file, 'r') as f:
                golden_content = re.sub(r'\s', '', f.read())
            
            if normalized_output == golden_content:
                print(f"{Colors.GREEN}✓ {test_name} - PASSED{Colors.NC}")
                passed += 1
            else:
                print(f"{Colors.RED}✗ {test_name} - OUTPUT MISMATCH{Colors.NC}")
                print(f"{Colors.YELLOW}  Expected (no whitespace): {golden_content}{Colors.NC}")
                print(f"{Colors.YELLOW}  Got (no whitespace):      {normalized_output}{Colors.NC}")
                mismatch += 1
                failed += 1
        
        print()
    
    # Summary
    if not generate_mode:
        print("==============================")
        print("Test Results Summary")
        print("==============================")
        print(f"Total tests:     {len(PASS_TESTS)}")
        print(f"{Colors.GREEN}Passed:          {passed}{Colors.NC}")
        print(f"{Colors.RED}Failed:          {failed}{Colors.NC}")
        print(f"{Colors.RED}  - Timeouts:     {timeout_count}{Colors.NC}")
        print(f"{Colors.RED}  - Compile err:  {compile_error}{Colors.NC}")
        print(f"{Colors.RED}  - Mismatches:   {mismatch}{Colors.NC}")
        print()
        
        if failed == 0:
            print(f"{Colors.GREEN}✓ All tests passed!{Colors.NC}")
            sys.exit(0)
        else:
            print(f"{Colors.RED}✗ Some tests failed.{Colors.NC}")
            sys.exit(1)
    else:
        print("==============================")
        if verify_mode:
            print(f"{Colors.GREEN}✓ Interactive verification complete{Colors.NC}")
        else:
            print(f"{Colors.GREEN}✓ Golden outputs generated in {GOLDEN_DIR}{Colors.NC}")
            print(f"{Colors.YELLOW}⚠ IMPORTANT: Please verify these outputs are correct!{Colors.NC}")
            print(f"{Colors.YELLOW}   They were generated from your current compiler.{Colors.NC}")
            print(f"{Colors.YELLOW}   Review the files in {GOLDEN_DIR} and correct if needed.{Colors.NC}")
        sys.exit(0)


if __name__ == "__main__":
    main()

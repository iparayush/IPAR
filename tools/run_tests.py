#!/usr/bin/env python3
import subprocess
import os
import sys

GREEN = "\033[1;32m"
RED = "\033[1;31m"
BOLD = "\033[1m"
RESET = "\033[0m"

passed = 0
failed = 0

def run_test(name, fn):
    global passed, failed
    print(f"  Testing {name:.<45} ", end="", flush=True)
    try:
        fn()
        print(f"{GREEN}[PASS]{RESET}")
        passed += 1
    except Exception as e:
        print(f"{RED}[FAIL]{RESET}")
        print(f"    Error: {e}")
        failed += 1

def run_cmd(cmd):
    p = subprocess.run(cmd, shell=True, capture_output=True, text=True)
    return p.returncode, p.stdout, p.stderr

def test_lexer_and_parser():
    rc, out, err = run_cmd("./bin/iparc check examples/hello.ipar")
    if rc != 0: raise RuntimeError(f"iparc check failed: {err}")

def test_semantic_err_undefined():
    rc, out, err = run_cmd("./bin/iparc check tests/semantic/err_undefined_var.ipar")
    if rc == 0 or "E0012" not in (out + err):
        raise RuntimeError("Expected E0012 undefined variable error")

def test_semantic_err_type_mismatch():
    rc, out, err = run_cmd("./bin/iparc check tests/semantic/err_type_mismatch.ipar")
    if rc == 0 or "E2014" not in (out + err):
        raise RuntimeError("Expected E2014 type mismatch error")

def test_semantic_err_const_assign():
    rc, out, err = run_cmd("./bin/iparc check tests/semantic/err_const_assign.ipar")
    if rc == 0 or "E2010" not in (out + err):
        raise RuntimeError("Expected E2010 const assignment error")

def test_semantic_err_return_mismatch():
    rc, out, err = run_cmd("./bin/iparc check tests/semantic/err_return_mismatch.ipar")
    if rc == 0 or "E2021" not in (out + err):
        raise RuntimeError("Expected E2021 return type mismatch error")

def test_semantic_err_missing_return():
    rc, out, err = run_cmd("./bin/iparc check tests/semantic/err_missing_return.ipar")
    if rc == 0 or "E2022" not in (out + err):
        raise RuntimeError("Expected E2022 missing return path error")

def test_ir_generation():
    rc, out, err = run_cmd("./bin/iparc emit-ir examples/add.ipar")
    if rc != 0 or "function @add" not in out:
        raise RuntimeError(f"IR generation failed: {err}")

def test_asm_generation():
    rc, out, err = run_cmd("./bin/iparc emit-asm examples/add.ipar")
    if rc != 0 or "_add:" not in out:
        raise RuntimeError(f"ASM generation failed: {err}")

def test_integration_hello():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_hello.ipar")
    if rc != 0 or out != "Hello, IPAR!":
        raise RuntimeError(f"Unexpected output: '{out}', error: {err}")

def test_integration_math():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_math.ipar")
    expected = "42\n25\n4\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_condition():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_condition.ipar")
    expected = "Greater\nEqual\nSmaller\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_loops():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_loops.ipar")
    expected = "15\n10 9 8 \n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_globals():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_globals.ipar")
    expected = "100\n5\n17\n107\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_strings():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_strings.ipar")
    expected = "hello world\ntrue\ntrue\nfalse\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_exit():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_exit.ipar")
    expected = "before exit\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_short_circuit():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_short_circuit.ipar")
    expected = "false\ntrue\n0\ntrue\nfalse\n2\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_break_continue():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_break_continue.ipar")
    expected = "16\n12\n6\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_compound_ops():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_compound_ops.ipar")
    expected = "15\n12\n48\n8\n3\n3\n4\n5\n5\n3\nhi!\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_arrays():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_arrays.ipar")
    expected = "3\n20\n4\n105\n15\n3\n0\nhello ipar!\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_structs():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_structs.ipar")
    expected = "3\n4\n15\n3\n15\nbox\n3\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_strings_ext():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_strings_ext.ipar")
    expected = "12\nH\ntrue\nIPAR\n42!\ntrue\n1240\ntrue\ntrue\ntrue\ntrue\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_panic():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_panic.ipar")
    expected = "assert passed\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_imports():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_imports.ipar")
    expected = "6\n8\n20\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def test_integration_stdlib():
    rc, out, err = run_cmd("./bin/iparc run tests/integration/test_stdlib.ipar")
    expected = "15\n4\n9\n1024\ntrue\ntrue\ntrue\n2\nababab\n16\n1\n9\ntrue\n2\ntrue\ntrue\nfile io ok\n"
    if rc != 0 or out != expected:
        raise RuntimeError(f"Expected '{expected}', got '{out}'")

def main():
    print(f"\n{BOLD}Running IPAR Compiler Test Suite{RESET}\n")

    print(f"{BOLD}[1. Lexer & Parser Tests]{RESET}")
    run_test("Lexer & Parser Grammar Check", test_lexer_and_parser)

    print(f"\n{BOLD}[2. Semantic Analysis Tests]{RESET}")
    run_test("Undefined Variable (E0012)", test_semantic_err_undefined)
    run_test("Type Mismatch Check (E2014)", test_semantic_err_type_mismatch)
    run_test("Const Reassignment Check (E2010)", test_semantic_err_const_assign)
    run_test("Return Type Mismatch Check (E2021)", test_semantic_err_return_mismatch)
    run_test("Missing Return Path Check (E2022)", test_semantic_err_missing_return)

    print(f"\n{BOLD}[3. IR & ARM64 CodeGen Tests]{RESET}")
    run_test("Intermediate Representation Emit", test_ir_generation)
    run_test("ARM64 Target Assembly Emit", test_asm_generation)

    print(f"\n{BOLD}[4. Native Execution Integration Tests]{RESET}")
    run_test("hello.ipar -> Mach-O Executable", test_integration_hello)
    run_test("math.ipar -> Arithmetic & Functions", test_integration_math)
    run_test("condition.ipar -> Branching & Chaining", test_integration_condition)
    run_test("loops.ipar -> For & While Loop Execution", test_integration_loops)
    run_test("globals.ipar -> Global Variables & Consts", test_integration_globals)
    run_test("strings.ipar -> String Concat & Equality", test_integration_strings)
    run_test("exit.ipar -> ipar_exit Builtin", test_integration_exit)
    run_test("short_circuit.ipar -> && and || Short-Circuit", test_integration_short_circuit)
    run_test("break_continue.ipar -> Loop break/continue", test_integration_break_continue)
    run_test("compound_ops.ipar -> +=/-=/*=/++ / --", test_integration_compound_ops)
    run_test("arrays.ipar -> Dynamic & Fixed Arrays", test_integration_arrays)
    run_test("structs.ipar -> Structs & Field Access", test_integration_structs)
    run_test("strings_ext.ipar -> len/index/substr/parse", test_integration_strings_ext)
    run_test("panic.ipar -> assert() and panic()", test_integration_panic)
    run_test("imports.ipar -> Multi-file Imports", test_integration_imports)
    run_test("stdlib.ipar -> Standard Library & File I/O", test_integration_stdlib)

    print(f"\n{BOLD}--------------------------------------------------{RESET}")
    print(f"Total Tests: {passed + failed} | {GREEN}Passed: {passed}{RESET} | {RED}Failed: {failed}{RESET}")
    print(f"{BOLD}--------------------------------------------------{RESET}\n")

    if failed > 0:
        sys.exit(1)
    sys.exit(0)

if __name__ == "__main__":
    main()

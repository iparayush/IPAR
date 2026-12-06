#include "ipar/diagnostics/Diagnostic.h"
#include "ipar/lexer/Lexer.h"
#include "ipar/parser/Parser.h"
#include "ipar/semantic/SemanticAnalyzer.h"
#include "ipar/ir/IRGenerator.h"
#include "ipar/codegen/llvm/LLVMIRCodeGen.h"
#include "ipar/driver/Driver.h"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#if !defined(_WIN32)
#include <sys/wait.h>
#include <unistd.h>
#define ipar_test_pid getpid
#else
#include <process.h>
#define ipar_test_pid _getpid
#endif

namespace fs = std::filesystem;
using namespace ipar;

namespace {

struct CmdResult {
    int exitCode{-1};
    std::string output;
};

CmdResult runShell(const std::string& cmd) {
    CmdResult res;
    std::string fullCmd = cmd + " 2>&1";
#if defined(_WIN32)
    FILE* pipe = _popen(fullCmd.c_str(), "r");
#else
    FILE* pipe = popen(fullCmd.c_str(), "r");
#endif
    if (!pipe) {
        throw std::runtime_error("Failed to popen: " + cmd);
    }
    std::array<char, 512> buf;
    while (fgets(buf.data(), static_cast<int>(buf.size()), pipe) != nullptr) {
        res.output += buf.data();
    }
#if defined(_WIN32)
    res.exitCode = _pclose(pipe);
#else
    int raw = pclose(pipe);
    res.exitCode = WIFEXITED(raw) ? WEXITSTATUS(raw) : 1;
#endif
    return res;
}

void assertTrue(bool cond, const std::string& msg) {
    if (!cond) {
        throw std::runtime_error(msg);
    }
}

void assertContains(const std::string& haystack, const std::string& needle, const std::string& context) {
    if (haystack.find(needle) == std::string::npos) {
        throw std::runtime_error(context + ": expected substring '" + needle + "', got:\n" + haystack);
    }
}

std::unique_ptr<Program> parseAndCheck(const std::string& source,
                                       DiagnosticEngine& diag,
                                       bool expectErrors = false) {
    Lexer lexer(source, "test.ipar", diag);
    auto tokens = lexer.tokenizeAll();
    if (!expectErrors) {
        assertTrue(!diag.hasErrors(), "Unexpected lexer error");
    }

    Parser parser(std::move(tokens), diag);
    auto prog = parser.parseProgram();
    if (!expectErrors) {
        assertTrue(prog != nullptr && !diag.hasErrors(), "Unexpected parser error");
    }

    if (prog && !diag.hasErrors()) {
        SemanticAnalyzer sema(diag);
        sema.analyze(*prog);
    }
    return prog;
}

bool hasDiagCode(const DiagnosticEngine& diag, const std::string& code) {
    for (const auto& d : diag.getDiagnostics()) {
        if (d.code == code) return true;
    }
    return false;
}

void testLexerTokensAndLocations() {
    std::string src = "// header comment\nfn main() {\n    let x = 42;\n    Show(\"hi\");\n}\n";
    DiagnosticEngine diag(src, "lex.ipar");
    Lexer lexer(src, "lex.ipar", diag);
    auto tokens = lexer.tokenizeAll();

    assertTrue(!diag.hasErrors(), "Lexer reported unexpected error");
    assertTrue(tokens.size() >= 15, "Expected >= 15 tokens");
    assertTrue(tokens[0].type == TokenType::KwFn, "Expected 'fn' keyword");
    assertTrue(tokens[0].location.line == 2, "Expected 'fn' on line 2");
    assertTrue(tokens[0].location.col == 1, "Expected 'fn' at col 1");
    assertTrue(tokens[1].type == TokenType::Identifier && tokens[1].lexeme == "main", "Expected 'main'");
    assertTrue(tokens.back().type == TokenType::Eof, "Expected EOF token at end");
}

void testLexerInvalidStringDiagnostic() {
    std::string src = "fn main() {\n    let s = \"unterminated\n}\n";
    DiagnosticEngine diag(src, "bad_str.ipar");
    Lexer lexer(src, "bad_str.ipar", diag);
    lexer.tokenizeAll();
    assertTrue(diag.hasErrors(), "Expected lexer error for unterminated string");
    assertTrue(!diag.getDiagnostics().empty(), "Expected at least one diagnostic");
}

void testLexerNonAsciiBytesSafe() {
    std::string src = "fn main() {\n    let s = \"\xC3\xA9\";\n    let \xFF = 1;\n}\n";
    DiagnosticEngine diag(src, "utf8.ipar");
    Lexer lexer(src, "utf8.ipar", diag);
    auto tokens = lexer.tokenizeAll();
    assertTrue(!tokens.empty() && tokens.back().type == TokenType::Eof, "Lexer should reach EOF safely");
    assertTrue(hasDiagCode(diag, "E0009"), "Expected E0009 for raw non-ASCII identifier byte");
}

void testParserAndASTPrecedence() {
    std::string src = R"(
        fn compute(a: int, b: int) -> int {
            return a + b * 2;
        }
        fn main() {
            let x = compute(3, 4);
            Show(x);
        }
    )";
    DiagnosticEngine diag(src, "ast.ipar");
    auto prog = parseAndCheck(src, diag);
    assertTrue(prog->functions.size() == 2, "Expected 2 functions in AST");
    assertTrue(prog->functions[0]->name == "compute", "Expected compute function");
    assertTrue(prog->functions[0]->params.size() == 2, "Expected 2 params");

    auto* retStmt = dynamic_cast<ReturnStmt*>(prog->functions[0]->body->statements[0].get());
    assertTrue(retStmt != nullptr, "Expected ReturnStmt");
    auto* addExpr = dynamic_cast<BinaryExpr*>(retStmt->value.get());
    assertTrue(addExpr != nullptr && addExpr->op == BinaryOp::Add, "Expected top-level Add node");
    auto* mulExpr = dynamic_cast<BinaryExpr*>(addExpr->rhs.get());
    assertTrue(mulExpr != nullptr && mulExpr->op == BinaryOp::Mul, "Expected right-hand Mul node for precedence");
}

void testInvalidSyntaxReportsError() {
    std::string src = "fn main() { let x = ; }";
    DiagnosticEngine diag(src, "bad_syntax.ipar");
    parseAndCheck(src, diag, true);
    assertTrue(diag.hasErrors(), "Expected parser error on invalid syntax");
}

void testParserRecoveryAndForRangeSafety() {
    // Missing semicolon must report E1001
    {
        std::string src = "fn main() {\n    let x = 10\n    println(x)\n}\n";
        DiagnosticEngine diag(src, "missing_semi.ipar");
        parseAndCheck(src, diag, true);
        assertTrue(hasDiagCode(diag, "E1001"), "Expected E1001 for missing semicolon");
    }
    // Non-range in for loop must report E1004 and still construct a non-null RangeExpr
    {
        std::string src = "fn main() { for i in 10 { println(i); } }";
        DiagnosticEngine diag(src, "bad_for.ipar");
        Lexer lexer(src, "bad_for.ipar", diag);
        Parser parser(lexer.tokenizeAll(), diag);
        auto prog = parser.parseProgram();
        assertTrue(hasDiagCode(diag, "E1004"), "Expected E1004 for non-range for header");
        assertTrue(prog != nullptr && !prog->functions.empty(), "Expected program AST");
        auto* forStmt = dynamic_cast<ForStmt*>(prog->functions[0]->body->statements[0].get());
        assertTrue(forStmt != nullptr && forStmt->range != nullptr &&
                       forStmt->range->start != nullptr && forStmt->range->end != nullptr,
                   "ForStmt range must never be null");
    }
    // Deeply malformed syntax must terminate without infinite loop
    {
        std::string src = "fn foo( a b { let = ; return ) ] } 123";
        DiagnosticEngine diag(src, "malformed.ipar");
        parseAndCheck(src, diag, true);
        assertTrue(diag.hasErrors(), "Expected errors for malformed input");
    }
}

void testSemanticDiagnostics() {
    {
        std::ifstream f("tests/semantic/err_undefined_var.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_undefined_var.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E0012"), "Expected E0012 for undefined var");
    }
    {
        std::ifstream f("tests/semantic/err_type_mismatch.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_type_mismatch.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2014"), "Expected E2014 for type mismatch");
    }
    {
        std::ifstream f("tests/semantic/err_const_assign.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_const_assign.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2010"), "Expected E2010 for const reassignment");
    }
    {
        std::ifstream f("tests/semantic/err_return_mismatch.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_return_mismatch.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2021"), "Expected E2021 for return type mismatch");
    }
    {
        std::ifstream f("tests/semantic/err_global_const_assign.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_global_const_assign.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2010"), "Expected E2010 for global const reassignment");
    }
    {
        std::ifstream f("tests/semantic/err_string_sub.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_string_sub.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2002"), "Expected E2002 for invalid string subtraction");
    }
    {
        std::ifstream f("tests/semantic/err_missing_return.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_missing_return.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2022"), "Expected E2022 for missing return path");
    }
    {
        std::ifstream f("tests/semantic/err_exit_type.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_exit_type.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2009"), "Expected E2009 for invalid ipar_exit argument type");
    }
    {
        std::ifstream f("tests/semantic/err_logical_non_bool.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_logical_non_bool.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2005"), "Expected E2005 for logical op on non-bool");
    }
    // Non-TTY stringstream output in Auto mode must omit ANSI escape sequences
    {
        std::string src = "fn main() {\n    let a: int = \"hello\";\n}\n";
        DiagnosticEngine diag(src, "color_auto.ipar");
        parseAndCheck(src, diag, true);
        std::ostringstream oss;
        diag.printAll(oss);
        assertTrue(oss.str().find("\033[") == std::string::npos, "Non-TTY Auto mode must disable ANSI colors");
        assertContains(oss.str(), "^^^^^^^", "Expected 7-caret span on \"hello\"");
    }
    {
        std::ifstream f("tests/semantic/err_break_outside_loop.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_break_outside_loop.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2024"), "Expected E2024 for break outside loop");
    }
    {
        std::ifstream f("tests/semantic/err_continue_outside_loop.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_continue_outside_loop.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2025"), "Expected E2025 for continue outside loop");
    }
    {
        std::ifstream f("tests/semantic/err_compound_const.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_compound_const.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2010"), "Expected E2010 for const compound assignment");
    }
    {
        std::ifstream f("tests/semantic/err_inc_non_numeric.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_inc_non_numeric.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2002"), "Expected E2002 for increment on bool");
    }
    {
        std::ifstream f("tests/semantic/err_array_type_mismatch.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_array_type_mismatch.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2027"), "Expected E2027 for mixed array element types");
    }
    {
        std::ifstream f("tests/semantic/err_array_index_type.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_array_index_type.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2029"), "Expected E2029 for non-int array index");
    }
    {
        std::ifstream f("tests/semantic/err_array_push_fixed.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_array_push_fixed.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2028"), "Expected E2028 for push on fixed-size array");
    }
    {
        std::ifstream f("tests/semantic/err_struct_unknown_field.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_struct_unknown_field.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2035"), "Expected E2035 for unknown struct field");
    }
    {
        std::ifstream f("tests/semantic/err_struct_missing_field.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_struct_missing_field.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2033"), "Expected E2033 for missing struct field");
    }
    {
        std::ifstream f("tests/semantic/err_unknown_type.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_unknown_type.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2032"), "Expected E2032 for unknown type");
    }
    {
        std::ifstream f("tests/semantic/err_string_index_assign.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_string_index_assign.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2028"), "Expected E2028 for immutable string index assign");
    }
    {
        std::ifstream f("tests/semantic/err_substring_args.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_substring_args.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2009"), "Expected E2009 for invalid substring arg types");
    }
    {
        std::ifstream f("tests/semantic/err_panic_arg.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_panic_arg.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2009"), "Expected E2009 for invalid panic argument type");
    }
    {
        std::ifstream f("tests/semantic/err_file_io_args.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "err_file_io_args.ipar");
        parseAndCheck(ss.str(), diag, true);
        assertTrue(hasDiagCode(diag, "E2009"), "Expected E2009 for invalid write_file arg type");
    }
}

void testLLVMIRGenerationUnit() {
    std::string src = R"(
        fn add(a: int, b: int) -> int {
            return a + b;
        }
        fn main() {
            let f = 1.5 + 2.5;
            Show("Hello, World!");
            Show(add(10, 20));
            Show(f);
        }
    )";
    DiagnosticEngine diag(src, "llvm_unit.ipar");
    auto prog = parseAndCheck(src, diag);
    IRGenerator irGen(diag);
    auto mod = irGen.generate(*prog);
    assertTrue(mod != nullptr && !diag.hasErrors(), "IR generation failed");

    LLVMIRCodeGen llvmGen(*mod);
    std::string ll = llvmGen.generate();
    assertContains(ll, "define i64 @add(i64 %param_a, i64 %param_b)", "LLVMIR add signature");
    assertContains(ll, "define i32 @main()", "LLVMIR main signature");
    assertContains(ll, "fadd double", "LLVMIR float add");
    assertContains(ll, "call void @println_string(ptr", "LLVMIR Show string call");
    assertContains(ll, "call void @println_float(double", "LLVMIR Show float call");
}

void testCLIMetaCommands() {
    auto ver = runShell("./bin/iparc --version");
    assertTrue(ver.exitCode == 0, "iparc --version failed");
    assertContains(ver.output, "iparc version", "version output");

    auto help = runShell("./bin/iparc --help");
    assertTrue(help.exitCode == 0, "iparc --help failed");
    assertContains(help.output, "emit-llvm", "help output mentions emit-llvm");
    assertContains(help.output, "doctor", "help output mentions doctor");
    assertContains(help.output, "experimental, integer-only", "help output marks ARM64 experimental integer-only");
    assertContains(help.output, "-O1, -O2", "help output mentions -O1/-O2 flags");

    auto doc = runShell("./bin/iparc doctor");
    assertTrue(doc.exitCode == 0, "iparc doctor failed:\n" + doc.output);
    assertContains(doc.output, "[OK]   clang:", "doctor confirms clang");
    assertContains(doc.output, "[OK]   runtime:", "doctor confirms runtime");

    auto badFlag = runShell("./bin/iparc build --not-a-real-flag examples/hello.ipar");
    assertTrue(badFlag.exitCode != 0, "Expected non-zero exit for unknown flag");
    assertContains(badFlag.output, "Unknown option", "unknown flag diagnostic");

    auto badBackend = runShell("./bin/iparc build --backend=wasm examples/hello.ipar");
    assertTrue(badBackend.exitCode != 0, "Expected non-zero exit for unknown backend");
    assertContains(badBackend.output, "Unknown backend", "unknown backend diagnostic");

    auto noColor = runShell("./bin/iparc check --color=never tests/semantic/err_type_mismatch.ipar");
    assertTrue(noColor.exitCode != 0, "Expected non-zero exit for type mismatch");
    assertContains(noColor.output, "^^^^^^^", "accurate 7-caret highlight for \"hello\"");
    assertTrue(noColor.output.find("\033[") == std::string::npos,
               "Expected no ANSI escape codes when --color=never is passed");

    auto cycRes = runShell("./bin/iparc check --color=never tests/semantic/err_import_cycle.ipar");
    assertTrue(cycRes.exitCode != 0, "Expected non-zero exit for circular import");
    assertContains(cycRes.output, "E1008", "circular import diagnostic E1008");

    auto missRes = runShell("./bin/iparc check --color=never tests/semantic/err_import_missing.ipar");
    assertTrue(missRes.exitCode != 0, "Expected non-zero exit for missing import");
    assertContains(missRes.output, "E1009", "missing import diagnostic E1009");
}

void testBuildAndRunShowHello() {
    fs::path tmpSrc = fs::temp_directory_path() / ("ipar_show_" + std::to_string(ipar_test_pid()) + ".ipar");
    fs::path tmpBin = fs::temp_directory_path() / ("ipar_show_bin_" + std::to_string(ipar_test_pid()));

    {
        std::ofstream out(tmpSrc);
        out << "fn main() {\n    Show(\"Hello, World!\");\n}\n";
    }

    auto buildRes = runShell("./bin/iparc build \"" + tmpSrc.string() + "\" -o \"" + tmpBin.string() + "\"");
    assertTrue(buildRes.exitCode == 0, "Build failed:\n" + buildRes.output);
    assertTrue(fs::exists(tmpBin), "Expected compiled native binary to exist");

    auto execRes = runShell("\"" + tmpBin.string() + "\"");
    std::error_code ec;
    fs::remove(tmpSrc, ec);
    fs::remove(tmpBin, ec);

    assertTrue(execRes.exitCode == 0, "Executed binary exited non-zero");
    assertTrue(execRes.output == "Hello, World!\n", "Expected 'Hello, World!\\n', got: " + execRes.output);
}

void testExecvpHandlesSpacesAndMetacharacters() {
    fs::path tmpDir = fs::temp_directory_path() / ("ipar space dir " + std::to_string(ipar_test_pid()));
    fs::create_directories(tmpDir);
    fs::path sentinel = fs::current_path() / ("ipar_injected_" + std::to_string(ipar_test_pid()));
    fs::path tmpSrc = tmpDir / ("hello $(touch " + sentinel.filename().string() + ").ipar");
    fs::path tmpBin = tmpDir / "out bin $test";

    {
        std::ofstream out(tmpSrc);
        assertTrue(out.is_open(), "Failed to create test source file");
        out << "fn main() {\n    println(\"safe execvp\");\n}\n";
    }

    auto buildRes = runShell("./bin/iparc build '" + tmpSrc.string() + "' -o '" + tmpBin.string() + "'");
    assertTrue(buildRes.exitCode == 0, "Build with spaces/metacharacters failed:\n" + buildRes.output);
    assertTrue(fs::exists(tmpBin), "Expected output binary with spaces/metacharacters to exist");
    assertTrue(!fs::exists(sentinel), "Shell injection sentinel must not exist");

    auto execRes = runShell("'" + tmpBin.string() + "'");
    std::error_code ec;
    fs::remove_all(tmpDir, ec);
    fs::remove(sentinel, ec);
    assertTrue(execRes.exitCode == 0 && execRes.output == "safe execvp\n",
               "Unexpected execution output: " + execRes.output);
}

void testHeapAllocatedInputPreservesMultipleLines() {
    fs::path tmpBin = fs::temp_directory_path() / ("ipar_input_bin_" + std::to_string(ipar_test_pid()));
    std::vector<std::string> backends = {"llvm"};
#if defined(__APPLE__) && (defined(__aarch64__) || defined(__arm64__))
    backends.push_back("arm64");
#endif
    for (const auto& backend : backends) {
        auto buildRes = runShell("./bin/iparc build --backend=" + backend +
                                 " tests/integration/test_input.ipar -o \"" + tmpBin.string() + "\"");
        assertTrue(buildRes.exitCode == 0, "Build failed for test_input.ipar (" + backend + "):\n" + buildRes.output);

        auto execRes = runShell("printf 'alice\\nbob\\n' | \"" + tmpBin.string() + "\"");
        std::error_code ec;
        fs::remove(tmpBin, ec);
        assertTrue(execRes.exitCode == 0, "Execution failed for test_input.ipar (" + backend + ")");
        assertTrue(execRes.output == "alice\nbob\nalice:bob\n",
                   "Expected independent heap input strings (" + backend + "), got:\n" + execRes.output);
    }
}

void testIntegrationProgramsBothBackends() {
    struct Case {
        std::string file;
        std::string expected;
    };
    std::vector<Case> cases = {
        {"tests/integration/test_hello.ipar", "Hello, IPAR!"},
        {"tests/integration/test_math.ipar", "42\n25\n4\n"},
        {"tests/integration/test_condition.ipar", "Greater\nEqual\nSmaller\n"},
        {"tests/integration/test_loops.ipar", "15\n10 9 8 \n"},
        {"tests/integration/test_globals.ipar", "100\n5\n17\n107\n"},
        {"tests/integration/test_strings.ipar", "hello world\ntrue\ntrue\nfalse\n"},
        {"tests/integration/test_return_paths.ipar", "10\n20\n"},
        {"tests/integration/test_exit.ipar", "before exit\n"},
        {"tests/integration/test_loop_alloca.ipar", "499500\n"},
        {"tests/integration/test_short_circuit.ipar", "false\ntrue\n0\ntrue\nfalse\n2\n"},
        {"tests/integration/test_break_continue.ipar", "16\n12\n6\n"},
        {"tests/integration/test_compound_ops.ipar", "15\n12\n48\n8\n3\n3\n4\n5\n5\n3\nhi!\n"},
        {"tests/integration/test_arrays.ipar", "3\n20\n4\n105\n15\n3\n0\nhello ipar!\n"},
        {"tests/integration/test_structs.ipar", "3\n4\n15\n3\n15\nbox\n3\n"},
        {"tests/integration/test_strings_ext.ipar", "12\nH\ntrue\nIPAR\n42!\ntrue\n1240\ntrue\ntrue\ntrue\ntrue\n"},
        {"tests/integration/test_panic.ipar", "assert passed\n"},
        {"tests/integration/test_imports.ipar", "6\n8\n20\n"}
    };

    std::vector<std::string> backends = {"llvm"};
#if defined(__APPLE__) && (defined(__aarch64__) || defined(__arm64__))
    backends.push_back("arm64");
#endif

    for (const auto& backend : backends) {
        for (const auto& tc : cases) {
            auto res = runShell("./bin/iparc run --backend=" + backend + " \"" + tc.file + "\"");
            assertTrue(res.exitCode == 0, "Failed running " + tc.file + " on " + backend + ":\n" + res.output);
            assertTrue(res.output == tc.expected,
                       "Output mismatch for " + tc.file + " (" + backend + "): expected '" +
                       tc.expected + "', got '" + res.output + "'");
        }
    }
}

void testAllocaHoistedToEntry() {
    std::string src = R"(
        fn main() {
            let sum = 0;
            for i in 0..10 {
                let tmp = i * 2;
                sum = sum + tmp;
            }
            Show(sum);
        }
    )";
    DiagnosticEngine diag(src, "alloca_hoist.ipar");
    auto prog = parseAndCheck(src, diag);
    IRGenerator irGen(diag);
    auto mod = irGen.generate(*prog);
    assertTrue(mod != nullptr && !diag.hasErrors(), "IR generation failed");
    assertTrue(!mod->functions.empty() && !mod->functions[0]->blocks.empty(), "Expected entry block");

    const auto& blocks = mod->functions[0]->blocks;
    for (size_t bi = 1; bi < blocks.size(); ++bi) {
        for (const auto& inst : blocks[bi]->instructions) {
            assertTrue(inst->opcode != IROpcode::Alloca, "Found non-hoisted alloca outside entry block");
        }
    }
}

void testLLVMFloatAndRecursionExecution() {
    fs::path tmpSrc = fs::temp_directory_path() / ("ipar_adv_" + std::to_string(ipar_test_pid()) + ".ipar");
    {
        std::ofstream out(tmpSrc);
        out << R"(
fn fact(n: int) -> int {
    if n <= 1 {
        return 1;
    }
    return n * fact(n - 1);
}

fn main() {
    let pi = 3.5;
    let two = 2.0;
    let prod = pi * two;
    Show(fact(6));
    Show(prod);
    Show(prod > 6.5);
}
)";
    }

    auto res = runShell("./bin/iparc run --backend=llvm \"" + tmpSrc.string() + "\"");
    std::error_code ec;
    fs::remove(tmpSrc, ec);

    assertTrue(res.exitCode == 0, "Float+recursion execution failed:\n" + res.output);
    assertTrue(res.output == "720\n7\ntrue\n", "Expected '720\\n7\\ntrue\\n', got:\n" + res.output);
}

void testArrayBoundsCheckAndFloatArrays() {
    // Bounds check must panic and exit non-zero
    fs::path tmpSrc = fs::temp_directory_path() / ("ipar_oob_" + std::to_string(ipar_test_pid()) + ".ipar");
    {
        std::ofstream out(tmpSrc);
        out << "fn main() {\n    let a = [1, 2];\n    println(a[5]);\n}\n";
    }
    auto oobRes = runShell("./bin/iparc run \"" + tmpSrc.string() + "\"");
    std::error_code ec;
    fs::remove(tmpSrc, ec);
    assertTrue(oobRes.exitCode != 0, "Expected out-of-bounds access to abort non-zero");
    assertContains(oobRes.output, "out of bounds", "bounds check panic message");

    // Float arrays on LLVM backend
    fs::path tmpFloat = fs::temp_directory_path() / ("ipar_farr_" + std::to_string(ipar_test_pid()) + ".ipar");
    {
        std::ofstream out(tmpFloat);
        out << "fn main() {\n    let fs = [1.5, 2.5];\n    push(fs, 3.5);\n    fs[0] = 0.5;\n    println(fs[0] + fs[1] + fs[2]);\n}\n";
    }
    auto fRes = runShell("./bin/iparc run --backend=llvm \"" + tmpFloat.string() + "\"");
    fs::remove(tmpFloat, ec);
    assertTrue(fRes.exitCode == 0 && fRes.output == "6.5\n", "Expected '6.5\\n', got: " + fRes.output);
}

void testPanicAndAssertRuntime() {
    fs::path tmpSrc = fs::temp_directory_path() / ("ipar_panic_" + std::to_string(ipar_test_pid()) + ".ipar");
    {
        std::ofstream out(tmpSrc);
        out << "fn main() {\n    panic(\"something went wrong\", 7);\n}\n";
    }
    auto res = runShell("./bin/iparc run \"" + tmpSrc.string() + "\"");
    std::error_code ec;
    fs::remove(tmpSrc, ec);
    assertTrue(res.exitCode == 7, "Expected panic exit code 7, got " + std::to_string(res.exitCode));
    assertContains(res.output, "ipar panic: something went wrong", "panic stderr message");
}

void testStdlibFloatMathLLVM() {
    fs::path tmpSrc = fs::temp_directory_path() / ("ipar_sqrt_" + std::to_string(ipar_test_pid()) + ".ipar");
    {
        std::ofstream out(tmpSrc);
        out << "import \"stdlib/math.ipar\";\n"
            << "fn main() {\n"
            << "    println(fabs(-3.5));\n"
            << "    println(sqrt(25.0));\n"
            << "    println(fmin(2.5, 1.5));\n"
            << "    println(fmax(2.5, 1.5));\n"
            << "}\n";
    }
    auto res = runShell("./bin/iparc run --backend=llvm \"" + tmpSrc.string() + "\"");
    std::error_code ec;
    fs::remove(tmpSrc, ec);
    assertTrue(res.exitCode == 0 && res.output == "3.5\n5\n1.5\n2.5\n",
               "Expected '3.5\\n5\\n1.5\\n2.5\\n', got: " + res.output);

    auto stdRes = runShell("./bin/iparc run --backend=llvm tests/integration/test_stdlib.ipar");
    assertTrue(stdRes.exitCode == 0 &&
                   stdRes.output == "15\n4\n9\n1024\ntrue\ntrue\ntrue\n2\nababab\n16\n1\n9\ntrue\n2\ntrue\ntrue\nfile io ok\n",
               "test_stdlib.ipar failed on llvm:\n" + stdRes.output);
}

void testBackendOptFlagsAndARM64Guards() {
    fs::path tmpBin = fs::temp_directory_path() / ("ipar_opt_bin_" + std::to_string(ipar_test_pid()));
    auto opt1 = runShell("./bin/iparc build -O1 --verbose examples/math.ipar -o \"" + tmpBin.string() + "\"");
    assertTrue(opt1.exitCode == 0, "-O1 build failed:\n" + opt1.output);
    assertContains(opt1.output, "-O1", "verbose build should pass -O1 to clang");
    std::error_code ec;
    fs::remove(tmpBin, ec);

    auto opt2 = runShell("./bin/iparc run -O2 examples/add.ipar");
    assertTrue(opt2.exitCode == 0 && opt2.output == "30", "-O2 run failed");

    // Host target triple emitted by emit-llvm matches detectHostTarget()
    auto llRes = runShell("./bin/iparc emit-llvm examples/hello.ipar");
    assertTrue(llRes.exitCode == 0, "emit-llvm failed");
    assertContains(llRes.output, "target triple = \"" + Driver::detectHostTarget() + "\"",
                   "emit-llvm uses host target triple");

    // Experimental ARM64 backend rejects float with clear diagnostic
    fs::path tmpFloat = fs::temp_directory_path() / ("ipar_arm64_float_" + std::to_string(ipar_test_pid()) + ".ipar");
    {
        std::ofstream out(tmpFloat);
        out << "fn main() {\n    let x = 1.5;\n    println(x);\n}\n";
    }
    auto armRes = runShell("./bin/iparc build --backend=arm64 \"" + tmpFloat.string() + "\"");
    fs::remove(tmpFloat, ec);
    assertTrue(armRes.exitCode != 0, "Expected ARM64 backend to reject float cleanly");
    assertContains(armRes.output, "integer-only", "ARM64 float error message");
}

void testReplExecution() {
    auto res = runShell("printf 'fn double(x: int) -> int { return x * 2; }\\nlet a = 21;\\ndouble(a)\\n:quit\\n' | ./bin/iparc repl");
    assertTrue(res.exitCode == 0, "iparc repl failed:\n" + res.output);
    assertContains(res.output, "42\n", "REPL expression evaluation output");
}

void testFormatterCLI() {
    fs::path tmpSrc = fs::temp_directory_path() / ("ipar_fmt_" + std::to_string(ipar_test_pid()) + ".ipar");
    {
        std::ofstream out(tmpSrc);
        out << "fn add(a: int,b: int)->int{\nlet s=a + b;\nif s > 0{\nreturn s;\n}else{\nreturn 0;\n}\n}\n";
    }
    auto res = runShell("./bin/iparc fmt \"" + tmpSrc.string() + "\"");
    std::error_code ec;
    fs::remove(tmpSrc, ec);
    assertTrue(res.exitCode == 0, "iparc fmt failed:\n" + res.output);
    std::string expected =
        "fn add(a: int, b: int) -> int {\n"
        "    let s=a + b;\n"
        "    if s > 0 {\n"
        "        return s;\n"
        "    } else {\n"
        "        return 0;\n"
        "    }\n"
        "}\n";
    assertTrue(res.output == expected, "Unexpected fmt output:\n" + res.output);
}

void testLexerParserCodegenEdgeCases() {
    // Empty file must lex and parse cleanly with zero errors
    {
        std::ifstream f("tests/lexer/test_empty.ipar");
        std::stringstream ss;
        ss << f.rdbuf();
        DiagnosticEngine diag(ss.str(), "test_empty.ipar");
        auto prog = parseAndCheck(ss.str(), diag);
        assertTrue(prog != nullptr && prog->functions.empty() && !diag.hasErrors(),
                   "Empty file should parse cleanly");
    }

    // Chars, escapes, block comments, huge int64 literals
    {
        auto res = runShell("./bin/iparc run --backend=llvm tests/lexer/test_chars_escapes_comments.ipar");
        assertTrue(res.exitCode == 0, "Chars/escapes/comments test failed:\n" + res.output);
        assertTrue(res.output == "a\nesc:\t\"ok\"\\\ntrue\ntrue\ntrue\ntrue\n1000000000000\ntrue\n",
                   "Unexpected chars/escapes output:\n" + res.output);
    }

    // Unary minus, logical ops, nested loops, deep recursion
    {
        auto res = runShell("./bin/iparc run --backend=llvm tests/parser/test_unary_logical_precedence.ipar");
        assertTrue(res.exitCode == 0, "Unary/logical/nested test failed:\n" + res.output);
        assertTrue(res.output == "7\ntrue\ntrue\n30\n11325\n",
                   "Unexpected unary/logical output:\n" + res.output);
    }

    // Codegen edge cases + emit-ir, emit-llvm, emit-asm, emit-obj
    {
        auto res = runShell("./bin/iparc run --backend=llvm tests/codegen/test_codegen_edge_cases.ipar");
        assertTrue(res.exitCode == 0 && res.output == "7.5\n201\n",
                   "Unexpected codegen edge case output:\n" + res.output);

        fs::path tmpObj = fs::temp_directory_path() / ("ipar_edge_" + std::to_string(ipar_test_pid()) + ".o");
        auto objRes = runShell("./bin/iparc emit-obj tests/codegen/test_codegen_edge_cases.ipar -o \"" + tmpObj.string() + "\"");
        assertTrue(objRes.exitCode == 0 && fs::exists(tmpObj), "emit-obj failed");
        std::error_code ec;
        fs::remove(tmpObj, ec);
    }
}

void testAllDiagnosticCodesCovered() {
    auto expectCode = [&](const std::string& code, const std::string& src) {
        DiagnosticEngine diag(src, "diag_cov.ipar");
        parseAndCheck(src, diag, true);
        assertTrue(hasDiagCode(diag, code), "Expected diagnostic code " + code + " for:\n" + src);
    };

    // Lexer diagnostics (E0001-E0009, W0001)
    expectCode("E0001", "/* unclosed comment");
    expectCode("E0002", "fn main() { let x = 99999999999999999999999999; }");
    expectCode("E0003", "fn main() { let s = \"unclosed\n\"; }");
    expectCode("E0004", "fn main() { let s = \"\\");
    expectCode("E0005", "fn main() { let c = ''; }");
    expectCode("E0006", "fn main() { let c = 'ab'; }");
    expectCode("E0007", "fn main() { let x = true & false; }");
    expectCode("E0008", "fn main() { let x = true | false; }");
    expectCode("E0009", "fn main() { let x = @; }");
    expectCode("W0001", "fn main() { let s = \"\\q\"; }");

    // Parser diagnostics (E1001-E1007; E1008-E1009 tested in CLI)
    expectCode("E1001", "fn main() { let x = 1 }");
    expectCode("E1002", "fn f(a: 123) {}");
    expectCode("E1003", "fn main() { const C: int; }");
    expectCode("E1004", "fn main() { for i in 42 {} }");
    expectCode("E1005", "return 1;");
    expectCode("E1006", "fn main() { 1 = 2; }");
    expectCode("E1007", "fn main() { let x = ); }");

    // Semantic diagnostics (E0012-E0013, E2001-E2035)
    expectCode("E0012", "fn main() { println(no_such_var); }");
    expectCode("E0013", "fn main() { let x = 10 + \"a\"; }");
    expectCode("E2001", "fn foo() {} fn foo() {}");
    expectCode("E2002", "fn main() { let x = \"a\" * \"b\"; }");
    expectCode("E2003", "fn main() { let x = 1 == \"1\"; }");
    expectCode("E2004", "fn main() { let x = true < false; }");
    expectCode("E2005", "fn main() { let x = 1 && 2; }");
    expectCode("E2006", "fn main() { let x = -\"hi\"; }");
    expectCode("E2007", "fn main() { let x = !1; }");
    expectCode("E2008", "fn main() { missing_fn(); }");
    expectCode("E2009", "fn f(a: int) {} fn main() { f(\"bad\"); }");
    expectCode("E2010", "fn main() { const X = 1; X = 2; }");
    expectCode("E2011", "fn main() { let x = 1; x = \"bad\"; }");
    expectCode("E2012", "fn main() { for i in \"a\"..5 {} }");
    expectCode("E2013", "fn main() { for i in 0..\"b\" {} }");
    expectCode("E2014", "fn main() { let x: int = true; }");
    expectCode("E2015", "fn main() { let x; }");
    expectCode("E2016", "fn main() { let x = 1; let x = 2; }");
    expectCode("E2017", "fn main() { if 1 {} }");
    expectCode("E2018", "fn main() { while 1 {} }");
    {
        // E2019: return outside function (defensive unit check)
        DiagnosticEngine diag("return 1;", "ret_out.ipar");
        SemanticAnalyzer sema(diag);
        ReturnStmt rs(nullptr, {"ret_out.ipar", 1, 1, 0});
        rs.accept(sema);
        assertTrue(hasDiagCode(diag, "E2019"), "Expected E2019 for return outside function");
    }
    expectCode("E2020", "fn main() { return 1; }");
    expectCode("E2021", "fn f() -> int { return \"no\"; }");
    expectCode("E2022", "fn f() -> int { let a = 1; }");
    expectCode("E2023", "fn f(a: int, a: int) {}");
    expectCode("E2024", "fn main() { break; }");
    expectCode("E2025", "fn main() { continue; }");
    expectCode("E2026", "fn main() { let a = []; }");
    expectCode("E2027", "fn main() { let a = [1, \"x\"]; }");
    expectCode("E2028", "fn main() { let x = 5; println(x[0]); }");
    expectCode("E2029", "fn main() { let a = [1]; println(a[true]); }");
    expectCode("E2030", "struct S { a: int } struct S { b: int }");
    expectCode("E2031", "struct S { a: int, a: int }");
    expectCode("E2032", "fn main() { let x: NoSuch = 1; }");
    expectCode("E2033", "struct S { a: int, b: int } fn main() { let s = S { a: 1 }; }");
    expectCode("E2034", "fn main() { let x = 1; println(x.a); }");
    expectCode("E2035", "struct S { a: int } fn main() { let s = S { a: 1 }; println(s.z); }");
}

void testFuzzRandomGarbageNeverCrashes() {
    uint64_t rng = 0x9e3779b97f4a7c15ULL;
    auto nextRand = [&]() -> uint64_t {
        rng ^= rng << 13;
        rng ^= rng >> 7;
        rng ^= rng << 17;
        return rng;
    };

    const std::vector<std::string> fragments = {
        "fn", "struct", "import", "let", "const", "if", "else", "while", "for", "in",
        "return", "break", "continue", "true", "false", "int", "float", "bool", "string",
        "(", ")", "{", "}", "[", "]", ":", ";", ",", ".", "..", "->", "+", "-", "*", "/",
        "%", "=", "==", "!=", "<=", ">=", "&&", "||", "!", "++", "--", "+=", "\"abc\"",
        "'x'", "123", "3.14", "foo", "// c\n", "/* b */", "\xFF", "\x00", "\n", " "
    };

    for (int iter = 0; iter < 250; ++iter) {
        std::string fuzzSrc;
        int count = 5 + static_cast<int>(nextRand() % 45);
        for (int j = 0; j < count; ++j) {
            if ((nextRand() % 10) == 0) {
                fuzzSrc.push_back(static_cast<char>(nextRand() & 0xFF));
            } else {
                fuzzSrc += fragments[nextRand() % fragments.size()];
                fuzzSrc.push_back(' ');
            }
        }

        DiagnosticEngine diag(fuzzSrc, "fuzz.ipar");
        diag.setColorMode(ColorMode::Never);
        Lexer lexer(fuzzSrc, "fuzz.ipar", diag);
        auto tokens = lexer.tokenizeAll();
        if (!diag.hasErrors()) {
            Parser parser(std::move(tokens), diag);
            auto prog = parser.parseProgram();
            if (prog && !diag.hasErrors()) {
                SemanticAnalyzer sema(diag);
                if (sema.analyze(*prog) && !diag.hasErrors()) {
                    IRGenerator irGen(diag);
                    auto mod = irGen.generate(*prog);
                    if (mod) {
                        LLVMIRCodeGen llGen(*mod);
                        volatile size_t sz = llGen.generate().size();
                        (void)sz;
                    }
                }
            }
        }
        std::ostringstream sink;
        diag.printAll(sink);
    }
}

} // namespace

int main() {
    struct TestEntry {
        std::string name;
        std::function<void()> fn;
    };

    std::vector<TestEntry> tests = {
        {"Lexer: tokens & source locations", testLexerTokensAndLocations},
        {"Lexer: invalid string diagnostic", testLexerInvalidStringDiagnostic},
        {"Lexer: non-ASCII byte safety", testLexerNonAsciiBytesSafe},
        {"Parser/AST: operator precedence", testParserAndASTPrecedence},
        {"Parser: invalid syntax error", testInvalidSyntaxReportsError},
        {"Parser: recovery, ForStmt range & semicolons", testParserRecoveryAndForRangeSafety},
        {"Semantic: error codes (E0012/E2010/E2014/E2021)", testSemanticDiagnostics},
        {"LLVM IR: module & float/string emission", testLLVMIRGenerationUnit},
        {"IR: alloca instructions hoisted to entry block", testAllocaHoistedToEntry},
        {"CLI: --version, --help, doctor", testCLIMetaCommands},
        {"E2E: build & run Show(\"Hello, World!\")", testBuildAndRunShowHello},
        {"E2E: execvp safety with spaces & metacharacters", testExecvpHandlesSpacesAndMetacharacters},
        {"E2E: heap-allocated input() across multiple calls", testHeapAllocatedInputPreservesMultipleLines},
        {"E2E: integration suite (llvm & arm64 backends)", testIntegrationProgramsBothBackends},
        {"E2E: LLVM float arithmetic & recursion", testLLVMFloatAndRecursionExecution},
        {"E2E: array bounds check & float arrays", testArrayBoundsCheckAndFloatArrays},
        {"E2E: panic() and assert() error handling", testPanicAndAssertRuntime},
        {"E2E: stdlib float math (sqrt, fabs, fmin, fmax)", testStdlibFloatMathLLVM},
        {"E2E: backend -O1/-O2 flags, host triple & ARM64 guard", testBackendOptFlagsAndARM64Guards},
        {"E2E: interactive REPL evaluation", testReplExecution},
        {"E2E: iparc fmt source formatter", testFormatterCLI},
        {"E2E: lexer, parser & codegen edge cases", testLexerParserCodegenEdgeCases},
        {"Diagnostics: full E0001-E2035 & W0001 coverage", testAllDiagnosticCodesCovered},
        {"Fuzz: 250 random garbage inputs never crash", testFuzzRandomGarbageNeverCrashes}
    };

    int passed = 0;
    int failed = 0;

    std::cout << "\n\033[1mRunning IPAR Native C++ Compiler Test Suite\033[0m\n\n";
    for (const auto& t : tests) {
        std::cout << "  Testing " << t.name << " ... " << std::flush;
        try {
            t.fn();
            std::cout << "\033[1;32m[PASS]\033[0m\n";
            passed++;
        } catch (const std::exception& ex) {
            std::cout << "\033[1;31m[FAIL]\033[0m\n    " << ex.what() << "\n";
            failed++;
        }
    }

    std::cout << "\n--------------------------------------------------\n"
              << "Total: " << (passed + failed)
              << " | \033[1;32mPassed: " << passed << "\033[0m"
              << " | \033[1;31mFailed: " << failed << "\033[0m\n"
              << "--------------------------------------------------\n\n";

    return failed == 0 ? 0 : 1;
}


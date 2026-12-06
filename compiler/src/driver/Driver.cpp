#include "ipar/driver/Driver.h"
#include "ipar/driver/Formatter.h"
#include "ipar/driver/Process.h"
#include "ipar/diagnostics/Diagnostic.h"
#include "ipar/lexer/Lexer.h"
#include "ipar/parser/Parser.h"
#include "ipar/semantic/SemanticAnalyzer.h"
#include "ipar/ir/IRGenerator.h"
#include "ipar/codegen/llvm/LLVMIRCodeGen.h"
#include "ipar/codegen/arm64/ARM64CodeGen.h"
#include "ipar/codegen/arm64/ARM64AsmEmitter.h"
#include "ipar/object/AssemblerDriver.h"
#include "ipar/linker/Linker.h"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_set>

#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

#if defined(_WIN32)
#include <process.h>
#include <windows.h>
#define ipar_getpid _getpid
#else
#include <sys/wait.h>
#include <unistd.h>
#define ipar_getpid getpid
#endif

namespace fs = std::filesystem;

namespace ipar {

namespace {

bool checkToolVersion(const std::vector<std::string>& args, std::string& firstLine) {
    ProcessResult res = runProcessCapture(args);
    if (!res.launched || res.exitCode != 0 || res.output.empty()) {
        return false;
    }

    auto nl = res.output.find('\n');
    firstLine = (nl == std::string::npos) ? res.output : res.output.substr(0, nl);
    while (!firstLine.empty() && (firstLine.back() == '\r' || firstLine.back() == '\n')) {
        firstLine.pop_back();
    }
    return true;
}

std::string executableExtension() {
#if defined(_WIN32)
    return ".exe";
#else
    return "";
#endif
}

fs::path findStdlibDir() {
    std::vector<fs::path> candidates;
#if defined(__APPLE__)
    char exeBuf[1024];
    uint32_t bufSize = sizeof(exeBuf);
    if (_NSGetExecutablePath(exeBuf, &bufSize) == 0) {
        fs::path exeDir = fs::path(exeBuf).parent_path();
        candidates.push_back(exeDir / "../stdlib");
        candidates.push_back(exeDir / "../share/ipar/stdlib");
    }
#elif !defined(_WIN32)
    std::error_code ec;
    fs::path exeSelf = fs::read_symlink("/proc/self/exe", ec);
    if (!ec) {
        fs::path exeDir = exeSelf.parent_path();
        candidates.push_back(exeDir / "../stdlib");
        candidates.push_back(exeDir / "../share/ipar/stdlib");
    }
#endif
    const char* home = std::getenv("HOME");
    if (home) {
        candidates.push_back(fs::path(home) / ".local/share/ipar/stdlib");
    }
    candidates.push_back("stdlib");
    for (const auto& c : candidates) {
        std::error_code ec;
        if (fs::exists(c, ec) && fs::is_directory(c, ec)) {
            return c;
        }
    }
    return {};
}

bool resolveImportFile(const fs::path& importerPath, const std::string& importStr, fs::path& resolved) {
    std::error_code ec;
    fs::path impPath(importStr);
    std::vector<fs::path> candidates;
    if (impPath.is_absolute()) {
        candidates.push_back(impPath);
    } else {
        if (!importerPath.empty()) {
            candidates.push_back(importerPath.parent_path() / impPath);
        }
        candidates.push_back(impPath);
        fs::path stdlibDir = findStdlibDir();
        if (!stdlibDir.empty()) {
            if (importStr.rfind("stdlib/", 0) == 0) {
                candidates.push_back(stdlibDir / importStr.substr(7));
            } else {
                candidates.push_back(stdlibDir / impPath);
            }
        }
    }
    for (const auto& c : candidates) {
        if (fs::exists(c, ec) && fs::is_regular_file(c, ec)) {
            resolved = c;
            return true;
        }
    }
    return false;
}

bool loadModuleRecursive(const fs::path& filePath,
                         bool isRoot,
                         Program& merged,
                         DiagnosticEngine& rootDiag,
                         ColorMode colorMode,
                         std::unordered_set<std::string>& visiting,
                         std::unordered_set<std::string>& visited) {
    std::error_code ec;
    fs::path canonPath = fs::weakly_canonical(filePath, ec);
    std::string canon = ec ? filePath.lexically_normal().string() : canonPath.string();

    if (visited.count(canon)) {
        return true;
    }

    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string source = buffer.str();
    file.close();

    std::string displayPath = filePath.string();
    rootDiag.registerSourceFile(displayPath, source);
    if (isRoot) {
        rootDiag.setSource(source, displayPath);
    }

    DiagnosticEngine localDiag(source, displayPath);
    localDiag.setColorMode(colorMode);

    Lexer lexer(source, displayPath, localDiag);
    auto tokens = lexer.tokenizeAll();
    if (localDiag.hasErrors()) {
        localDiag.printAll();
        return false;
    }

    Parser parser(std::move(tokens), localDiag);
    auto subProg = parser.parseProgram();
    if (localDiag.hasErrors() || !subProg) {
        localDiag.printAll();
        return false;
    }

    visiting.insert(canon);

    for (const auto& imp : subProg->imports) {
        fs::path targetPath;
        if (!resolveImportFile(filePath, imp.path, targetPath)) {
            localDiag.error("E1009", "Could not find imported file '" + imp.path + "'",
                            imp.location, imp.path.size() + 2,
                            "check the relative path or stdlib/ directory");
            localDiag.printAll();
            visiting.erase(canon);
            return false;
        }

        fs::path targetCanonPath = fs::weakly_canonical(targetPath, ec);
        std::string targetCanon = ec ? targetPath.lexically_normal().string() : targetCanonPath.string();
        if (visiting.count(targetCanon)) {
            localDiag.error("E1008", "Circular import detected for '" + imp.path + "'",
                            imp.location, imp.path.size() + 2,
                            "remove the cyclic import dependency");
            localDiag.printAll();
            visiting.erase(canon);
            return false;
        }

        if (!loadModuleRecursive(targetPath, false, merged, rootDiag, colorMode, visiting, visited)) {
            visiting.erase(canon);
            return false;
        }
    }

    visiting.erase(canon);
    visited.insert(canon);

    for (auto& st : subProg->structs) {
        merged.structs.push_back(std::move(st));
    }
    for (auto& g : subProg->globals) {
        merged.globals.push_back(std::move(g));
    }
    for (auto& fn : subProg->functions) {
        merged.functions.push_back(std::move(fn));
    }
    return true;
}

} // namespace

std::string Driver::detectHostTarget() {
#if defined(__APPLE__)
  #if defined(__aarch64__) || defined(__arm64__)
    return "arm64-apple-darwin";
  #else
    return "x86_64-apple-darwin";
  #endif
#elif defined(_WIN32)
  #if defined(__aarch64__) || defined(_M_ARM64)
    return "aarch64-w64-mingw32";
  #else
    return "x86_64-w64-mingw32";
  #endif
#else
  #if defined(__aarch64__)
    return "aarch64-unknown-linux-gnu";
  #else
    return "x86_64-pc-linux-gnu";
  #endif
#endif
}

void Driver::printHelp() {
    std::cout << "\033[1mIPAR Programming Language Compiler (iparc)\033[0m\n\n"
              << "USAGE:\n"
              << "    iparc <COMMAND> [OPTIONS] <input.ipar>\n\n"
              << "COMMANDS:\n"
              << "    build <file>       Compile IPAR source to a native executable\n"
              << "    run <file>         Compile and immediately run the program\n"
              << "    check <file>       Perform lexing, parsing, and type checking\n"
              << "    emit-ir <file>     Output IPAR intermediate representation (IR)\n"
              << "    emit-llvm <file>   Output LLVM intermediate representation (.ll)\n"
              << "    emit-asm <file>    Output target ARM64 assembly\n"
              << "    emit-obj <file>    Output native relocatable object file (.o)\n"
              << "    fmt <file>         Format IPAR source code (use -w to write in-place)\n"
              << "    repl               Start interactive IPAR read-eval-print loop\n"
              << "    doctor             Inspect toolchain, LLVM/Clang, and runtime health\n"
              << "    version            Print compiler version\n"
              << "    help               Print this help message\n\n"
              << "OPTIONS:\n"
              << "    -o, --output <file>        Specify output file name\n"
              << "    --backend <llvm|arm64>     Select codegen backend (default: llvm;\n"
              << "                               arm64 is experimental, integer-only)\n"
              << "    --target <triple>          Target triple (default: " << detectHostTarget() << ")\n"
              << "    -O0, -O1, -O2, -O3         Set optimization level (default: -O2)\n"
              << "    --debug                    Include debug information (-O0 -g)\n"
              << "    --release                  Build in release mode (-O2, default)\n"
              << "    --color=<when>             Color diagnostics: auto, always, never\n"
              << "    --verbose                  Enable verbose compiler output\n"
              << "    -h, --help                 Show help information\n"
              << "    -v, --version              Show version information\n\n"
              << "EXAMPLES:\n"
              << "    iparc build hello.ipar -o hello\n"
              << "    iparc run hello.ipar\n"
              << "    iparc check main.ipar\n"
              << "    iparc emit-llvm main.ipar\n"
              << "    iparc doctor\n";
}

void Driver::printVersion() {
    std::cout << "iparc version 0.1.0-alpha (" << detectHostTarget() << ")\n"
              << "IPAR Native Systems Programming Language Compiler (LLVM default; ARM64 experimental, integer-only)\n";
}

std::string Driver::findRuntimeLib() {
    const char* envPath = std::getenv("IPAR_RUNTIME");
    if (envPath && fs::exists(envPath)) {
        return envPath;
    }

    std::vector<std::string> candidates;

#if defined(__APPLE__)
    char exeBuf[1024];
    uint32_t bufSize = sizeof(exeBuf);
    if (_NSGetExecutablePath(exeBuf, &bufSize) == 0) {
        fs::path exeDir = fs::path(exeBuf).parent_path();
        candidates.push_back((exeDir / "../lib/libipar_runtime.a").string());
        candidates.push_back((exeDir / "../lib/ipar/libipar_runtime.a").string());
        candidates.push_back((exeDir / "../runtime/libipar_runtime.a").string());
    }
#elif defined(_WIN32)
    char exeBuf[MAX_PATH];
    if (GetModuleFileNameA(nullptr, exeBuf, MAX_PATH) > 0) {
        fs::path exeDir = fs::path(exeBuf).parent_path();
        candidates.push_back((exeDir / "../lib/libipar_runtime.a").string());
        candidates.push_back((exeDir / "../runtime/libipar_runtime.a").string());
    }
#else
    std::error_code ec;
    fs::path exeSelf = fs::read_symlink("/proc/self/exe", ec);
    if (!ec) {
        fs::path exeDir = exeSelf.parent_path();
        candidates.push_back((exeDir / "../lib/libipar_runtime.a").string());
        candidates.push_back((exeDir / "../lib/ipar/libipar_runtime.a").string());
        candidates.push_back((exeDir / "../runtime/libipar_runtime.a").string());
    }
#endif

    const char* home = std::getenv("HOME");
    if (home) {
        candidates.push_back(std::string(home) + "/.local/lib/libipar_runtime.a");
        candidates.push_back(std::string(home) + "/.local/lib/ipar/libipar_runtime.a");
    }

    candidates.push_back("/usr/local/lib/libipar_runtime.a");
    candidates.push_back("/usr/local/lib/ipar/libipar_runtime.a");
    candidates.push_back("runtime/libipar_runtime.a");
    candidates.push_back("../runtime/libipar_runtime.a");

    for (const auto& path : candidates) {
        if (fs::exists(path)) {
            std::error_code ec;
            fs::path resolved = fs::canonical(path, ec);
            return ec ? path : resolved.string();
        }
    }

    return "runtime/libipar_runtime.a";
}

int Driver::runDoctor() {
    std::cout << "\033[1mIPAR Toolchain Doctor\033[0m\n";
    std::cout << "  Host target:      " << detectHostTarget() << "\n";

    bool healthy = true;
    std::string ver;

    if (checkToolVersion({"clang", "--version"}, ver)) {
        std::cout << "  [OK]   clang:     " << ver << "\n";
    } else {
        std::cout << "  [FAIL] clang:     not found in PATH (required for LLVM IR lowering & linking)\n";
        healthy = false;
    }

    if (checkToolVersion({"clang++", "--version"}, ver)) {
        std::cout << "  [OK]   clang++:   " << ver << "\n";
    } else {
        std::cout << "  [WARN] clang++:   not found in PATH\n";
    }

    std::string rtPath = findRuntimeLib();
    if (fs::exists(rtPath)) {
        std::cout << "  [OK]   runtime:   " << rtPath << "\n";
    } else {
        std::cout << "  [FAIL] runtime:   libipar_runtime.a not found (expected at " << rtPath << ")\n";
        healthy = false;
    }

    if (checkToolVersion({"cmake", "--version"}, ver)) {
        std::cout << "  [OK]   cmake:     " << ver << "\n";
    } else {
        std::cout << "  [INFO] cmake:     not installed (optional; Make build works)\n";
    }

    if (checkToolVersion({"llvm-config", "--version"}, ver)) {
        std::cout << "  [OK]   llvm-cfg:  " << ver << " (system LLVM C++ API available)\n";
    } else {
        std::cout << "  [INFO] llvm-cfg:  not installed (using Clang LLVM IR lowering)\n";
    }

    std::cout << (healthy ? "\nStatus: Ready to compile native IPAR binaries.\n"
                          : "\nStatus: Missing required toolchain components.\n");
    return healthy ? 0 : 1;
}

int Driver::runRepl(const DriverOptions& opts) {
    auto trim = [](const std::string& s) -> std::string {
        size_t a = s.find_first_not_of(" \t\r\n");
        if (a == std::string::npos) return "";
        size_t b = s.find_last_not_of(" \t\r\n");
        return s.substr(a, b - a + 1);
    };
    auto startsWith = [](const std::string& s, const std::string& pfx) -> bool {
        return s.size() >= pfx.size() && s.compare(0, pfx.size(), pfx) == 0;
    };

    std::string selfExe = "iparc";
#if defined(__APPLE__)
    char exeBuf[1024];
    uint32_t bufSize = sizeof(exeBuf);
    if (_NSGetExecutablePath(exeBuf, &bufSize) == 0) {
        selfExe = exeBuf;
    }
#elif !defined(_WIN32)
    std::error_code ecSelf;
    fs::path pSelf = fs::read_symlink("/proc/self/exe", ecSelf);
    if (!ecSelf) selfExe = pSelf.string();
#endif

    const std::string backendFlag = (opts.backend == BackendKind::ARM64) ? "--backend=arm64" : "--backend=llvm";
    fs::path tmpFile = fs::temp_directory_path() / ("ipar_repl_" + std::to_string(ipar_getpid()) + ".ipar");

    auto runSnippet = [&](const std::string& cmd, const std::string& code) -> ProcessResult {
        {
            std::ofstream out(tmpFile, std::ios::binary);
            out << code;
        }
        std::vector<std::string> args = {selfExe, cmd, backendFlag, "--color=never", tmpFile.string()};
        return runProcessCapture(args);
    };

    std::vector<std::string> topDecls;
    std::vector<std::string> stateStmts;

    bool interactive = false;
#if !defined(_WIN32)
    interactive = (isatty(STDIN_FILENO) != 0);
#endif

    if (interactive) {
        std::cout << "IPAR REPL (v0.1.0-alpha) — type :help for commands, :quit to exit.\n";
    }

    std::string line;
    while (true) {
        if (interactive) {
            std::cout << "ipar> " << std::flush;
        }
        if (!std::getline(std::cin, line)) {
            break;
        }
        std::string trimmed = trim(line);
        if (trimmed.empty() || startsWith(trimmed, "//")) {
            continue;
        }
        if (trimmed == ":quit" || trimmed == ":exit") {
            break;
        }
        if (trimmed == ":help") {
            std::cout << "REPL commands:\n"
                      << "  :help    Show this help message\n"
                      << "  :reset   Clear all definitions and variables\n"
                      << "  :quit    Exit the REPL\n";
            continue;
        }
        if (trimmed == ":clear" || trimmed == ":reset") {
            topDecls.clear();
            stateStmts.clear();
            if (interactive) std::cout << "(session reset)\n";
            continue;
        }

        auto buildProgram = [&](const std::string& extraTop, const std::string& extraMain) {
            std::ostringstream ss;
            for (const auto& d : topDecls) ss << d << "\n";
            if (!extraTop.empty()) ss << extraTop << "\n";
            ss << "fn main() {\n";
            for (const auto& st : stateStmts) ss << "    " << st << "\n";
            if (!extraMain.empty()) ss << "    " << extraMain << "\n";
            ss << "}\n";
            return ss.str();
        };

        if (startsWith(trimmed, "fn ") || startsWith(trimmed, "struct ") || startsWith(trimmed, "import ")) {
            ProcessResult chk = runSnippet("check", buildProgram(trimmed, ""));
            if (chk.exitCode == 0) {
                topDecls.push_back(trimmed);
            } else {
                std::cerr << chk.output;
            }
            continue;
        }

        if (startsWith(trimmed, "let ") || startsWith(trimmed, "const ")) {
            std::string stmt = (trimmed.back() == ';') ? trimmed : (trimmed + ";");
            ProcessResult chk = runSnippet("check", buildProgram("", stmt));
            if (chk.exitCode == 0) {
                stateStmts.push_back(stmt);
            } else {
                std::cerr << chk.output;
            }
            continue;
        }

        bool looksLikeStmt = (trimmed.back() == ';') ||
                             startsWith(trimmed, "if ") || startsWith(trimmed, "while ") ||
                             startsWith(trimmed, "for ") || startsWith(trimmed, "print(") ||
                             startsWith(trimmed, "println(") || startsWith(trimmed, "Show(") ||
                             startsWith(trimmed, "assert(") || startsWith(trimmed, "panic(");

        if (!looksLikeStmt) {
            // Try printing as an expression first
            std::string printStmt = "println(" + trimmed + ");";
            ProcessResult chk = runSnippet("check", buildProgram("", printStmt));
            if (chk.exitCode == 0) {
                ProcessResult runRes = runSnippet("run", buildProgram("", printStmt));
                std::cout << runRes.output << std::flush;
                if (runRes.exitCode != 0 && interactive) {
                    std::cerr << "(exited with code " << runRes.exitCode << ")\n";
                }
                continue;
            }
        }

        std::string stmt = (trimmed.back() == ';' || trimmed.back() == '}') ? trimmed : (trimmed + ";");
        ProcessResult runRes = runSnippet("run", buildProgram("", stmt));
        if (runRes.exitCode == 0) {
            std::cout << runRes.output << std::flush;
            // Persist non-printing assignments/mutations in session state
            if (!startsWith(stmt, "print(") && !startsWith(stmt, "println(") && !startsWith(stmt, "Show(")) {
                stateStmts.push_back(stmt);
            }
        } else {
            std::cerr << runRes.output;
        }
    }

    std::error_code ec;
    fs::remove(tmpFile, ec);
    return 0;
}

DriverOptions Driver::parseArgs(int argc, char* argv[]) {
    DriverOptions opts;
    opts.target = detectHostTarget();

    if (argc < 2) {
        opts.command = DriverCommand::Help;
        return opts;
    }

    std::string firstArg = argv[1];
    if (firstArg == "help" || firstArg == "-h" || firstArg == "--help") {
        opts.command = DriverCommand::Help;
        return opts;
    }
    if (firstArg == "version" || firstArg == "-v" || firstArg == "--version") {
        opts.command = DriverCommand::Version;
        return opts;
    }
    if (firstArg == "doctor") {
        opts.command = DriverCommand::Doctor;
        return opts;
    }

    int fileArgIndex = 2;
    if (firstArg == "build") {
        opts.command = DriverCommand::Build;
    } else if (firstArg == "run") {
        opts.command = DriverCommand::Run;
    } else if (firstArg == "check") {
        opts.command = DriverCommand::Check;
    } else if (firstArg == "repl") {
        opts.command = DriverCommand::Repl;
    } else if (firstArg == "fmt") {
        opts.command = DriverCommand::Fmt;
    } else if (firstArg == "emit-ir" || firstArg == "--emit-ir") {
        opts.command = DriverCommand::EmitIR;
    } else if (firstArg == "emit-llvm" || firstArg == "--emit-llvm") {
        opts.command = DriverCommand::EmitLLVM;
    } else if (firstArg == "emit-asm" || firstArg == "--emit-asm") {
        opts.command = DriverCommand::EmitAsm;
    } else if (firstArg == "emit-obj" || firstArg == "--emit-obj") {
        opts.command = DriverCommand::EmitObj;
    } else {
        opts.command = DriverCommand::Build;
        fileArgIndex = 1;
    }

    for (int i = fileArgIndex; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-o" || arg == "--output") {
            if (i + 1 >= argc) {
                opts.hasCliError = true;
                opts.cliError = "Missing output file path after '" + arg + "'";
                return opts;
            }
            opts.outputFile = argv[++i];
        } else if (arg == "--target") {
            if (i + 1 >= argc) {
                opts.hasCliError = true;
                opts.cliError = "Missing target triple after '--target'";
                return opts;
            }
            opts.target = argv[++i];
            opts.hasExplicitTarget = true;
        } else if (arg == "--backend") {
            if (i + 1 >= argc) {
                opts.hasCliError = true;
                opts.cliError = "Missing backend name after '--backend' (expected 'llvm' or 'arm64')";
                return opts;
            }
            std::string b = argv[++i];
            if (b == "arm64") {
                opts.backend = BackendKind::ARM64;
            } else if (b == "llvm") {
                opts.backend = BackendKind::LLVM;
            } else {
                opts.hasCliError = true;
                opts.cliError = "Unknown backend '" + b + "' (expected 'llvm' or 'arm64')";
                return opts;
            }
        } else if (arg.rfind("--backend=", 0) == 0) {
            std::string b = arg.substr(10);
            if (b == "arm64") {
                opts.backend = BackendKind::ARM64;
            } else if (b == "llvm") {
                opts.backend = BackendKind::LLVM;
            } else {
                opts.hasCliError = true;
                opts.cliError = "Unknown backend '" + b + "' (expected 'llvm' or 'arm64')";
                return opts;
            }
        } else if (arg == "--emit-ir") {
            opts.command = DriverCommand::EmitIR;
        } else if (arg == "--emit-llvm") {
            opts.command = DriverCommand::EmitLLVM;
        } else if (arg == "--emit-asm") {
            opts.command = DriverCommand::EmitAsm;
        } else if (arg == "--emit-obj") {
            opts.command = DriverCommand::EmitObj;
        } else if (arg == "--debug") {
            opts.isDebug = true;
            opts.isRelease = false;
            opts.optLevel = 0;
        } else if (arg == "--release") {
            opts.isRelease = true;
            opts.isDebug = false;
            opts.optLevel = 2;
        } else if (arg == "-O0") {
            opts.optLevel = 0;
        } else if (arg == "-O1") {
            opts.optLevel = 1;
        } else if (arg == "-O2") {
            opts.optLevel = 2;
        } else if (arg == "-O3") {
            opts.optLevel = 3;
        } else if (arg == "--verbose") {
            opts.isVerbose = true;
        } else if (arg == "-w" || arg == "--write") {
            opts.formatInPlace = true;
        } else if (arg == "--color") {
            if (i + 1 >= argc) {
                opts.hasCliError = true;
                opts.cliError = "Missing mode after '--color' (expected 'auto', 'always', or 'never')";
                return opts;
            }
            std::string c = argv[++i];
            if (c == "never") opts.colorMode = ColorMode::Never;
            else if (c == "always") opts.colorMode = ColorMode::Always;
            else if (c == "auto") opts.colorMode = ColorMode::Auto;
            else {
                opts.hasCliError = true;
                opts.cliError = "Unknown color mode '" + c + "' (expected 'auto', 'always', or 'never')";
                return opts;
            }
        } else if (arg.rfind("--color=", 0) == 0) {
            std::string c = arg.substr(8);
            if (c == "never") opts.colorMode = ColorMode::Never;
            else if (c == "always") opts.colorMode = ColorMode::Always;
            else if (c == "auto") opts.colorMode = ColorMode::Auto;
            else {
                opts.hasCliError = true;
                opts.cliError = "Unknown color mode '" + c + "' (expected 'auto', 'always', or 'never')";
                return opts;
            }
        } else if (arg == "-h" || arg == "--help") {
            opts.command = DriverCommand::Help;
            return opts;
        } else if (arg == "-v" || arg == "--version") {
            opts.command = DriverCommand::Version;
            return opts;
        } else if (arg.rfind("-", 0) == 0) {
            opts.hasCliError = true;
            opts.cliError = "Unknown option '" + arg + "'";
            return opts;
        } else {
            opts.inputFile = arg;
        }
    }

    return opts;
}

int Driver::run(int argc, char* argv[]) {
    DriverOptions opts = parseArgs(argc, argv);

    if (opts.hasCliError) {
        std::cerr << "\033[1;31merror:\033[0m " << opts.cliError << "\n"
                  << "Run 'iparc help' for usage.\n";
        return 1;
    }

    if (opts.command == DriverCommand::Help) {
        printHelp();
        return 0;
    }

    if (opts.command == DriverCommand::Version) {
        printVersion();
        return 0;
    }

    if (opts.command == DriverCommand::Doctor) {
        return runDoctor();
    }

    if (opts.command == DriverCommand::Repl) {
        return runRepl(opts);
    }

    if (opts.inputFile.empty()) {
        std::cerr << "\033[1;31merror:\033[0m No input file specified.\n"
                  << "Run 'iparc help' for usage.\n";
        return 1;
    }

    if (opts.command == DriverCommand::Fmt) {
        std::ifstream file(opts.inputFile);
        if (!file.is_open()) {
            std::cerr << "error: Could not open input file: " << opts.inputFile << "\n";
            return 1;
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        file.close();

        std::string formatted = formatIparSource(buffer.str());
        if (opts.formatInPlace) {
            std::ofstream out(opts.inputFile, std::ios::binary);
            if (!out.is_open()) {
                std::cerr << "error: Could not write formatted file: " << opts.inputFile << "\n";
                return 1;
            }
            out << formatted;
        } else if (!opts.outputFile.empty()) {
            std::ofstream out(opts.outputFile, std::ios::binary);
            if (!out.is_open()) {
                std::cerr << "error: Could not write output file: " << opts.outputFile << "\n";
                return 1;
            }
            out << formatted;
        } else {
            std::cout << formatted;
        }
        return 0;
    }

    {
        std::ifstream file(opts.inputFile);
        if (!file.is_open()) {
            std::cerr << "\033[1;31merror:\033[0m Could not open input file: " << opts.inputFile << "\n";
            return 1;
        }
    }

    DiagnosticEngine diag("", opts.inputFile);
    diag.setColorMode(opts.colorMode);

    // 1. Lexing, Parsing & Recursive Import Resolution
    auto program = std::make_unique<Program>();
    std::unordered_set<std::string> visiting;
    std::unordered_set<std::string> visited;
    if (!loadModuleRecursive(fs::path(opts.inputFile), true, *program, diag, opts.colorMode, visiting, visited)) {
        return 1;
    }

    // 3. Semantic Analysis
    SemanticAnalyzer sema(diag);
    if (!sema.analyze(*program) || diag.hasErrors()) {
        diag.printAll();
        return 1;
    }

    if (opts.command == DriverCommand::Check) {
        if (opts.isVerbose) {
            std::cout << "\033[1;32m[PASS]\033[0m File checked successfully without errors.\n";
        }
        return 0;
    }

    // 4. IR Generation
    IRGenerator irGen(diag);
    auto irModule = irGen.generate(*program);
    if (diag.hasErrors() || !irModule) {
        diag.printAll();
        return 1;
    }

    if (opts.command == DriverCommand::EmitIR) {
        if (!opts.outputFile.empty()) {
            std::ofstream out(opts.outputFile);
            irModule->print(out);
        } else {
            irModule->print(std::cout);
        }
        return 0;
    }

    if (opts.command == DriverCommand::EmitLLVM) {
        LLVMIRCodeGen llvmGen(*irModule, opts.target);
        if (!opts.outputFile.empty()) {
            std::ofstream out(opts.outputFile);
            llvmGen.emit(out);
        } else {
            llvmGen.emit(std::cout);
        }
        return 0;
    }

    std::string baseName = fs::path(opts.inputFile).stem().string();
    fs::path tmpDir = fs::temp_directory_path();
    bool isTempObj = (opts.command != DriverCommand::EmitObj);
    std::string objPath = opts.outputFile.empty() ? (baseName + ".o") : opts.outputFile;
    if (isTempObj) {
        objPath = (tmpDir / ("ipar_obj_" + baseName + "_" + std::to_string(ipar_getpid()) + ".o")).string();
    }

    // 5. Code Generation & 6. Object Generation
    if (opts.command == DriverCommand::EmitAsm || opts.backend == BackendKind::ARM64) {
        for (const auto& fn : irModule->functions) {
            if (fn->params.size() > 8) {
                std::cerr << "error: ARM64 backend is experimental and supports at most 8 parameters (function '"
                          << fn->name << "' has " << fn->params.size() << "); use '--backend=llvm'\n";
                return 1;
            }
            if (fn->returnType == IRType::F64) {
                std::cerr << "error: ARM64 backend is experimental and integer-only (float return in '"
                          << fn->name << "'); use '--backend=llvm'\n";
                return 1;
            }
            for (const auto& p : fn->params) {
                if (p.second == IRType::F64) {
                    std::cerr << "error: ARM64 backend is experimental and integer-only (float parameter in '"
                              << fn->name << "'); use '--backend=llvm'\n";
                    return 1;
                }
            }
            for (const auto& b : fn->blocks) {
                for (const auto& inst : b->instructions) {
                    bool hasFloat = (inst->type == IRType::F64);
                    for (const auto& op : inst->operands) {
                        if (op.kind == IROperandKind::ImmFloat) hasFloat = true;
                    }
                    if (hasFloat) {
                        std::cerr << "error: ARM64 backend is experimental and integer-only ('float' is not supported); use '--backend=llvm'\n";
                        return 1;
                    }
                }
            }
        }

        ARM64CodeGen codeGen(*irModule);
        codeGen.generate();

        ARM64AsmEmitter asmEmitter;
        for (const auto& fn : codeGen.getFunctions()) {
            asmEmitter.addFunction(fn);
        }
        for (const auto& sc : codeGen.getStrings()) {
            asmEmitter.addString(sc);
        }
        for (const auto& g : codeGen.getGlobals()) {
            asmEmitter.addGlobal(g);
        }

        if (opts.command == DriverCommand::EmitAsm) {
            if (!opts.outputFile.empty()) {
                std::ofstream out(opts.outputFile);
                asmEmitter.emit(out);
            } else {
                asmEmitter.emit(std::cout);
            }
            return 0;
        }

        std::ostringstream asmStream;
        asmEmitter.emit(asmStream);
        std::string asmError;
        if (!AssemblerDriver::assemble(asmStream.str(), objPath, asmError)) {
            std::cerr << "\033[1;31merror:\033[0m Object assembly failed:\n" << asmError << "\n";
            return 1;
        }
    } else {
        LLVMIRCodeGen llvmGen(*irModule, opts.target);
        std::string llvmIR = llvmGen.generate();
        std::string llvmError;
        std::string clangTarget = opts.hasExplicitTarget ? opts.target : "";
        if (!AssemblerDriver::assembleLLVMIR(llvmIR, objPath, clangTarget, opts.optLevel, opts.isDebug, opts.isVerbose, llvmError)) {
            std::cerr << "\033[1;31merror:\033[0m LLVM IR compilation failed:\n" << llvmError << "\n";
            return 1;
        }
    }

    if (opts.command == DriverCommand::EmitObj) {
        if (opts.isVerbose) {
            std::cout << "[iparc] Emitted object file: " << objPath << "\n";
        }
        return 0;
    }

    // 7. Linking
    std::string exePath = opts.outputFile.empty() ? (baseName + executableExtension()) : opts.outputFile;
    if (opts.command == DriverCommand::Run) {
        exePath = (tmpDir / ("ipar_run_" + baseName + "_" + std::to_string(ipar_getpid()) + executableExtension())).string();
    }

    std::string runtimeLib = findRuntimeLib();
    LinkerConfig lcfg;
    lcfg.objectFilePath = objPath;
    lcfg.outputPath = exePath;
    lcfg.runtimeLibPath = runtimeLib;
    lcfg.targetTriple = (opts.backend == BackendKind::LLVM && opts.hasExplicitTarget) ? opts.target : "";
    lcfg.isVerbose = opts.isVerbose;

    std::string linkError;
    if (!Linker::link(lcfg, linkError)) {
        std::cerr << "\033[1;31merror:\033[0m Linking failed:\n" << linkError << "\n";
        if (isTempObj) {
            std::error_code ec;
            fs::remove(objPath, ec);
        }
        return 1;
    }

    if (isTempObj) {
        std::error_code ec;
        fs::remove(objPath, ec);
    }

    // 8. Run if requested
    if (opts.command == DriverCommand::Run) {
        int exitCode = runProcessInherit({exePath});
        std::error_code ec;
        fs::remove(exePath, ec);
        return exitCode;
    }

    if (opts.isVerbose) {
        std::cout << "[iparc] Successfully built native binary: " << exePath << "\n";
    }

    return 0;
}

} // namespace ipar

#pragma once

#include "ipar/diagnostics/Diagnostic.h"
#include <string>
#include <vector>

namespace ipar {

enum class DriverCommand {
    Build,
    Run,
    Check,
    EmitIR,
    EmitLLVM,
    EmitAsm,
    EmitObj,
    Doctor,
    Repl,
    Fmt,
    Version,
    Help
};

enum class BackendKind {
    LLVM,
    ARM64
};

struct DriverOptions {
    DriverCommand command{DriverCommand::Help};
    BackendKind backend{BackendKind::LLVM};
    std::string inputFile;
    std::string outputFile;
    std::string target;
    bool isDebug{false};
    bool isRelease{true};
    bool isVerbose{false};
    bool formatInPlace{false};
    bool hasExplicitTarget{false};
    int optLevel{2};
    ColorMode colorMode{ColorMode::Auto};
    bool hasCliError{false};
    std::string cliError;
    std::string runtimeLibPath;
};

class Driver {
public:
    static int run(int argc, char* argv[]);
    static std::string detectHostTarget();

private:
    static DriverOptions parseArgs(int argc, char* argv[]);
    static void printHelp();
    static void printVersion();
    static int runDoctor();
    static int runRepl(const DriverOptions& opts);
    static std::string findRuntimeLib();
};

} // namespace ipar

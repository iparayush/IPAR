#include "ipar/object/AssemblerDriver.h"
#include "ipar/driver/Process.h"
#include <filesystem>
#include <fstream>
#include <iostream>

#if defined(_WIN32)
#include <process.h>
#define ipar_getpid _getpid
#else
#include <unistd.h>
#define ipar_getpid getpid
#endif

namespace fs = std::filesystem;

namespace ipar {

namespace {

bool writeTempAndRun(const std::string& content,
                     const std::string& suffix,
                     const std::string& langFlag,
                     const std::string& objectPath,
                     const std::vector<std::string>& extraFlags,
                     bool isVerbose,
                     std::string& errorMsg) {
    fs::path tmpDir = fs::temp_directory_path();
    static unsigned long counter = 0;
    fs::path tmpPath = tmpDir / ("ipar_tmp_" + std::to_string(ipar_getpid()) + "_" + std::to_string(++counter) + suffix);

    {
        std::ofstream out(tmpPath, std::ios::binary);
        if (!out.is_open()) {
            errorMsg = "Failed to write temporary compiler file: " + tmpPath.string();
            return false;
        }
        out << content;
    }

    std::vector<std::string> args = {"clang", "-c", "-x", langFlag};
    for (const auto& f : extraFlags) {
        args.push_back(f);
    }
    args.push_back(tmpPath.string());
    args.push_back("-o");
    args.push_back(objectPath);

    if (isVerbose) {
        std::cout << "[iparc] Backend compile:";
        for (const auto& a : args) {
            std::cout << " " << a;
        }
        std::cout << "\n";
    }

    ProcessResult res = runProcessCapture(args);
    std::error_code ec;
    fs::remove(tmpPath, ec);

    if (!res.launched) {
        errorMsg = "Failed to invoke clang backend";
        return false;
    }
    if (res.exitCode != 0) {
        errorMsg = "Backend compilation failed (code " + std::to_string(res.exitCode) + "):\n" + res.output;
        return false;
    }

    return true;
}

} // namespace

bool AssemblerDriver::assemble(const std::string& asmSource, const std::string& objectPath, std::string& errorMsg) {
    return writeTempAndRun(asmSource, ".s", "assembler", objectPath, {}, false, errorMsg);
}

bool AssemblerDriver::assembleLLVMIR(const std::string& llvmIR,
                                     const std::string& objectPath,
                                     const std::string& targetTriple,
                                     int optLevel,
                                     bool isDebug,
                                     bool isVerbose,
                                     std::string& errorMsg) {
    std::vector<std::string> flags;
    if (optLevel < 0) optLevel = 0;
    if (optLevel > 3) optLevel = 3;
    flags.push_back("-O" + std::to_string(optLevel));
    if (isDebug) {
        flags.push_back("-g");
    }
    if (!targetTriple.empty()) {
        flags.push_back("-target");
        flags.push_back(targetTriple);
    }
    // Suppress override-module warning if host SDK version differs slightly from generic triple
    flags.push_back("-Wno-override-module");
    return writeTempAndRun(llvmIR, ".ll", "ir", objectPath, flags, isVerbose, errorMsg);
}

} // namespace ipar

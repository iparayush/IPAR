#include "ipar/object/AssemblerDriver.h"
#include <array>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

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
                     const std::string& extraFlags,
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

    std::ostringstream cmd;
    cmd << "clang -c -x " << langFlag << " ";
    if (!extraFlags.empty()) {
        cmd << extraFlags << " ";
    }
    cmd << "\"" << tmpPath.string() << "\" -o \"" << objectPath << "\" 2>&1";

    if (isVerbose) {
        std::cout << "[iparc] Backend compile: " << cmd.str() << "\n";
    }

    std::array<char, 256> buffer;
    std::string result;
#if defined(_WIN32)
    FILE* pipe = _popen(cmd.str().c_str(), "r");
#else
    FILE* pipe = popen(cmd.str().c_str(), "r");
#endif
    if (!pipe) {
        std::error_code ec;
        fs::remove(tmpPath, ec);
        errorMsg = "Failed to invoke clang backend";
        return false;
    }

    while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe) != nullptr) {
        result += buffer.data();
    }

#if defined(_WIN32)
    int rc = _pclose(pipe);
#else
    int rc = pclose(pipe);
#endif
    std::error_code ec;
    fs::remove(tmpPath, ec);

    if (rc != 0) {
        errorMsg = "Backend compilation failed (code " + std::to_string(rc) + "):\n" + result;
        return false;
    }

    return true;
}

} // namespace

bool AssemblerDriver::assemble(const std::string& asmSource, const std::string& objectPath, std::string& errorMsg) {
    return writeTempAndRun(asmSource, ".s", "assembler", objectPath, "", false, errorMsg);
}

bool AssemblerDriver::assembleLLVMIR(const std::string& llvmIR,
                                     const std::string& objectPath,
                                     const std::string& targetTriple,
                                     bool isDebug,
                                     bool isVerbose,
                                     std::string& errorMsg) {
    std::ostringstream flags;
    flags << (isDebug ? "-O0 -g" : "-O2");
    if (!targetTriple.empty()) {
        flags << " -target " << targetTriple;
    }
    // Suppress override-module warning if host SDK version differs slightly from generic triple
    flags << " -Wno-override-module";
    return writeTempAndRun(llvmIR, ".ll", "ir", objectPath, flags.str(), isVerbose, errorMsg);
}

} // namespace ipar

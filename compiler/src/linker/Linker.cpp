#include "ipar/linker/Linker.h"
#include <array>
#include <cstdio>
#include <iostream>
#include <sstream>

namespace ipar {

bool Linker::link(const LinkerConfig& config, std::string& errorMsg) {
    std::ostringstream cmd;
    cmd << "clang ";
    if (!config.targetTriple.empty()) {
        cmd << "-target " << config.targetTriple << " ";
    }
    cmd << "\"" << config.objectFilePath << "\" ";
    cmd << "\"" << config.runtimeLibPath << "\" ";
    for (const auto& lib : config.extraLibraries) {
        cmd << "-l" << lib << " ";
    }
    cmd << "-lm -o \"" << config.outputPath << "\" 2>&1";

    if (config.isVerbose) {
        std::cout << "[iparc] Linking: " << cmd.str() << "\n";
    }

    std::array<char, 256> buffer;
    std::string result;
#if defined(_WIN32)
    FILE* pipe = _popen(cmd.str().c_str(), "r");
#else
    FILE* pipe = popen(cmd.str().c_str(), "r");
#endif
    if (!pipe) {
        errorMsg = "Failed to run linker command: " + cmd.str();
        return false;
    }

    while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe) != nullptr) {
        result += buffer.data();
    }

#if defined(_WIN32)
    int returnCode = _pclose(pipe);
#else
    int returnCode = pclose(pipe);
#endif
    if (returnCode != 0) {
        errorMsg = "Linker error (exit code " + std::to_string(returnCode) + "):\n" + result;
        return false;
    }

    return true;
}

} // namespace ipar

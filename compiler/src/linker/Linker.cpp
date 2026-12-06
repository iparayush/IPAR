#include "ipar/linker/Linker.h"
#include "ipar/driver/Process.h"
#include <iostream>

namespace ipar {

bool Linker::link(const LinkerConfig& config, std::string& errorMsg) {
    std::vector<std::string> args = {"clang"};
    if (!config.targetTriple.empty()) {
        args.push_back("-target");
        args.push_back(config.targetTriple);
    }
    args.push_back(config.objectFilePath);
    args.push_back(config.runtimeLibPath);
    for (const auto& lib : config.extraLibraries) {
        args.push_back("-l" + lib);
    }
    args.push_back("-lm");
    args.push_back("-o");
    args.push_back(config.outputPath);

    if (config.isVerbose) {
        std::cout << "[iparc] Linking:";
        for (const auto& a : args) {
            std::cout << " " << a;
        }
        std::cout << "\n";
    }

    ProcessResult res = runProcessCapture(args);
    if (!res.launched) {
        errorMsg = "Failed to launch clang linker";
        return false;
    }

    if (res.exitCode != 0) {
        errorMsg = "Linker error (exit code " + std::to_string(res.exitCode) + "):\n" + res.output;
        return false;
    }

    return true;
}

} // namespace ipar

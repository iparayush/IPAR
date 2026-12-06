#pragma once

#include <string>
#include <vector>

namespace ipar {

struct LinkerConfig {
    std::string outputPath;
    std::string objectFilePath;
    std::string runtimeLibPath;
    std::string targetTriple;
    std::vector<std::string> extraLibraries;
    bool isVerbose{false};
};

class Linker {
public:
    static bool link(const LinkerConfig& config, std::string& errorMsg);
};

} // namespace ipar

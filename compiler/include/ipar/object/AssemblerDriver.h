#pragma once

#include <string>

namespace ipar {

class AssemblerDriver {
public:
    static bool assemble(const std::string& asmSource, const std::string& objectPath, std::string& errorMsg);
    static bool assembleLLVMIR(const std::string& llvmIR,
                               const std::string& objectPath,
                               const std::string& targetTriple,
                               int optLevel,
                               bool isDebug,
                               bool isVerbose,
                               std::string& errorMsg);
};

} // namespace ipar

#pragma once

#include "ipar/codegen/arm64/ARM64Instruction.h"
#include <vector>
#include <string>
#include <iostream>

namespace ipar {

struct AsmFunction {
    std::string name;
    bool isGlobal{true};
    std::vector<ARM64Instruction> instructions;
};

struct AsmStringConstant {
    std::string label;
    std::string content;
};

class ARM64AsmEmitter {
public:
    void addFunction(AsmFunction fn) {
        m_functions.push_back(std::move(fn));
    }

    void addString(AsmStringConstant sc) {
        m_strings.push_back(std::move(sc));
    }

    void emit(std::ostream& os) const;

private:
    std::vector<AsmFunction> m_functions;
    std::vector<AsmStringConstant> m_strings;
};

} // namespace ipar

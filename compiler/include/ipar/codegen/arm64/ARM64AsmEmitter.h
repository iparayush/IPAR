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

struct AsmGlobal {
    std::string name;
    bool isStringRef{false};
    std::string strLabel;
    int64_t intVal{0};
};

class ARM64AsmEmitter {
public:
    void addFunction(AsmFunction fn) {
        m_functions.push_back(std::move(fn));
    }

    void addString(AsmStringConstant sc) {
        m_strings.push_back(std::move(sc));
    }

    void addGlobal(AsmGlobal g) {
        m_globals.push_back(std::move(g));
    }

    void emit(std::ostream& os) const;

private:
    std::vector<AsmFunction> m_functions;
    std::vector<AsmStringConstant> m_strings;
    std::vector<AsmGlobal> m_globals;
};

} // namespace ipar

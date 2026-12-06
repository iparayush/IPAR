#pragma once

#include "ipar/ir/IR.h"
#include "ipar/codegen/arm64/ARM64Instruction.h"
#include "ipar/codegen/arm64/ARM64AsmEmitter.h"
#include <unordered_map>
#include <vector>
#include <string>

namespace ipar {

class ARM64CodeGen {
public:
    explicit ARM64CodeGen(const IRModule& module);

    void generate();

    const std::vector<AsmFunction>& getFunctions() const { return m_functions; }
    const std::vector<AsmStringConstant>& getStrings() const { return m_strings; }
    const std::vector<AsmGlobal>& getGlobals() const { return m_globals; }

private:
    void generateFunction(const IRFunction& fn);
    void loadOperandToReg(const IROperand& op, ARM64Reg reg, std::vector<ARM64Instruction>& insts);

    int32_t getOrAllocSlot(const std::string& regName);

    const IRModule& m_module;
    std::vector<AsmFunction> m_functions;
    std::vector<AsmStringConstant> m_strings;
    std::vector<AsmGlobal> m_globals;

    // Per function state
    std::unordered_map<std::string, int32_t> m_stackSlots;
    int32_t m_currentFrameOffset{0};
};

} // namespace ipar

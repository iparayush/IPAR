#pragma once

#include "ipar/ir/IR.h"
#include <ostream>
#include <string>

namespace ipar {

class LLVMIRCodeGen {
public:
    explicit LLVMIRCodeGen(const IRModule& module, std::string targetTriple = "");

    std::string generate() const;
    void emit(std::ostream& os) const;

private:
    const IRModule& m_module;
    std::string m_targetTriple;
};

} // namespace ipar


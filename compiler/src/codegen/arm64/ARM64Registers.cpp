#include "ipar/codegen/arm64/ARM64Registers.h"

namespace ipar {

static const char* const kRegNames[] = {
    "x0",  "x1",  "x2",  "x3",  "x4",  "x5",  "x6",  "x7",
    "x8",  "x9",  "x10", "x11", "x12", "x13", "x14", "x15",
    "x16", "x17", "x18", "x19", "x20", "x21", "x22", "x23",
    "x24", "x25", "x26", "x27", "x28", "fp",  "lr",  "sp"
};

std::string_view arm64RegName(ARM64Reg reg) {
    uint8_t idx = static_cast<uint8_t>(reg);
    if (idx < 32) return kRegNames[idx];
    if (idx == 32) return "xzr";
    return "unknown";
}

std::string_view arm64CondName(ARM64Cond cond) {
    switch (cond) {
        case ARM64Cond::EQ: return "eq";
        case ARM64Cond::NE: return "ne";
        case ARM64Cond::CS: return "cs";
        case ARM64Cond::CC: return "cc";
        case ARM64Cond::MI: return "mi";
        case ARM64Cond::PL: return "pl";
        case ARM64Cond::VS: return "vs";
        case ARM64Cond::VC: return "vc";
        case ARM64Cond::HI: return "hi";
        case ARM64Cond::LS: return "ls";
        case ARM64Cond::GE: return "ge";
        case ARM64Cond::LT: return "lt";
        case ARM64Cond::GT: return "gt";
        case ARM64Cond::LE: return "le";
        case ARM64Cond::AL: return "al";
    }
    return "al";
}

ARM64Cond invertCond(ARM64Cond cond) {
    switch (cond) {
        case ARM64Cond::EQ: return ARM64Cond::NE;
        case ARM64Cond::NE: return ARM64Cond::EQ;
        case ARM64Cond::CS: return ARM64Cond::CC;
        case ARM64Cond::CC: return ARM64Cond::CS;
        case ARM64Cond::MI: return ARM64Cond::PL;
        case ARM64Cond::PL: return ARM64Cond::MI;
        case ARM64Cond::VS: return ARM64Cond::VC;
        case ARM64Cond::VC: return ARM64Cond::VS;
        case ARM64Cond::HI: return ARM64Cond::LS;
        case ARM64Cond::LS: return ARM64Cond::HI;
        case ARM64Cond::GE: return ARM64Cond::LT;
        case ARM64Cond::LT: return ARM64Cond::GE;
        case ARM64Cond::GT: return ARM64Cond::LE;
        case ARM64Cond::LE: return ARM64Cond::GT;
        case ARM64Cond::AL: return ARM64Cond::AL;
    }
    return ARM64Cond::AL;
}

} // namespace ipar

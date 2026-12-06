#pragma once

#include <string>
#include <cstdint>
#include <string_view>

namespace ipar {

enum class ARM64Reg : uint8_t {
    X0 = 0, X1 = 1, X2 = 2, X3 = 3,
    X4 = 4, X5 = 5, X6 = 6, X7 = 7,
    X8 = 8, X9 = 9, X10 = 10, X11 = 11,
    X12 = 12, X13 = 13, X14 = 14, X15 = 15,
    X16 = 16, X17 = 17, X18 = 18, X19 = 19,
    X20 = 20, X21 = 21, X22 = 22, X23 = 23,
    X24 = 24, X25 = 25, X26 = 26, X27 = 27,
    X28 = 28, X29 = 29, X30 = 30, FP = 29, LR = 30,
    SP = 31, XZR = 32
};

std::string_view arm64RegName(ARM64Reg reg);

enum class ARM64Cond : uint8_t {
    EQ = 0,
    NE = 1,
    CS = 2,
    CC = 3,
    MI = 4,
    PL = 5,
    VS = 6,
    VC = 7,
    HI = 8,
    LS = 9,
    GE = 10,
    LT = 11,
    GT = 12,
    LE = 13,
    AL = 14
};

std::string_view arm64CondName(ARM64Cond cond);
ARM64Cond invertCond(ARM64Cond cond);

} // namespace ipar

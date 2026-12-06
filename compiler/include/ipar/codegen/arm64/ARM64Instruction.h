#pragma once

#include "ipar/codegen/arm64/ARM64Registers.h"
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>

namespace ipar {

enum class ARM64Opcode {
    Label,
    StpPre,       // stp xt1, xt2, [xn, #simm]!
    LdpPost,      // ldp xt1, xt2, [xn], #simm
    MovRR,        // mov xd, xm
    MovImm,       // mov xd, #imm
    AddRR,        // add xd, xn, xm
    AddImm,       // add xd, xn, #imm
    SubRR,        // sub xd, xn, xm
    SubImm,       // sub xd, xn, #imm
    Mul,          // mul xd, xn, xm
    SDiv,         // sdiv xd, xn, xm
    MSub,         // msub xd, xn, xm, ra (xd = ra - xn*xm)
    CmpRR,        // cmp xn, xm
    CmpImm,       // cmp xn, #imm
    Cset,         // cset xd, cond
    B,            // b label
    BCond,        // b.cond label
    BL,           // bl symbol
    Ret,          // ret
    LdrOffset,    // ldr xt, [xn, #simm]
    StrOffset,    // str xt, [xn, #simm]
    Adrp,         // adrp xd, symbol@PAGE
    AddPageoff,   // add xd, xd, symbol@PAGEOFF
    Comment
};

struct ARM64Instruction {
    ARM64Opcode opcode;
    ARM64Reg rd{ARM64Reg::X0};
    ARM64Reg rn{ARM64Reg::X0};
    ARM64Reg rm{ARM64Reg::X0};
    ARM64Reg ra{ARM64Reg::XZR};
    int64_t imm{0};
    ARM64Cond cond{ARM64Cond::AL};
    std::string symbol;
    std::string comment;

    static ARM64Instruction makeLabel(std::string name) {
        ARM64Instruction inst;
        inst.opcode = ARM64Opcode::Label;
        inst.symbol = std::move(name);
        return inst;
    }

    static ARM64Instruction makeRet() {
        ARM64Instruction inst;
        inst.opcode = ARM64Opcode::Ret;
        return inst;
    }

    static ARM64Instruction makeComment(std::string text) {
        ARM64Instruction inst;
        inst.opcode = ARM64Opcode::Comment;
        inst.comment = std::move(text);
        return inst;
    }
};

} // namespace ipar

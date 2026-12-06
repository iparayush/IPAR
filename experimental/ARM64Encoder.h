#pragma once

#include "ipar/codegen/arm64/ARM64Instruction.h"
#include <vector>
#include <cstdint>
#include <string>
#include <unordered_map>

namespace ipar {

struct EncodedRelocation {
    size_t codeOffset{0}; // Byte offset in code
    std::string symbol;
    bool isBranch26{false};
    bool isPage21{false};
    bool isPageoff12{false};
};

struct EncodedFunction {
    std::string name;
    std::vector<uint8_t> code; // 32-bit instructions in little-endian bytes
    std::vector<EncodedRelocation> relocations;
};

class ARM64Encoder {
public:
    static uint32_t encodeRet(ARM64Reg reg = ARM64Reg::LR);
    static uint32_t encodeMovRR(ARM64Reg rd, ARM64Reg rm);
    static uint32_t encodeMovImm(ARM64Reg rd, uint16_t imm);
    static uint32_t encodeAddRR(ARM64Reg rd, ARM64Reg rn, ARM64Reg rm);
    static uint32_t encodeAddImm(ARM64Reg rd, ARM64Reg rn, uint16_t imm);
    static uint32_t encodeSubRR(ARM64Reg rd, ARM64Reg rn, ARM64Reg rm);
    static uint32_t encodeSubImm(ARM64Reg rd, ARM64Reg rn, uint16_t imm);
    static uint32_t encodeMul(ARM64Reg rd, ARM64Reg rn, ARM64Reg rm);
    static uint32_t encodeSDiv(ARM64Reg rd, ARM64Reg rn, ARM64Reg rm);
    static uint32_t encodeMSub(ARM64Reg rd, ARM64Reg rn, ARM64Reg rm, ARM64Reg ra);
    static uint32_t encodeCmpRR(ARM64Reg rn, ARM64Reg rm);
    static uint32_t encodeCmpImm(ARM64Reg rn, uint16_t imm);
    static uint32_t encodeCset(ARM64Reg rd, ARM64Cond cond);
    static uint32_t encodeB(int32_t wordOffset);
    static uint32_t encodeBCond(ARM64Cond cond, int32_t wordOffset);
    static uint32_t encodeBL(int32_t wordOffset);
    static uint32_t encodeStpPre(ARM64Reg xt1, ARM64Reg xt2, ARM64Reg xn, int32_t byteOffset);
    static uint32_t encodeLdpPost(ARM64Reg xt1, ARM64Reg xt2, ARM64Reg xn, int32_t byteOffset);
    static uint32_t encodeLdr(ARM64Reg xt, ARM64Reg xn, int32_t byteOffset);
    static uint32_t encodeStr(ARM64Reg xt, ARM64Reg xn, int32_t byteOffset);
    static uint32_t encodeAdrp(ARM64Reg rd, int32_t pageOffset);
    static uint32_t encodeAddPageoff(ARM64Reg rd, ARM64Reg rn, uint16_t pageoff);

    // Multi-pass instruction block encoder resolving local labels and collecting relocations
    static EncodedFunction encodeFunction(const std::string& name, const std::vector<ARM64Instruction>& instructions);
};

} // namespace ipar

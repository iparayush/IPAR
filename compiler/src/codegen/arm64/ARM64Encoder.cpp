#include "ipar/codegen/arm64/ARM64Encoder.h"
#include <cassert>

namespace ipar {

static uint8_t rnum(ARM64Reg r) {
    return static_cast<uint8_t>(r) & 0x1f;
}

uint32_t ARM64Encoder::encodeRet(ARM64Reg reg) {
    return 0xd65f0000 | (rnum(reg) << 5);
}

uint32_t ARM64Encoder::encodeMovRR(ARM64Reg rd, ARM64Reg rm) {
    // orr rd, xzr, rm
    return 0xaa0003e0 | (rnum(rm) << 16) | rnum(rd);
}

uint32_t ARM64Encoder::encodeMovImm(ARM64Reg rd, uint16_t imm) {
    // movz rd, #imm, lsl #0
    return 0xd2800000 | (static_cast<uint32_t>(imm) << 5) | rnum(rd);
}

uint32_t ARM64Encoder::encodeAddRR(ARM64Reg rd, ARM64Reg rn, ARM64Reg rm) {
    return 0x8b000000 | (rnum(rm) << 16) | (rnum(rn) << 5) | rnum(rd);
}

uint32_t ARM64Encoder::encodeAddImm(ARM64Reg rd, ARM64Reg rn, uint16_t imm) {
    return 0x91000000 | ((static_cast<uint32_t>(imm) & 0xfff) << 10) | (rnum(rn) << 5) | rnum(rd);
}

uint32_t ARM64Encoder::encodeSubRR(ARM64Reg rd, ARM64Reg rn, ARM64Reg rm) {
    return 0xcb000000 | (rnum(rm) << 16) | (rnum(rn) << 5) | rnum(rd);
}

uint32_t ARM64Encoder::encodeSubImm(ARM64Reg rd, ARM64Reg rn, uint16_t imm) {
    return 0xd1000000 | ((static_cast<uint32_t>(imm) & 0xfff) << 10) | (rnum(rn) << 5) | rnum(rd);
}

uint32_t ARM64Encoder::encodeMul(ARM64Reg rd, ARM64Reg rn, ARM64Reg rm) {
    // madd rd, rn, rm, xzr
    return 0x9b007c00 | (rnum(rm) << 16) | (rnum(rn) << 5) | rnum(rd);
}

uint32_t ARM64Encoder::encodeSDiv(ARM64Reg rd, ARM64Reg rn, ARM64Reg rm) {
    return 0x9ac00c00 | (rnum(rm) << 16) | (rnum(rn) << 5) | rnum(rd);
}

uint32_t ARM64Encoder::encodeMSub(ARM64Reg rd, ARM64Reg rn, ARM64Reg rm, ARM64Reg ra) {
    // msub rd, rn, rm, ra -> rd = ra - (rn * rm)
    return 0x9b008000 | (rnum(rm) << 16) | (rnum(ra) << 10) | (rnum(rn) << 5) | rnum(rd);
}

uint32_t ARM64Encoder::encodeCmpRR(ARM64Reg rn, ARM64Reg rm) {
    // subs xzr, rn, rm
    return 0xeb00001f | (rnum(rm) << 16) | (rnum(rn) << 5);
}

uint32_t ARM64Encoder::encodeCmpImm(ARM64Reg rn, uint16_t imm) {
    // subs xzr, rn, #imm
    return 0xf100001f | ((static_cast<uint32_t>(imm) & 0xfff) << 10) | (rnum(rn) << 5);
}

uint32_t ARM64Encoder::encodeCset(ARM64Reg rd, ARM64Cond cond) {
    // csinc rd, xzr, xzr, invert(cond)
    uint8_t inv = static_cast<uint8_t>(invertCond(cond)) & 0xf;
    return 0x9a9f07e0 | (inv << 12) | rnum(rd);
}

uint32_t ARM64Encoder::encodeB(int32_t wordOffset) {
    uint32_t imm26 = static_cast<uint32_t>(wordOffset) & 0x03ffffff;
    return 0x14000000 | imm26;
}

uint32_t ARM64Encoder::encodeBCond(ARM64Cond cond, int32_t wordOffset) {
    uint32_t imm19 = static_cast<uint32_t>(wordOffset) & 0x7ffff;
    return 0x54000000 | (imm19 << 5) | (static_cast<uint32_t>(cond) & 0xf);
}

uint32_t ARM64Encoder::encodeBL(int32_t wordOffset) {
    uint32_t imm26 = static_cast<uint32_t>(wordOffset) & 0x03ffffff;
    return 0x94000000 | imm26;
}

uint32_t ARM64Encoder::encodeStpPre(ARM64Reg xt1, ARM64Reg xt2, ARM64Reg xn, int32_t byteOffset) {
    int32_t simm7 = (byteOffset / 8) & 0x7f;
    return 0xa9bf0000 | (static_cast<uint32_t>(simm7) << 15) | (rnum(xt2) << 10) | (rnum(xn) << 5) | rnum(xt1);
}

uint32_t ARM64Encoder::encodeLdpPost(ARM64Reg xt1, ARM64Reg xt2, ARM64Reg xn, int32_t byteOffset) {
    int32_t simm7 = (byteOffset / 8) & 0x7f;
    return 0xa8c00000 | (static_cast<uint32_t>(simm7) << 15) | (rnum(xt2) << 10) | (rnum(xn) << 5) | rnum(xt1);
}

uint32_t ARM64Encoder::encodeLdr(ARM64Reg xt, ARM64Reg xn, int32_t byteOffset) {
    if (byteOffset >= 0 && (byteOffset % 8) == 0 && (byteOffset / 8) <= 4095) {
        uint32_t pimm = static_cast<uint32_t>(byteOffset / 8) & 0xfff;
        return 0xf9400000 | (pimm << 10) | (rnum(xn) << 5) | rnum(xt);
    }
    // Signed unscaled offset: LDUR
    int32_t simm9 = byteOffset & 0x1ff;
    return 0xf8400000 | (static_cast<uint32_t>(simm9) << 12) | (rnum(xn) << 5) | rnum(xt);
}

uint32_t ARM64Encoder::encodeStr(ARM64Reg xt, ARM64Reg xn, int32_t byteOffset) {
    if (byteOffset >= 0 && (byteOffset % 8) == 0 && (byteOffset / 8) <= 4095) {
        uint32_t pimm = static_cast<uint32_t>(byteOffset / 8) & 0xfff;
        return 0xf9000000 | (pimm << 10) | (rnum(xn) << 5) | rnum(xt);
    }
    // Signed unscaled offset: STUR
    int32_t simm9 = byteOffset & 0x1ff;
    return 0xf8000000 | (static_cast<uint32_t>(simm9) << 12) | (rnum(xn) << 5) | rnum(xt);
}

uint32_t ARM64Encoder::encodeAdrp(ARM64Reg rd, int32_t pageOffset) {
    uint32_t imm = static_cast<uint32_t>(pageOffset) & 0x1fffff;
    uint32_t immlo = imm & 3;
    uint32_t immhi = (imm >> 2) & 0x7ffff;
    return 0x90000000 | (immlo << 29) | (immhi << 5) | rnum(rd);
}

uint32_t ARM64Encoder::encodeAddPageoff(ARM64Reg rd, ARM64Reg rn, uint16_t pageoff) {
    return 0x91000000 | ((static_cast<uint32_t>(pageoff) & 0xfff) << 10) | (rnum(rn) << 5) | rnum(rd);
}

EncodedFunction ARM64Encoder::encodeFunction(const std::string& name, const std::vector<ARM64Instruction>& instructions) {
    EncodedFunction result;
    result.name = name;

    // Pass 1: find label offsets in terms of instruction index
    std::unordered_map<std::string, size_t> labelIndices;
    size_t instIndex = 0;
    for (const auto& inst : instructions) {
        if (inst.opcode == ARM64Opcode::Label) {
            labelIndices[inst.symbol] = instIndex;
        } else if (inst.opcode != ARM64Opcode::Comment) {
            instIndex++;
        }
    }

    // Pass 2: encode instructions into bytes
    instIndex = 0;
    for (const auto& inst : instructions) {
        if (inst.opcode == ARM64Opcode::Label || inst.opcode == ARM64Opcode::Comment) {
            continue;
        }

        size_t currentByteOffset = result.code.size();
        uint32_t word = 0;

        switch (inst.opcode) {
            case ARM64Opcode::Ret:
                word = encodeRet(inst.rd);
                break;
            case ARM64Opcode::StpPre:
                word = encodeStpPre(inst.rd, inst.rn, inst.rm, static_cast<int32_t>(inst.imm));
                break;
            case ARM64Opcode::LdpPost:
                word = encodeLdpPost(inst.rd, inst.rn, inst.rm, static_cast<int32_t>(inst.imm));
                break;
            case ARM64Opcode::MovRR:
                word = encodeMovRR(inst.rd, inst.rm);
                break;
            case ARM64Opcode::MovImm:
                word = encodeMovImm(inst.rd, static_cast<uint16_t>(inst.imm));
                break;
            case ARM64Opcode::AddRR:
                word = encodeAddRR(inst.rd, inst.rn, inst.rm);
                break;
            case ARM64Opcode::AddImm:
                word = encodeAddImm(inst.rd, inst.rn, static_cast<uint16_t>(inst.imm));
                break;
            case ARM64Opcode::SubRR:
                word = encodeSubRR(inst.rd, inst.rn, inst.rm);
                break;
            case ARM64Opcode::SubImm:
                word = encodeSubImm(inst.rd, inst.rn, static_cast<uint16_t>(inst.imm));
                break;
            case ARM64Opcode::Mul:
                word = encodeMul(inst.rd, inst.rn, inst.rm);
                break;
            case ARM64Opcode::SDiv:
                word = encodeSDiv(inst.rd, inst.rn, inst.rm);
                break;
            case ARM64Opcode::MSub:
                word = encodeMSub(inst.rd, inst.rn, inst.rm, inst.ra);
                break;
            case ARM64Opcode::CmpRR:
                word = encodeCmpRR(inst.rn, inst.rm);
                break;
            case ARM64Opcode::CmpImm:
                word = encodeCmpImm(inst.rn, static_cast<uint16_t>(inst.imm));
                break;
            case ARM64Opcode::Cset:
                word = encodeCset(inst.rd, inst.cond);
                break;
            case ARM64Opcode::B: {
                auto it = labelIndices.find(inst.symbol);
                int32_t offset = 0;
                if (it != labelIndices.end()) {
                    offset = static_cast<int32_t>(it->second) - static_cast<int32_t>(instIndex);
                }
                word = encodeB(offset);
                break;
            }
            case ARM64Opcode::BCond: {
                auto it = labelIndices.find(inst.symbol);
                int32_t offset = 0;
                if (it != labelIndices.end()) {
                    offset = static_cast<int32_t>(it->second) - static_cast<int32_t>(instIndex);
                }
                word = encodeBCond(inst.cond, offset);
                break;
            }
            case ARM64Opcode::BL: {
                // BL to symbol (relocation needed for linker)
                word = encodeBL(0);
                EncodedRelocation reloc;
                reloc.codeOffset = currentByteOffset;
                reloc.symbol = "_" + inst.symbol;
                reloc.isBranch26 = true;
                result.relocations.push_back(reloc);
                break;
            }
            case ARM64Opcode::LdrOffset:
                word = encodeLdr(inst.rd, inst.rn, static_cast<int32_t>(inst.imm));
                break;
            case ARM64Opcode::StrOffset:
                word = encodeStr(inst.rd, inst.rn, static_cast<int32_t>(inst.imm));
                break;
            case ARM64Opcode::Adrp: {
                word = encodeAdrp(inst.rd, 0);
                EncodedRelocation reloc;
                reloc.codeOffset = currentByteOffset;
                reloc.symbol = inst.symbol;
                reloc.isPage21 = true;
                result.relocations.push_back(reloc);
                break;
            }
            case ARM64Opcode::AddPageoff: {
                word = encodeAddPageoff(inst.rd, inst.rn, 0);
                EncodedRelocation reloc;
                reloc.codeOffset = currentByteOffset;
                reloc.symbol = inst.symbol;
                reloc.isPageoff12 = true;
                result.relocations.push_back(reloc);
                break;
            }
            default:
                break;
        }

        // Append 4 bytes little-endian
        result.code.push_back(static_cast<uint8_t>(word & 0xff));
        result.code.push_back(static_cast<uint8_t>((word >> 8) & 0xff));
        result.code.push_back(static_cast<uint8_t>((word >> 16) & 0xff));
        result.code.push_back(static_cast<uint8_t>((word >> 24) & 0xff));

        instIndex++;
    }

    return result;
}

} // namespace ipar

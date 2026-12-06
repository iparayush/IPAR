#include "ipar/codegen/arm64/ARM64CodeGen.h"
#include <algorithm>

namespace ipar {

ARM64CodeGen::ARM64CodeGen(const IRModule& module)
    : m_module(module) {}

int32_t ARM64CodeGen::getOrAllocSlot(const std::string& regName) {
    auto it = m_stackSlots.find(regName);
    if (it != m_stackSlots.end()) {
        return it->second;
    }
    m_currentFrameOffset += 8;
    int32_t slot = -m_currentFrameOffset;
    m_stackSlots[regName] = slot;
    return slot;
}

void ARM64CodeGen::loadOperandToReg(const IROperand& op, ARM64Reg reg, std::vector<ARM64Instruction>& insts) {
    switch (op.kind) {
        case IROperandKind::ImmInt: {
            ARM64Instruction inst;
            inst.opcode = ARM64Opcode::MovImm;
            inst.rd = reg;
            inst.imm = op.intVal;
            insts.push_back(inst);
            break;
        }
        case IROperandKind::StringRef: {
            ARM64Instruction adrp;
            adrp.opcode = ARM64Opcode::Adrp;
            adrp.rd = reg;
            adrp.symbol = op.strVal;
            insts.push_back(adrp);

            ARM64Instruction add;
            add.opcode = ARM64Opcode::AddPageoff;
            add.rd = reg;
            add.rn = reg;
            add.symbol = op.strVal;
            insts.push_back(add);
            break;
        }
        case IROperandKind::Reg: {
            int32_t slot = getOrAllocSlot(op.strVal);
            ARM64Instruction inst;
            inst.opcode = ARM64Opcode::LdrOffset;
            inst.rd = reg;
            inst.rn = ARM64Reg::X29; // FP
            inst.imm = slot;
            insts.push_back(inst);
            break;
        }
        case IROperandKind::Global: {
            std::string sym = "_ipar_g_" + op.strVal;
            ARM64Instruction adrp;
            adrp.opcode = ARM64Opcode::Adrp;
            adrp.rd = reg;
            adrp.symbol = sym;
            insts.push_back(adrp);

            ARM64Instruction add;
            add.opcode = ARM64Opcode::AddPageoff;
            add.rd = reg;
            add.rn = reg;
            add.symbol = sym;
            insts.push_back(add);

            ARM64Instruction ldr;
            ldr.opcode = ARM64Opcode::LdrOffset;
            ldr.rd = reg;
            ldr.rn = reg;
            ldr.imm = 0;
            insts.push_back(ldr);
            break;
        }
        default:
            break;
    }
}

void ARM64CodeGen::generateFunction(const IRFunction& fn) {
    m_stackSlots.clear();
    m_currentFrameOffset = 0;

    AsmFunction asmFn;
    asmFn.name = fn.name;
    asmFn.isGlobal = true;

    // Scan instructions in advance to allocate stack slots
    for (size_t i = 0; i < fn.params.size() && i < 8; ++i) {
        getOrAllocSlot("%param_" + fn.params[i].first);
    }

    for (const auto& b : fn.blocks) {
        for (const auto& inst : b->instructions) {
            if (!inst->dest.strVal.empty()) {
                getOrAllocSlot(inst->dest.strVal);
            }
        }
    }

    // Align frame size to 16 bytes
    int32_t totalFrameSize = (m_currentFrameOffset + 15) & ~15;

    // Prologue
    {
        ARM64Instruction stp;
        stp.opcode = ARM64Opcode::StpPre;
        stp.rd = ARM64Reg::X29; // FP
        stp.rn = ARM64Reg::X30; // LR
        stp.rm = ARM64Reg::SP;
        stp.imm = -16;
        asmFn.instructions.push_back(stp);

        ARM64Instruction movFp;
        movFp.opcode = ARM64Opcode::MovRR;
        movFp.rd = ARM64Reg::X29;
        movFp.rm = ARM64Reg::SP;
        asmFn.instructions.push_back(movFp);

        if (totalFrameSize > 0) {
            ARM64Instruction subSp;
            subSp.opcode = ARM64Opcode::SubImm;
            subSp.rd = ARM64Reg::SP;
            subSp.rn = ARM64Reg::SP;
            subSp.imm = totalFrameSize;
            asmFn.instructions.push_back(subSp);
        }
    }

    // Store incoming arguments into their parameter slots
    for (size_t i = 0; i < fn.params.size() && i < 8; ++i) {
        int32_t slot = getOrAllocSlot("%param_" + fn.params[i].first);
        ARM64Instruction str;
        str.opcode = ARM64Opcode::StrOffset;
        str.rd = static_cast<ARM64Reg>(static_cast<uint8_t>(ARM64Reg::X0) + i);
        str.rn = ARM64Reg::X29;
        str.imm = slot;
        asmFn.instructions.push_back(str);
    }

    // Process blocks
    for (const auto& b : fn.blocks) {
        std::string blockLabel = "L_" + fn.name + "_" + b->name;
        asmFn.instructions.push_back(ARM64Instruction::makeLabel(blockLabel));

        for (const auto& inst : b->instructions) {
            switch (inst->opcode) {
                case IROpcode::Alloca: {
                    // Pre-allocated in stack frame
                    break;
                }
                case IROpcode::Store: {
                    // inst->operands[0] = value, inst->operands[1] = destination ptr
                    loadOperandToReg(inst->operands[0], ARM64Reg::X9, asmFn.instructions);

                    if (inst->operands[1].kind == IROperandKind::Global) {
                        std::string sym = "_ipar_g_" + inst->operands[1].strVal;
                        ARM64Instruction adrp;
                        adrp.opcode = ARM64Opcode::Adrp;
                        adrp.rd = ARM64Reg::X11;
                        adrp.symbol = sym;
                        asmFn.instructions.push_back(adrp);

                        ARM64Instruction add;
                        add.opcode = ARM64Opcode::AddPageoff;
                        add.rd = ARM64Reg::X11;
                        add.rn = ARM64Reg::X11;
                        add.symbol = sym;
                        asmFn.instructions.push_back(add);

                        ARM64Instruction str;
                        str.opcode = ARM64Opcode::StrOffset;
                        str.rd = ARM64Reg::X9;
                        str.rn = ARM64Reg::X11;
                        str.imm = 0;
                        asmFn.instructions.push_back(str);
                    } else {
                        int32_t slot = getOrAllocSlot(inst->operands[1].strVal);
                        ARM64Instruction str;
                        str.opcode = ARM64Opcode::StrOffset;
                        str.rd = ARM64Reg::X9;
                        str.rn = ARM64Reg::X29;
                        str.imm = slot;
                        asmFn.instructions.push_back(str);
                    }
                    break;
                }
                case IROpcode::Load: {
                    // inst->dest = load inst->operands[0]
                    if (inst->operands[0].kind == IROperandKind::Global) {
                        std::string sym = "_ipar_g_" + inst->operands[0].strVal;
                        ARM64Instruction adrp;
                        adrp.opcode = ARM64Opcode::Adrp;
                        adrp.rd = ARM64Reg::X9;
                        adrp.symbol = sym;
                        asmFn.instructions.push_back(adrp);

                        ARM64Instruction add;
                        add.opcode = ARM64Opcode::AddPageoff;
                        add.rd = ARM64Reg::X9;
                        add.rn = ARM64Reg::X9;
                        add.symbol = sym;
                        asmFn.instructions.push_back(add);

                        ARM64Instruction ldr;
                        ldr.opcode = ARM64Opcode::LdrOffset;
                        ldr.rd = ARM64Reg::X9;
                        ldr.rn = ARM64Reg::X9;
                        ldr.imm = 0;
                        asmFn.instructions.push_back(ldr);
                    } else {
                        int32_t srcSlot = getOrAllocSlot(inst->operands[0].strVal);
                        ARM64Instruction ldr;
                        ldr.opcode = ARM64Opcode::LdrOffset;
                        ldr.rd = ARM64Reg::X9;
                        ldr.rn = ARM64Reg::X29;
                        ldr.imm = srcSlot;
                        asmFn.instructions.push_back(ldr);
                    }

                    int32_t dstSlot = getOrAllocSlot(inst->dest.strVal);
                    ARM64Instruction str;
                    str.opcode = ARM64Opcode::StrOffset;
                    str.rd = ARM64Reg::X9;
                    str.rn = ARM64Reg::X29;
                    str.imm = dstSlot;
                    asmFn.instructions.push_back(str);
                    break;
                }
                case IROpcode::Add:
                case IROpcode::Sub:
                case IROpcode::Mul:
                case IROpcode::SDiv:
                case IROpcode::SRem:
                case IROpcode::Eq:
                case IROpcode::Ne:
                case IROpcode::Lt:
                case IROpcode::Le:
                case IROpcode::Gt:
                case IROpcode::Ge:
                case IROpcode::And:
                case IROpcode::Or: {
                    loadOperandToReg(inst->operands[0], ARM64Reg::X9, asmFn.instructions);
                    loadOperandToReg(inst->operands[1], ARM64Reg::X10, asmFn.instructions);

                    ARM64Instruction opInst;
                    switch (inst->opcode) {
                        case IROpcode::Add:
                            opInst.opcode = ARM64Opcode::AddRR;
                            opInst.rd = ARM64Reg::X9;
                            opInst.rn = ARM64Reg::X9;
                            opInst.rm = ARM64Reg::X10;
                            asmFn.instructions.push_back(opInst);
                            break;
                        case IROpcode::Sub:
                            opInst.opcode = ARM64Opcode::SubRR;
                            opInst.rd = ARM64Reg::X9;
                            opInst.rn = ARM64Reg::X9;
                            opInst.rm = ARM64Reg::X10;
                            asmFn.instructions.push_back(opInst);
                            break;
                        case IROpcode::Mul:
                            opInst.opcode = ARM64Opcode::Mul;
                            opInst.rd = ARM64Reg::X9;
                            opInst.rn = ARM64Reg::X9;
                            opInst.rm = ARM64Reg::X10;
                            asmFn.instructions.push_back(opInst);
                            break;
                        case IROpcode::SDiv:
                            opInst.opcode = ARM64Opcode::SDiv;
                            opInst.rd = ARM64Reg::X9;
                            opInst.rn = ARM64Reg::X9;
                            opInst.rm = ARM64Reg::X10;
                            asmFn.instructions.push_back(opInst);
                            break;
                        case IROpcode::SRem: {
                            // X11 = X9 / X10
                            ARM64Instruction sdiv;
                            sdiv.opcode = ARM64Opcode::SDiv;
                            sdiv.rd = ARM64Reg::X11;
                            sdiv.rn = ARM64Reg::X9;
                            sdiv.rm = ARM64Reg::X10;
                            asmFn.instructions.push_back(sdiv);

                            // X9 = X9 - (X11 * X10)
                            ARM64Instruction msub;
                            msub.opcode = ARM64Opcode::MSub;
                            msub.rd = ARM64Reg::X9;
                            msub.rn = ARM64Reg::X11;
                            msub.rm = ARM64Reg::X10;
                            msub.ra = ARM64Reg::X9;
                            asmFn.instructions.push_back(msub);
                            break;
                        }
                        case IROpcode::Eq:
                        case IROpcode::Ne:
                        case IROpcode::Lt:
                        case IROpcode::Le:
                        case IROpcode::Gt:
                        case IROpcode::Ge: {
                            ARM64Instruction cmp;
                            cmp.opcode = ARM64Opcode::CmpRR;
                            cmp.rn = ARM64Reg::X9;
                            cmp.rm = ARM64Reg::X10;
                            asmFn.instructions.push_back(cmp);

                            ARM64Instruction cset;
                            cset.opcode = ARM64Opcode::Cset;
                            cset.rd = ARM64Reg::X9;
                            if (inst->opcode == IROpcode::Eq) cset.cond = ARM64Cond::EQ;
                            else if (inst->opcode == IROpcode::Ne) cset.cond = ARM64Cond::NE;
                            else if (inst->opcode == IROpcode::Lt) cset.cond = ARM64Cond::LT;
                            else if (inst->opcode == IROpcode::Le) cset.cond = ARM64Cond::LE;
                            else if (inst->opcode == IROpcode::Gt) cset.cond = ARM64Cond::GT;
                            else if (inst->opcode == IROpcode::Ge) cset.cond = ARM64Cond::GE;
                            asmFn.instructions.push_back(cset);
                            break;
                        }
                        case IROpcode::And:
                            // Bitwise and for booleans
                            opInst.opcode = ARM64Opcode::Mul; // For 0/1, mul acts as logical AND
                            opInst.rd = ARM64Reg::X9;
                            opInst.rn = ARM64Reg::X9;
                            opInst.rm = ARM64Reg::X10;
                            asmFn.instructions.push_back(opInst);
                            break;
                        case IROpcode::Or:
                            opInst.opcode = ARM64Opcode::AddRR;
                            opInst.rd = ARM64Reg::X9;
                            opInst.rn = ARM64Reg::X9;
                            opInst.rm = ARM64Reg::X10;
                            asmFn.instructions.push_back(opInst);
                            // normalize to 1 if > 0
                            {
                                ARM64Instruction cmp;
                                cmp.opcode = ARM64Opcode::CmpImm;
                                cmp.rn = ARM64Reg::X9;
                                cmp.imm = 0;
                                asmFn.instructions.push_back(cmp);

                                ARM64Instruction cset;
                                cset.opcode = ARM64Opcode::Cset;
                                cset.rd = ARM64Reg::X9;
                                cset.cond = ARM64Cond::NE;
                                asmFn.instructions.push_back(cset);
                            }
                            break;
                        default:
                            break;
                    }

                    int32_t dstSlot = getOrAllocSlot(inst->dest.strVal);
                    ARM64Instruction str;
                    str.opcode = ARM64Opcode::StrOffset;
                    str.rd = ARM64Reg::X9;
                    str.rn = ARM64Reg::X29;
                    str.imm = dstSlot;
                    asmFn.instructions.push_back(str);
                    break;
                }
                case IROpcode::Neg: {
                    loadOperandToReg(inst->operands[0], ARM64Reg::X9, asmFn.instructions);

                    ARM64Instruction sub;
                    sub.opcode = ARM64Opcode::SubRR;
                    sub.rd = ARM64Reg::X9;
                    sub.rn = ARM64Reg::XZR;
                    sub.rm = ARM64Reg::X9;
                    asmFn.instructions.push_back(sub);

                    int32_t dstSlot = getOrAllocSlot(inst->dest.strVal);
                    ARM64Instruction str;
                    str.opcode = ARM64Opcode::StrOffset;
                    str.rd = ARM64Reg::X9;
                    str.rn = ARM64Reg::X29;
                    str.imm = dstSlot;
                    asmFn.instructions.push_back(str);
                    break;
                }
                case IROpcode::Not: {
                    loadOperandToReg(inst->operands[0], ARM64Reg::X9, asmFn.instructions);

                    ARM64Instruction cmp;
                    cmp.opcode = ARM64Opcode::CmpImm;
                    cmp.rn = ARM64Reg::X9;
                    cmp.imm = 0;
                    asmFn.instructions.push_back(cmp);

                    ARM64Instruction cset;
                    cset.opcode = ARM64Opcode::Cset;
                    cset.rd = ARM64Reg::X9;
                    cset.cond = ARM64Cond::EQ;
                    asmFn.instructions.push_back(cset);

                    int32_t dstSlot = getOrAllocSlot(inst->dest.strVal);
                    ARM64Instruction str;
                    str.opcode = ARM64Opcode::StrOffset;
                    str.rd = ARM64Reg::X9;
                    str.rn = ARM64Reg::X29;
                    str.imm = dstSlot;
                    asmFn.instructions.push_back(str);
                    break;
                }
                case IROpcode::Call: {
                    for (size_t i = 0; i < inst->operands.size() && i < 8; ++i) {
                        ARM64Reg argReg = static_cast<ARM64Reg>(static_cast<uint8_t>(ARM64Reg::X0) + i);
                        loadOperandToReg(inst->operands[i], argReg, asmFn.instructions);
                    }

                    ARM64Instruction bl;
                    bl.opcode = ARM64Opcode::BL;
                    bl.symbol = inst->callee;
                    asmFn.instructions.push_back(bl);

                    if (!inst->dest.strVal.empty()) {
                        int32_t dstSlot = getOrAllocSlot(inst->dest.strVal);
                        ARM64Instruction str;
                        str.opcode = ARM64Opcode::StrOffset;
                        str.rd = ARM64Reg::X0;
                        str.rn = ARM64Reg::X29;
                        str.imm = dstSlot;
                        asmFn.instructions.push_back(str);
                    }
                    break;
                }
                case IROpcode::Br: {
                    ARM64Instruction b;
                    b.opcode = ARM64Opcode::B;
                    b.symbol = "L_" + fn.name + "_" + inst->operands[0].strVal;
                    asmFn.instructions.push_back(b);
                    break;
                }
                case IROpcode::CondBr: {
                    loadOperandToReg(inst->operands[0], ARM64Reg::X9, asmFn.instructions);

                    ARM64Instruction cmp;
                    cmp.opcode = ARM64Opcode::CmpImm;
                    cmp.rn = ARM64Reg::X9;
                    cmp.imm = 0;
                    asmFn.instructions.push_back(cmp);

                    ARM64Instruction bcond;
                    bcond.opcode = ARM64Opcode::BCond;
                    bcond.cond = ARM64Cond::NE;
                    bcond.symbol = "L_" + fn.name + "_" + inst->operands[1].strVal;
                    asmFn.instructions.push_back(bcond);

                    ARM64Instruction b;
                    b.opcode = ARM64Opcode::B;
                    b.symbol = "L_" + fn.name + "_" + inst->operands[2].strVal;
                    asmFn.instructions.push_back(b);
                    break;
                }
                case IROpcode::Ret: {
                    if (!inst->operands.empty()) {
                        loadOperandToReg(inst->operands[0], ARM64Reg::X0, asmFn.instructions);
                    } else if (fn.name == "main") {
                        // main returns 0 by default
                        ARM64Instruction mov0;
                        mov0.opcode = ARM64Opcode::MovImm;
                        mov0.rd = ARM64Reg::X0;
                        mov0.imm = 0;
                        asmFn.instructions.push_back(mov0);
                    }

                    // Epilogue
                    ARM64Instruction movSp;
                    movSp.opcode = ARM64Opcode::MovRR;
                    movSp.rd = ARM64Reg::SP;
                    movSp.rm = ARM64Reg::X29;
                    asmFn.instructions.push_back(movSp);

                    ARM64Instruction ldp;
                    ldp.opcode = ARM64Opcode::LdpPost;
                    ldp.rd = ARM64Reg::X29;
                    ldp.rn = ARM64Reg::X30;
                    ldp.rm = ARM64Reg::SP;
                    ldp.imm = 16;
                    asmFn.instructions.push_back(ldp);

                    asmFn.instructions.push_back(ARM64Instruction::makeRet());
                    break;
                }
                default:
                    break;
            }
        }
    }

    m_functions.push_back(std::move(asmFn));
}

void ARM64CodeGen::generate() {
    m_functions.clear();
    m_strings.clear();
    m_globals.clear();

    for (const auto& sc : m_module.strings) {
        m_strings.push_back({sc.label, sc.content});
    }

    for (const auto& g : m_module.globals) {
        AsmGlobal ag;
        ag.name = g.name;
        if (g.hasConstInit) {
            if (g.init.kind == IROperandKind::StringRef) {
                ag.isStringRef = true;
                ag.strLabel = g.init.strVal;
            } else if (g.init.kind == IROperandKind::ImmInt) {
                ag.intVal = g.init.intVal;
            }
        }
        m_globals.push_back(std::move(ag));
    }

    for (const auto& fn : m_module.functions) {
        generateFunction(*fn);
    }
}

} // namespace ipar

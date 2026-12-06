#pragma once

#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <string_view>

namespace ipar {

enum class IRType {
    Void,
    I64,
    F64,
    I1,
    Ptr
};

std::string_view irTypeToString(IRType type);

enum class IROperandKind {
    ImmInt,
    ImmFloat,
    StringRef,
    Reg,
    Global,
    Label
};

struct IROperand {
    IROperandKind kind;
    int64_t intVal{0};
    double floatVal{0.0};
    std::string strVal; // Name of register, label, or string literal label

    static IROperand makeImmInt(int64_t v) {
        IROperand op;
        op.kind = IROperandKind::ImmInt;
        op.intVal = v;
        return op;
    }

    static IROperand makeImmFloat(double v) {
        IROperand op;
        op.kind = IROperandKind::ImmFloat;
        op.floatVal = v;
        return op;
    }

    static IROperand makeStringRef(std::string label) {
        IROperand op;
        op.kind = IROperandKind::StringRef;
        op.strVal = std::move(label);
        return op;
    }

    static IROperand makeReg(std::string name) {
        IROperand op;
        op.kind = IROperandKind::Reg;
        op.strVal = std::move(name);
        return op;
    }

    static IROperand makeGlobal(std::string name) {
        IROperand op;
        op.kind = IROperandKind::Global;
        op.strVal = std::move(name);
        return op;
    }

    static IROperand makeLabel(std::string name) {
        IROperand op;
        op.kind = IROperandKind::Label;
        op.strVal = std::move(name);
        return op;
    }

    std::string toString() const;
};

enum class IROpcode {
    Alloca,
    Load,
    Store,
    Add,
    Sub,
    Mul,
    SDiv,
    SRem,
    Eq,
    Ne,
    Lt,
    Le,
    Gt,
    Ge,
    And,
    Or,
    Neg,
    Not,
    Call,
    Br,
    CondBr,
    Ret,
    LabelDef
};

std::string_view irOpcodeToString(IROpcode op);

struct IRInstruction {
    IROpcode opcode;
    IRType type{IRType::I64};
    IROperand dest;
    std::vector<IROperand> operands;
    std::string callee; // For Call instruction

    virtual ~IRInstruction() = default;
    virtual std::string toString() const;
};

struct IRBasicBlock {
    std::string name;
    std::vector<std::unique_ptr<IRInstruction>> instructions;

    explicit IRBasicBlock(std::string n) : name(std::move(n)) {}
};

struct IRFunction {
    std::string name;
    IRType returnType{IRType::Void};
    std::vector<std::pair<std::string, IRType>> params;
    std::vector<std::unique_ptr<IRBasicBlock>> blocks;

    IRBasicBlock* getOrCreateBlock(const std::string& blockName);
};

struct IRStringConstant {
    std::string label;
    std::string content;
};

struct IRGlobal {
    std::string name;
    IRType type{IRType::I64};
    bool hasConstInit{false};
    IROperand init;
};

struct IRModule {
    std::vector<IRStringConstant> strings;
    std::vector<IRGlobal> globals;
    std::vector<std::unique_ptr<IRFunction>> functions;

    std::string addStringConstant(const std::string& str);
    void print(std::ostream& os) const;
};

} // namespace ipar

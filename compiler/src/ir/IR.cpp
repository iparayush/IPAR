#include "ipar/ir/IR.h"
#include <sstream>

namespace ipar {

std::string_view irTypeToString(IRType type) {
    switch (type) {
        case IRType::Void: return "void";
        case IRType::I64: return "i64";
        case IRType::F64: return "f64";
        case IRType::I1: return "i1";
        case IRType::Ptr: return "ptr";
    }
    return "unknown";
}

std::string IROperand::toString() const {
    switch (kind) {
        case IROperandKind::ImmInt: return std::to_string(intVal);
        case IROperandKind::ImmFloat: return std::to_string(floatVal);
        case IROperandKind::StringRef: return strVal;
        case IROperandKind::Reg: return strVal;
        case IROperandKind::Global: return "@" + strVal;
        case IROperandKind::Label: return strVal;
    }
    return "?";
}

std::string_view irOpcodeToString(IROpcode op) {
    switch (op) {
        case IROpcode::Alloca: return "alloca";
        case IROpcode::Load: return "load";
        case IROpcode::Store: return "store";
        case IROpcode::Add: return "add";
        case IROpcode::Sub: return "sub";
        case IROpcode::Mul: return "mul";
        case IROpcode::SDiv: return "sdiv";
        case IROpcode::SRem: return "srem";
        case IROpcode::Eq: return "eq";
        case IROpcode::Ne: return "ne";
        case IROpcode::Lt: return "lt";
        case IROpcode::Le: return "le";
        case IROpcode::Gt: return "gt";
        case IROpcode::Ge: return "ge";
        case IROpcode::And: return "and";
        case IROpcode::Or: return "or";
        case IROpcode::Neg: return "neg";
        case IROpcode::Not: return "not";
        case IROpcode::Call: return "call";
        case IROpcode::Br: return "br";
        case IROpcode::CondBr: return "cbr";
        case IROpcode::Ret: return "ret";
        case IROpcode::LabelDef: return "label";
    }
    return "?";
}

std::string IRInstruction::toString() const {
    std::ostringstream ss;
    if (opcode == IROpcode::LabelDef) {
        ss << operands[0].strVal << ":";
        return ss.str();
    }

    ss << "    ";
    if (!dest.strVal.empty()) {
        ss << dest.strVal << " = ";
    }

    ss << irOpcodeToString(opcode) << " " << irTypeToString(type);

    if (opcode == IROpcode::Call) {
        ss << " @" << callee << "(";
        for (size_t i = 0; i < operands.size(); ++i) {
            if (i > 0) ss << ", ";
            ss << operands[i].toString();
        }
        ss << ")";
    } else if (opcode == IROpcode::CondBr) {
        ss << " " << operands[0].toString() << ", label %" << operands[1].toString()
           << ", label %" << operands[2].toString();
    } else if (opcode == IROpcode::Br) {
        ss << " label %" << operands[0].toString();
    } else {
        for (size_t i = 0; i < operands.size(); ++i) {
            ss << (i == 0 ? " " : ", ") << operands[i].toString();
        }
    }

    return ss.str();
}

IRBasicBlock* IRFunction::getOrCreateBlock(const std::string& blockName) {
    for (auto& b : blocks) {
        if (b->name == blockName) return b.get();
    }
    blocks.push_back(std::make_unique<IRBasicBlock>(blockName));
    return blocks.back().get();
}

std::string IRModule::addStringConstant(const std::string& str) {
    for (const auto& sc : strings) {
        if (sc.content == str) return sc.label;
    }
    std::string lbl = "l_.str." + std::to_string(strings.size());
    strings.push_back({lbl, str});
    return lbl;
}

void IRModule::print(std::ostream& os) const {
    os << "; IPAR Intermediate Representation\n";
    os << "; Target-independent IR\n\n";

    if (!strings.empty()) {
        os << "; String Literals\n";
        for (const auto& sc : strings) {
            os << sc.label << " = string \"";
            for (char c : sc.content) {
                if (c == '\n') os << "\\n";
                else if (c == '\t') os << "\\t";
                else if (c == '\r') os << "\\r";
                else if (c == '\"') os << "\\\"";
                else if (c == '\\') os << "\\\\";
                else os << c;
            }
            os << "\"\n";
        }
        os << "\n";
    }

    if (!globals.empty()) {
        os << "; Globals\n";
        for (const auto& g : globals) {
            os << "global @" << g.name << ": " << irTypeToString(g.type);
            if (g.hasConstInit) {
                os << " = " << g.init.toString();
            }
            os << "\n";
        }
        os << "\n";
    }

    for (const auto& fn : functions) {
        os << "function @" << fn->name << "(";
        for (size_t i = 0; i < fn->params.size(); ++i) {
            if (i > 0) os << ", ";
            os << fn->params[i].first << ": " << irTypeToString(fn->params[i].second);
        }
        os << ") -> " << irTypeToString(fn->returnType) << " {\n";

        for (const auto& b : fn->blocks) {
            os << b->name << ":\n";
            for (const auto& inst : b->instructions) {
                os << inst->toString() << "\n";
            }
        }
        os << "}\n\n";
    }
}

} // namespace ipar

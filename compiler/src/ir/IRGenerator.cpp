#include "ipar/ir/IRGenerator.h"

namespace ipar {

IRGenerator::IRGenerator(DiagnosticEngine& diag)
    : m_diag(diag) {
    pushEnv();
}

void IRGenerator::pushEnv() {
    auto newEnv = std::make_shared<Env>();
    newEnv->parent = m_env;
    m_env = newEnv;
}

void IRGenerator::popEnv() {
    if (m_env) {
        m_env = m_env->parent;
    }
}

void IRGenerator::defineVar(const std::string& name, IROperand ptr) {
    if (m_env) {
        m_env->vars[name] = ptr;
    }
}

IROperand IRGenerator::lookupVar(const std::string& name) const {
    auto curr = m_env;
    while (curr) {
        auto it = curr->vars.find(name);
        if (it != curr->vars.end()) {
            return it->second;
        }
        curr = curr->parent;
    }
    return IROperand::makeReg("%undefined");
}

std::string IRGenerator::newReg() {
    return "%r" + std::to_string(m_regCounter++);
}

std::string IRGenerator::newLabel(const std::string& prefix) {
    return prefix + "_" + std::to_string(m_labelCounter++);
}

void IRGenerator::emit(std::unique_ptr<IRInstruction> inst) {
    if (!m_currentBlock) return;
    if (!m_currentBlock->instructions.empty()) {
        IROpcode lastOp = m_currentBlock->instructions.back()->opcode;
        if (lastOp == IROpcode::Br || lastOp == IROpcode::CondBr || lastOp == IROpcode::Ret) {
            return;
        }
    }
    m_currentBlock->instructions.push_back(std::move(inst));
}

void IRGenerator::emitAlloca(const std::string& regName, IRType type) {
    auto allocaInst = std::make_unique<IRInstruction>();
    allocaInst->opcode = IROpcode::Alloca;
    allocaInst->type = type;
    allocaInst->dest = IROperand::makeReg(regName);

    if (m_currentFunction && !m_currentFunction->blocks.empty()) {
        auto& entryInsts = m_currentFunction->blocks[0]->instructions;
        auto it = entryInsts.begin();
        while (it != entryInsts.end() && (*it)->opcode == IROpcode::Alloca) {
            ++it;
        }
        entryInsts.insert(it, std::move(allocaInst));
    } else {
        emit(std::move(allocaInst));
    }
}

void IRGenerator::setBlock(IRBasicBlock* block) {
    m_currentBlock = block;
}

IRType IRGenerator::astTypeToIRType(const Type* type) const {
    if (!type) return IRType::I64;
    switch (type->kind) {
        case TypeKind::Void: return IRType::Void;
        case TypeKind::Int: return IRType::I64;
        case TypeKind::Float: return IRType::F64;
        case TypeKind::Bool: return IRType::I1;
        case TypeKind::String: return IRType::Ptr;
        case TypeKind::Char: return IRType::I64;
        case TypeKind::Array: return IRType::Ptr;
        case TypeKind::Struct: return IRType::Ptr;
        case TypeKind::Custom: return IRType::Ptr;
    }
    return IRType::I64;
}

std::unique_ptr<IRModule> IRGenerator::generate(Program& program) {
    m_module = std::make_unique<IRModule>();
    m_pendingGlobalInits.clear();
    m_structFieldCounts.clear();

    for (auto& st : program.structs) {
        m_structFieldCounts[st->name] = st->fields.size();
    }

    for (auto& g : program.globals) {
        IRType gType = astTypeToIRType(
            g->declaredType ? g->declaredType.get()
                            : (g->initializer && g->initializer->inferredType ? g->initializer->inferredType.get() : nullptr));

        IRGlobal irG;
        irG.name = g->name;
        irG.type = gType;

        if (g->initializer) {
            if (auto* lit = dynamic_cast<IntLiteralExpr*>(g->initializer.get())) {
                irG.hasConstInit = true;
                irG.init = IROperand::makeImmInt(lit->value);
            } else if (auto* lit = dynamic_cast<FloatLiteralExpr*>(g->initializer.get())) {
                irG.hasConstInit = true;
                irG.init = IROperand::makeImmFloat(lit->value);
            } else if (auto* lit = dynamic_cast<BoolLiteralExpr*>(g->initializer.get())) {
                irG.hasConstInit = true;
                irG.init = IROperand::makeImmInt(lit->value ? 1 : 0);
            } else if (auto* lit = dynamic_cast<CharLiteralExpr*>(g->initializer.get())) {
                irG.hasConstInit = true;
                irG.init = IROperand::makeImmInt(static_cast<int64_t>(lit->value));
            } else if (auto* lit = dynamic_cast<StringLiteralExpr*>(g->initializer.get())) {
                irG.hasConstInit = true;
                std::string label = m_module->addStringConstant(lit->value);
                irG.init = IROperand::makeStringRef(label);
            } else {
                m_pendingGlobalInits.push_back(g.get());
            }
        }

        m_module->globals.push_back(std::move(irG));
        defineVar(g->name, IROperand::makeGlobal(g->name));
    }

    for (auto& fn : program.functions) {
        fn->accept(*this);
    }

    return std::move(m_module);
}

void IRGenerator::visit(IntLiteralExpr& node) {
    m_lastValue = IROperand::makeImmInt(node.value);
}

void IRGenerator::visit(FloatLiteralExpr& node) {
    m_lastValue = IROperand::makeImmFloat(node.value);
}

void IRGenerator::visit(BoolLiteralExpr& node) {
    m_lastValue = IROperand::makeImmInt(node.value ? 1 : 0);
}

void IRGenerator::visit(StringLiteralExpr& node) {
    std::string label = m_module->addStringConstant(node.value);
    m_lastValue = IROperand::makeStringRef(label);
}

void IRGenerator::visit(CharLiteralExpr& node) {
    m_lastValue = IROperand::makeImmInt(static_cast<int64_t>(node.value));
}

void IRGenerator::visit(IdentifierExpr& node) {
    IROperand varPtr = lookupVar(node.name);
    std::string dst = newReg();
    auto inst = std::make_unique<IRInstruction>();
    inst->opcode = IROpcode::Load;
    inst->type = astTypeToIRType(node.inferredType.get());
    inst->dest = IROperand::makeReg(dst);
    inst->operands = {varPtr};
    emit(std::move(inst));
    m_lastValue = IROperand::makeReg(dst);
}

void IRGenerator::visit(BinaryExpr& node) {
    if (node.op == BinaryOp::And || node.op == BinaryOp::Or) {
        std::string resPtr = "%sc_res_" + std::to_string(m_regCounter++);
        emitAlloca(resPtr, IRType::I1);

        node.lhs->accept(*this);
        IROperand lhsVal = m_lastValue;

        std::string rhsLbl = newLabel("L_sc_rhs");
        std::string shortLbl = newLabel("L_sc_short");
        std::string endLbl = newLabel("L_sc_end");

        auto cbr = std::make_unique<IRInstruction>();
        cbr->opcode = IROpcode::CondBr;
        if (node.op == BinaryOp::And) {
            cbr->operands = {lhsVal, IROperand::makeLabel(rhsLbl), IROperand::makeLabel(shortLbl)};
        } else {
            cbr->operands = {lhsVal, IROperand::makeLabel(shortLbl), IROperand::makeLabel(rhsLbl)};
        }
        emit(std::move(cbr));

        // Short-circuit branch
        auto shortBlock = m_currentFunction->getOrCreateBlock(shortLbl);
        setBlock(shortBlock);
        auto shortStore = std::make_unique<IRInstruction>();
        shortStore->opcode = IROpcode::Store;
        shortStore->type = IRType::I1;
        shortStore->operands = {IROperand::makeImmInt(node.op == BinaryOp::And ? 0 : 1), IROperand::makeReg(resPtr)};
        emit(std::move(shortStore));
        auto brFromShort = std::make_unique<IRInstruction>();
        brFromShort->opcode = IROpcode::Br;
        brFromShort->operands = {IROperand::makeLabel(endLbl)};
        emit(std::move(brFromShort));

        // RHS evaluation branch
        auto rhsBlock = m_currentFunction->getOrCreateBlock(rhsLbl);
        setBlock(rhsBlock);
        node.rhs->accept(*this);
        IROperand rhsVal = m_lastValue;
        auto rhsStore = std::make_unique<IRInstruction>();
        rhsStore->opcode = IROpcode::Store;
        rhsStore->type = IRType::I1;
        rhsStore->operands = {rhsVal, IROperand::makeReg(resPtr)};
        emit(std::move(rhsStore));
        auto brFromRhs = std::make_unique<IRInstruction>();
        brFromRhs->opcode = IROpcode::Br;
        brFromRhs->operands = {IROperand::makeLabel(endLbl)};
        emit(std::move(brFromRhs));

        // Merge & load result
        auto endBlock = m_currentFunction->getOrCreateBlock(endLbl);
        setBlock(endBlock);
        std::string dst = newReg();
        auto loadRes = std::make_unique<IRInstruction>();
        loadRes->opcode = IROpcode::Load;
        loadRes->type = IRType::I1;
        loadRes->dest = IROperand::makeReg(dst);
        loadRes->operands = {IROperand::makeReg(resPtr)};
        emit(std::move(loadRes));
        m_lastValue = IROperand::makeReg(dst);
        return;
    }

    node.lhs->accept(*this);
    IROperand lhsVal = m_lastValue;

    node.rhs->accept(*this);
    IROperand rhsVal = m_lastValue;

    bool isStringOp = (node.lhs->inferredType && node.lhs->inferredType->isString() &&
                       node.rhs->inferredType && node.rhs->inferredType->isString());

    if (isStringOp && node.op == BinaryOp::Add) {
        std::string dst = newReg();
        auto call = std::make_unique<IRInstruction>();
        call->opcode = IROpcode::Call;
        call->callee = "ipar_str_concat";
        call->type = IRType::Ptr;
        call->dest = IROperand::makeReg(dst);
        call->operands = {lhsVal, rhsVal};
        emit(std::move(call));
        m_lastValue = IROperand::makeReg(dst);
        return;
    }

    if (isStringOp && (node.op == BinaryOp::Equal || node.op == BinaryOp::NotEqual)) {
        std::string eqReg = newReg();
        auto call = std::make_unique<IRInstruction>();
        call->opcode = IROpcode::Call;
        call->callee = "ipar_str_eq";
        call->type = IRType::I64;
        call->dest = IROperand::makeReg(eqReg);
        call->operands = {lhsVal, rhsVal};
        emit(std::move(call));

        std::string dst = newReg();
        auto cmp = std::make_unique<IRInstruction>();
        cmp->opcode = IROpcode::Eq;
        cmp->type = IRType::I1;
        cmp->dest = IROperand::makeReg(dst);
        cmp->operands = {IROperand::makeReg(eqReg),
                         IROperand::makeImmInt(node.op == BinaryOp::Equal ? 1 : 0)};
        emit(std::move(cmp));
        m_lastValue = IROperand::makeReg(dst);
        return;
    }

    if (isStringOp && (node.op == BinaryOp::Less || node.op == BinaryOp::Greater ||
                       node.op == BinaryOp::LessEqual || node.op == BinaryOp::GreaterEqual)) {
        std::string cmpReg = newReg();
        auto call = std::make_unique<IRInstruction>();
        call->opcode = IROpcode::Call;
        call->callee = "ipar_str_cmp";
        call->type = IRType::I64;
        call->dest = IROperand::makeReg(cmpReg);
        call->operands = {lhsVal, rhsVal};
        emit(std::move(call));

        std::string dst = newReg();
        auto cmp = std::make_unique<IRInstruction>();
        switch (node.op) {
            case BinaryOp::Less: cmp->opcode = IROpcode::Lt; break;
            case BinaryOp::Greater: cmp->opcode = IROpcode::Gt; break;
            case BinaryOp::LessEqual: cmp->opcode = IROpcode::Le; break;
            case BinaryOp::GreaterEqual: cmp->opcode = IROpcode::Ge; break;
            default: cmp->opcode = IROpcode::Eq; break;
        }
        cmp->type = IRType::I1;
        cmp->dest = IROperand::makeReg(dst);
        cmp->operands = {IROperand::makeReg(cmpReg), IROperand::makeImmInt(0)};
        emit(std::move(cmp));
        m_lastValue = IROperand::makeReg(dst);
        return;
    }

    std::string dst = newReg();
    auto inst = std::make_unique<IRInstruction>();
    inst->dest = IROperand::makeReg(dst);
    inst->type = astTypeToIRType(node.inferredType.get());

    switch (node.op) {
        case BinaryOp::Add: inst->opcode = IROpcode::Add; break;
        case BinaryOp::Sub: inst->opcode = IROpcode::Sub; break;
        case BinaryOp::Mul: inst->opcode = IROpcode::Mul; break;
        case BinaryOp::Div: inst->opcode = IROpcode::SDiv; break;
        case BinaryOp::Mod: inst->opcode = IROpcode::SRem; break;
        case BinaryOp::Equal: inst->opcode = IROpcode::Eq; break;
        case BinaryOp::NotEqual: inst->opcode = IROpcode::Ne; break;
        case BinaryOp::Less: inst->opcode = IROpcode::Lt; break;
        case BinaryOp::Greater: inst->opcode = IROpcode::Gt; break;
        case BinaryOp::LessEqual: inst->opcode = IROpcode::Le; break;
        case BinaryOp::GreaterEqual: inst->opcode = IROpcode::Ge; break;
        case BinaryOp::And: inst->opcode = IROpcode::And; break;
        case BinaryOp::Or: inst->opcode = IROpcode::Or; break;
    }

    inst->operands = {lhsVal, rhsVal};
    emit(std::move(inst));
    m_lastValue = IROperand::makeReg(dst);
}

void IRGenerator::visit(UnaryExpr& node) {
    node.operand->accept(*this);
    IROperand opnd = m_lastValue;

    std::string dst = newReg();
    auto inst = std::make_unique<IRInstruction>();
    inst->dest = IROperand::makeReg(dst);
    inst->type = astTypeToIRType(node.inferredType.get());

    if (node.op == UnaryOp::Neg) {
        inst->opcode = IROpcode::Neg;
    } else {
        inst->opcode = IROpcode::Not;
    }

    inst->operands = {opnd};
    emit(std::move(inst));
    m_lastValue = IROperand::makeReg(dst);
}

void IRGenerator::visit(CallExpr& node) {
    std::vector<IROperand> argVals;
    for (auto& arg : node.args) {
        arg->accept(*this);
        argVals.push_back(m_lastValue);
    }

    std::string targetCallee = node.callee;

    // Check for builtin mappings
    if (node.callee == "print") {
        if (!node.args.empty() && node.args[0]->inferredType) {
            auto t = node.args[0]->inferredType;
            if (t->isString()) targetCallee = "print_string";
            else if (t->isInt()) targetCallee = "print_int";
            else if (t->isBool()) targetCallee = "print_bool";
            else if (t->isFloat()) targetCallee = "print_float";
            else if (t->isChar()) targetCallee = "print_char";
        }
    } else if (node.callee == "println" || node.callee == "Show") {
        if (node.args.empty()) {
            targetCallee = "println_newline";
        } else if (node.args[0]->inferredType) {
            auto t = node.args[0]->inferredType;
            if (t->isString()) targetCallee = "println_string";
            else if (t->isInt()) targetCallee = "println_int";
            else if (t->isBool()) targetCallee = "println_bool";
            else if (t->isFloat()) targetCallee = "println_float";
            else if (t->isChar()) targetCallee = "println_char";
        }
    } else if (node.callee == "input") {
        targetCallee = "ipar_input";
    } else if (node.callee == "len") {
        if (!node.args.empty() && node.args[0]->inferredType && node.args[0]->inferredType->isString()) {
            targetCallee = "ipar_str_len";
        } else {
            targetCallee = "ipar_array_len";
        }
    } else if (node.callee == "substring") {
        targetCallee = "ipar_substring";
    } else if (node.callee == "parse_int") {
        targetCallee = "ipar_parse_int";
    } else if (node.callee == "panic") {
        targetCallee = (node.args.size() == 2) ? "ipar_panic_code" : "ipar_panic";
    } else if (node.callee == "assert") {
        targetCallee = "ipar_assert";
    } else if (node.callee == "read_file") {
        targetCallee = "ipar_read_file";
    } else if (node.callee == "write_file") {
        targetCallee = "ipar_write_file";
    } else if (node.callee == "file_exists") {
        targetCallee = "ipar_file_exists";
    } else if (node.callee == "to_string") {
        if (!node.args.empty() && node.args[0]->inferredType) {
            auto t = node.args[0]->inferredType;
            if (t->isFloat()) targetCallee = "ipar_float_to_string";
            else if (t->isBool()) targetCallee = "ipar_bool_to_string";
            else if (t->isChar()) targetCallee = "ipar_char_to_string";
            else targetCallee = "ipar_int_to_string";
        } else {
            targetCallee = "ipar_int_to_string";
        }
    } else if (node.callee == "push") {
        targetCallee = "ipar_array_push";
        if (!node.args.empty() && node.args[0]->inferredType && node.args[0]->inferredType->elementType) {
            auto et = node.args[0]->inferredType->elementType;
            if (et->isFloat()) targetCallee = "ipar_array_push_f64";
            else if (et->isString() || et->isArray() || et->isStruct()) targetCallee = "ipar_array_push_ptr";
        }
    }

    auto inst = std::make_unique<IRInstruction>();
    inst->opcode = IROpcode::Call;
    inst->callee = targetCallee;
    inst->type = astTypeToIRType(node.inferredType.get());
    inst->operands = std::move(argVals);

    if (inst->type != IRType::Void) {
        std::string dst = newReg();
        inst->dest = IROperand::makeReg(dst);
        m_lastValue = IROperand::makeReg(dst);
    } else {
        m_lastValue = IROperand::makeImmInt(0);
    }

    emit(std::move(inst));
}

void IRGenerator::visit(AssignExpr& node) {
    node.value->accept(*this);
    IROperand val = m_lastValue;

    IROperand varPtr = lookupVar(node.name);

    auto inst = std::make_unique<IRInstruction>();
    inst->opcode = IROpcode::Store;
    inst->type = astTypeToIRType(node.inferredType.get());
    inst->operands = {val, varPtr};
    emit(std::move(inst));

    m_lastValue = val;
}

void IRGenerator::visit(UpdateExpr& node) {
    IROperand varPtr = lookupVar(node.name);
    IRType irT = astTypeToIRType(node.inferredType.get());

    std::string oldReg = newReg();
    auto loadInst = std::make_unique<IRInstruction>();
    loadInst->opcode = IROpcode::Load;
    loadInst->type = irT;
    loadInst->dest = IROperand::makeReg(oldReg);
    loadInst->operands = {varPtr};
    emit(std::move(loadInst));

    IROperand one = (irT == IRType::F64) ? IROperand::makeImmFloat(1.0) : IROperand::makeImmInt(1);
    std::string newRegName = newReg();
    auto arithInst = std::make_unique<IRInstruction>();
    arithInst->opcode = node.isIncrement ? IROpcode::Add : IROpcode::Sub;
    arithInst->type = irT;
    arithInst->dest = IROperand::makeReg(newRegName);
    arithInst->operands = {IROperand::makeReg(oldReg), one};
    emit(std::move(arithInst));

    auto storeInst = std::make_unique<IRInstruction>();
    storeInst->opcode = IROpcode::Store;
    storeInst->type = irT;
    storeInst->operands = {IROperand::makeReg(newRegName), varPtr};
    emit(std::move(storeInst));

    m_lastValue = IROperand::makeReg(node.isPrefix ? newRegName : oldReg);
}

void IRGenerator::visit(RangeExpr& node) {
    (void)node;
    // Handled in ForStmt
}

void IRGenerator::visit(ArrayLiteralExpr& node) {
    std::string arrReg = newReg();
    auto newCall = std::make_unique<IRInstruction>();
    newCall->opcode = IROpcode::Call;
    newCall->callee = "ipar_array_new";
    newCall->type = IRType::Ptr;
    newCall->dest = IROperand::makeReg(arrReg);
    newCall->operands = {IROperand::makeImmInt(static_cast<int64_t>(node.elements.size()))};
    emit(std::move(newCall));

    std::string setFn = "ipar_array_set";
    if (node.inferredType && node.inferredType->elementType) {
        auto et = node.inferredType->elementType;
        if (et->isFloat()) setFn = "ipar_array_set_f64";
        else if (et->isString() || et->isArray() || et->isStruct()) setFn = "ipar_array_set_ptr";
    }

    for (size_t i = 0; i < node.elements.size(); ++i) {
        node.elements[i]->accept(*this);
        IROperand elemVal = m_lastValue;
        auto setCall = std::make_unique<IRInstruction>();
        setCall->opcode = IROpcode::Call;
        setCall->callee = setFn;
        setCall->type = IRType::Void;
        setCall->operands = {IROperand::makeReg(arrReg), IROperand::makeImmInt(static_cast<int64_t>(i)), elemVal};
        emit(std::move(setCall));
    }

    m_lastValue = IROperand::makeReg(arrReg);
}

void IRGenerator::visit(IndexExpr& node) {
    node.array->accept(*this);
    IROperand arrVal = m_lastValue;

    node.index->accept(*this);
    IROperand idxVal = m_lastValue;

    if (node.array->inferredType && node.array->inferredType->isString()) {
        std::string dst = newReg();
        auto getCall = std::make_unique<IRInstruction>();
        getCall->opcode = IROpcode::Call;
        getCall->callee = "ipar_str_char_at";
        getCall->type = IRType::I64;
        getCall->dest = IROperand::makeReg(dst);
        getCall->operands = {arrVal, idxVal};
        emit(std::move(getCall));
        m_lastValue = IROperand::makeReg(dst);
        return;
    }

    std::string getFn = "ipar_array_get";
    IRType retIR = astTypeToIRType(node.inferredType.get());
    if (node.inferredType) {
        if (node.inferredType->isFloat()) getFn = "ipar_array_get_f64";
        else if (node.inferredType->isString() || node.inferredType->isArray() || node.inferredType->isStruct()) getFn = "ipar_array_get_ptr";
    }

    std::string dst = newReg();
    auto getCall = std::make_unique<IRInstruction>();
    getCall->opcode = IROpcode::Call;
    getCall->callee = getFn;
    getCall->type = retIR;
    getCall->dest = IROperand::makeReg(dst);
    getCall->operands = {arrVal, idxVal};
    emit(std::move(getCall));

    m_lastValue = IROperand::makeReg(dst);
}

void IRGenerator::visit(IndexAssignExpr& node) {
    node.array->accept(*this);
    IROperand arrVal = m_lastValue;

    node.index->accept(*this);
    IROperand idxVal = m_lastValue;

    node.value->accept(*this);
    IROperand val = m_lastValue;

    std::string setFn = "ipar_array_set";
    if (node.inferredType) {
        if (node.inferredType->isFloat()) setFn = "ipar_array_set_f64";
        else if (node.inferredType->isString() || node.inferredType->isArray() || node.inferredType->isStruct()) setFn = "ipar_array_set_ptr";
    }

    auto setCall = std::make_unique<IRInstruction>();
    setCall->opcode = IROpcode::Call;
    setCall->callee = setFn;
    setCall->type = IRType::Void;
    setCall->operands = {arrVal, idxVal, val};
    emit(std::move(setCall));

    m_lastValue = val;
}

void IRGenerator::visit(StructLiteralExpr& node) {
    size_t fieldCount = node.fields.size();
    auto it = m_structFieldCounts.find(node.structName);
    if (it != m_structFieldCounts.end()) {
        fieldCount = it->second;
    }

    std::string stReg = newReg();
    auto newCall = std::make_unique<IRInstruction>();
    newCall->opcode = IROpcode::Call;
    newCall->callee = "ipar_struct_new";
    newCall->type = IRType::Ptr;
    newCall->dest = IROperand::makeReg(stReg);
    newCall->operands = {IROperand::makeImmInt(static_cast<int64_t>(fieldCount))};
    emit(std::move(newCall));

    for (auto& f : node.fields) {
        f.value->accept(*this);
        IROperand val = m_lastValue;
        std::string setFn = "ipar_struct_set";
        if (f.value->inferredType) {
            if (f.value->inferredType->isFloat()) setFn = "ipar_struct_set_f64";
            else if (f.value->inferredType->isString() || f.value->inferredType->isArray() || f.value->inferredType->isStruct()) {
                setFn = "ipar_struct_set_ptr";
            }
        }
        auto setCall = std::make_unique<IRInstruction>();
        setCall->opcode = IROpcode::Call;
        setCall->callee = setFn;
        setCall->type = IRType::Void;
        setCall->operands = {IROperand::makeReg(stReg), IROperand::makeImmInt(static_cast<int64_t>(f.resolvedIndex)), val};
        emit(std::move(setCall));
    }

    m_lastValue = IROperand::makeReg(stReg);
}

void IRGenerator::visit(MemberExpr& node) {
    node.object->accept(*this);
    IROperand objVal = m_lastValue;

    std::string getFn = "ipar_struct_get";
    IRType retIR = astTypeToIRType(node.inferredType.get());
    if (node.inferredType) {
        if (node.inferredType->isFloat()) getFn = "ipar_struct_get_f64";
        else if (node.inferredType->isString() || node.inferredType->isArray() || node.inferredType->isStruct()) {
            getFn = "ipar_struct_get_ptr";
        }
    }

    std::string dst = newReg();
    auto getCall = std::make_unique<IRInstruction>();
    getCall->opcode = IROpcode::Call;
    getCall->callee = getFn;
    getCall->type = retIR;
    getCall->dest = IROperand::makeReg(dst);
    getCall->operands = {objVal, IROperand::makeImmInt(static_cast<int64_t>(node.fieldIndex))};
    emit(std::move(getCall));

    m_lastValue = IROperand::makeReg(dst);
}

void IRGenerator::visit(MemberAssignExpr& node) {
    node.object->accept(*this);
    IROperand objVal = m_lastValue;

    node.value->accept(*this);
    IROperand val = m_lastValue;

    std::string setFn = "ipar_struct_set";
    if (node.inferredType) {
        if (node.inferredType->isFloat()) setFn = "ipar_struct_set_f64";
        else if (node.inferredType->isString() || node.inferredType->isArray() || node.inferredType->isStruct()) {
            setFn = "ipar_struct_set_ptr";
        }
    }

    auto setCall = std::make_unique<IRInstruction>();
    setCall->opcode = IROpcode::Call;
    setCall->callee = setFn;
    setCall->type = IRType::Void;
    setCall->operands = {objVal, IROperand::makeImmInt(static_cast<int64_t>(node.fieldIndex)), val};
    emit(std::move(setCall));

    m_lastValue = val;
}

void IRGenerator::visit(BlockStmt& node) {
    pushEnv();
    for (auto& s : node.statements) {
        s->accept(*this);
    }
    popEnv();
}

void IRGenerator::visit(VarDeclStmt& node) {
    std::string ptrReg = "%" + node.name + "_ptr_" + std::to_string(m_regCounter++);
    IRType varType = astTypeToIRType(node.declaredType ? node.declaredType.get() : (node.initializer && node.initializer->inferredType ? node.initializer->inferredType.get() : nullptr));
    emitAlloca(ptrReg, varType);

    defineVar(node.name, IROperand::makeReg(ptrReg));

    if (node.initializer) {
        node.initializer->accept(*this);
        IROperand initVal = m_lastValue;

        auto storeInst = std::make_unique<IRInstruction>();
        storeInst->opcode = IROpcode::Store;
        storeInst->type = varType;
        storeInst->operands = {initVal, IROperand::makeReg(ptrReg)};
        emit(std::move(storeInst));
    } else if (node.declaredType && node.declaredType->isArray() && node.declaredType->arraySize >= 0) {
        std::string arrReg = newReg();
        auto newCall = std::make_unique<IRInstruction>();
        newCall->opcode = IROpcode::Call;
        newCall->callee = "ipar_array_new";
        newCall->type = IRType::Ptr;
        newCall->dest = IROperand::makeReg(arrReg);
        newCall->operands = {IROperand::makeImmInt(node.declaredType->arraySize)};
        emit(std::move(newCall));

        auto storeInst = std::make_unique<IRInstruction>();
        storeInst->opcode = IROpcode::Store;
        storeInst->type = IRType::Ptr;
        storeInst->operands = {IROperand::makeReg(arrReg), IROperand::makeReg(ptrReg)};
        emit(std::move(storeInst));
    }
}

void IRGenerator::visit(ExprStmt& node) {
    if (node.expr) {
        node.expr->accept(*this);
    }
}

void IRGenerator::visit(IfStmt& node) {
    node.condition->accept(*this);
    IROperand condVal = m_lastValue;

    std::string thenLbl = newLabel("L_then");
    std::string elseLbl = newLabel("L_else");
    std::string mergeLbl = newLabel("L_merge");

    std::string falseTarget = node.elseBlock ? elseLbl : mergeLbl;

    auto cbr = std::make_unique<IRInstruction>();
    cbr->opcode = IROpcode::CondBr;
    cbr->operands = {condVal, IROperand::makeLabel(thenLbl), IROperand::makeLabel(falseTarget)};
    emit(std::move(cbr));

    // Then Block
    auto thenBlock = m_currentFunction->getOrCreateBlock(thenLbl);
    setBlock(thenBlock);
    if (node.thenBlock) {
        node.thenBlock->accept(*this);
    }
    auto brToMerge = std::make_unique<IRInstruction>();
    brToMerge->opcode = IROpcode::Br;
    brToMerge->operands = {IROperand::makeLabel(mergeLbl)};
    emit(std::move(brToMerge));

    // Else Block
    if (node.elseBlock) {
        auto elseBlock = m_currentFunction->getOrCreateBlock(elseLbl);
        setBlock(elseBlock);
        node.elseBlock->accept(*this);
        auto brFromElse = std::make_unique<IRInstruction>();
        brFromElse->opcode = IROpcode::Br;
        brFromElse->operands = {IROperand::makeLabel(mergeLbl)};
        emit(std::move(brFromElse));
    }

    // Merge Block
    auto mergeBlock = m_currentFunction->getOrCreateBlock(mergeLbl);
    setBlock(mergeBlock);
}

void IRGenerator::visit(WhileStmt& node) {
    std::string condLbl = newLabel("L_while_cond");
    std::string bodyLbl = newLabel("L_while_body");
    std::string endLbl = newLabel("L_while_end");

    auto brCond = std::make_unique<IRInstruction>();
    brCond->opcode = IROpcode::Br;
    brCond->operands = {IROperand::makeLabel(condLbl)};
    emit(std::move(brCond));

    // Cond Block
    auto condBlock = m_currentFunction->getOrCreateBlock(condLbl);
    setBlock(condBlock);
    node.condition->accept(*this);
    IROperand condVal = m_lastValue;

    auto cbr = std::make_unique<IRInstruction>();
    cbr->opcode = IROpcode::CondBr;
    cbr->operands = {condVal, IROperand::makeLabel(bodyLbl), IROperand::makeLabel(endLbl)};
    emit(std::move(cbr));

    // Body Block
    auto bodyBlock = m_currentFunction->getOrCreateBlock(bodyLbl);
    setBlock(bodyBlock);
    m_loopStack.push_back({condLbl, endLbl});
    if (node.body) {
        node.body->accept(*this);
    }
    m_loopStack.pop_back();
    auto brLoop = std::make_unique<IRInstruction>();
    brLoop->opcode = IROpcode::Br;
    brLoop->operands = {IROperand::makeLabel(condLbl)};
    emit(std::move(brLoop));

    // End Block
    auto endBlock = m_currentFunction->getOrCreateBlock(endLbl);
    setBlock(endBlock);
}

void IRGenerator::visit(ForStmt& node) {
    // Evaluate start and end
    node.range->start->accept(*this);
    IROperand startVal = m_lastValue;

    node.range->end->accept(*this);
    IROperand endVal = m_lastValue;

    pushEnv();

    // Allocate variable for iterator
    std::string iterPtr = "%" + node.iteratorName + "_ptr_" + std::to_string(m_regCounter++);
    emitAlloca(iterPtr, IRType::I64);

    defineVar(node.iteratorName, IROperand::makeReg(iterPtr));

    // Store startVal into iterator
    auto initStore = std::make_unique<IRInstruction>();
    initStore->opcode = IROpcode::Store;
    initStore->type = IRType::I64;
    initStore->operands = {startVal, IROperand::makeReg(iterPtr)};
    emit(std::move(initStore));

    // Allocate variable for endVal so it is preserved
    std::string endPtr = "%for_end_" + std::to_string(m_regCounter++);
    emitAlloca(endPtr, IRType::I64);

    auto endStore = std::make_unique<IRInstruction>();
    endStore->opcode = IROpcode::Store;
    endStore->type = IRType::I64;
    endStore->operands = {endVal, IROperand::makeReg(endPtr)};
    emit(std::move(endStore));

    std::string condLbl = newLabel("L_for_cond");
    std::string bodyLbl = newLabel("L_for_body");
    std::string stepLbl = newLabel("L_for_step");
    std::string endLbl = newLabel("L_for_end");

    auto brCond = std::make_unique<IRInstruction>();
    brCond->opcode = IROpcode::Br;
    brCond->operands = {IROperand::makeLabel(condLbl)};
    emit(std::move(brCond));

    // Cond block
    auto condBlock = m_currentFunction->getOrCreateBlock(condLbl);
    setBlock(condBlock);

    std::string curVal = newReg();
    auto loadIter = std::make_unique<IRInstruction>();
    loadIter->opcode = IROpcode::Load;
    loadIter->type = IRType::I64;
    loadIter->dest = IROperand::makeReg(curVal);
    loadIter->operands = {IROperand::makeReg(iterPtr)};
    emit(std::move(loadIter));

    std::string loadedEnd = newReg();
    auto loadEndInst = std::make_unique<IRInstruction>();
    loadEndInst->opcode = IROpcode::Load;
    loadEndInst->type = IRType::I64;
    loadEndInst->dest = IROperand::makeReg(loadedEnd);
    loadEndInst->operands = {IROperand::makeReg(endPtr)};
    emit(std::move(loadEndInst));

    std::string cmpRes = newReg();
    auto cmpInst = std::make_unique<IRInstruction>();
    cmpInst->opcode = IROpcode::Lt;
    cmpInst->type = IRType::I1;
    cmpInst->dest = IROperand::makeReg(cmpRes);
    cmpInst->operands = {IROperand::makeReg(curVal), IROperand::makeReg(loadedEnd)};
    emit(std::move(cmpInst));

    auto cbr = std::make_unique<IRInstruction>();
    cbr->opcode = IROpcode::CondBr;
    cbr->operands = {IROperand::makeReg(cmpRes), IROperand::makeLabel(bodyLbl), IROperand::makeLabel(endLbl)};
    emit(std::move(cbr));

    // Body block
    auto bodyBlock = m_currentFunction->getOrCreateBlock(bodyLbl);
    setBlock(bodyBlock);
    m_loopStack.push_back({stepLbl, endLbl});
    if (node.body) {
        for (auto& s : node.body->statements) {
            s->accept(*this);
        }
    }
    m_loopStack.pop_back();

    auto brToStep = std::make_unique<IRInstruction>();
    brToStep->opcode = IROpcode::Br;
    brToStep->operands = {IROperand::makeLabel(stepLbl)};
    emit(std::move(brToStep));

    // Step block (target for 'continue' in for loops)
    auto stepBlock = m_currentFunction->getOrCreateBlock(stepLbl);
    setBlock(stepBlock);

    // Increment
    std::string currentValBeforeInc = newReg();
    auto loadBeforeInc = std::make_unique<IRInstruction>();
    loadBeforeInc->opcode = IROpcode::Load;
    loadBeforeInc->type = IRType::I64;
    loadBeforeInc->dest = IROperand::makeReg(currentValBeforeInc);
    loadBeforeInc->operands = {IROperand::makeReg(iterPtr)};
    emit(std::move(loadBeforeInc));

    std::string nextVal = newReg();
    auto incInst = std::make_unique<IRInstruction>();
    incInst->opcode = IROpcode::Add;
    incInst->type = IRType::I64;
    incInst->dest = IROperand::makeReg(nextVal);
    incInst->operands = {IROperand::makeReg(currentValBeforeInc), IROperand::makeImmInt(1)};
    emit(std::move(incInst));

    auto storeInc = std::make_unique<IRInstruction>();
    storeInc->opcode = IROpcode::Store;
    storeInc->type = IRType::I64;
    storeInc->operands = {IROperand::makeReg(nextVal), IROperand::makeReg(iterPtr)};
    emit(std::move(storeInc));

    auto brLoop = std::make_unique<IRInstruction>();
    brLoop->opcode = IROpcode::Br;
    brLoop->operands = {IROperand::makeLabel(condLbl)};
    emit(std::move(brLoop));

    // End block
    auto endBlock = m_currentFunction->getOrCreateBlock(endLbl);
    setBlock(endBlock);

    popEnv();
}

void IRGenerator::visit(BreakStmt& node) {
    (void)node;
    if (!m_loopStack.empty()) {
        auto br = std::make_unique<IRInstruction>();
        br->opcode = IROpcode::Br;
        br->operands = {IROperand::makeLabel(m_loopStack.back().breakLabel)};
        emit(std::move(br));
    }
}

void IRGenerator::visit(ContinueStmt& node) {
    (void)node;
    if (!m_loopStack.empty()) {
        auto br = std::make_unique<IRInstruction>();
        br->opcode = IROpcode::Br;
        br->operands = {IROperand::makeLabel(m_loopStack.back().continueLabel)};
        emit(std::move(br));
    }
}

void IRGenerator::visit(ReturnStmt& node) {
    auto retInst = std::make_unique<IRInstruction>();
    retInst->opcode = IROpcode::Ret;
    if (node.value) {
        node.value->accept(*this);
        retInst->operands = {m_lastValue};
        retInst->type = astTypeToIRType(node.value->inferredType.get());
    } else {
        retInst->type = IRType::Void;
    }
    emit(std::move(retInst));
}

void IRGenerator::visit(StructDecl& node) {
    (void)node;
}

void IRGenerator::visit(FunctionDecl& node) {
    auto irFn = std::make_unique<IRFunction>();
    irFn->name = node.name;
    irFn->returnType = astTypeToIRType(node.returnType.get());

    pushEnv();

    for (const auto& p : node.params) {
        irFn->params.push_back({p.name, astTypeToIRType(p.type.get())});
    }

    m_currentFunction = irFn.get();
    auto entryBlock = irFn->getOrCreateBlock("entry");
    setBlock(entryBlock);

    // For each parameter, allocate local variable slot and store parameter value
    for (size_t i = 0; i < node.params.size(); ++i) {
        const auto& p = node.params[i];
        std::string ptrReg = "%" + p.name + "_ptr";
        IRType paramType = astTypeToIRType(p.type.get());

        emitAlloca(ptrReg, paramType);

        defineVar(p.name, IROperand::makeReg(ptrReg));

        auto storeInst = std::make_unique<IRInstruction>();
        storeInst->opcode = IROpcode::Store;
        storeInst->type = paramType;
        storeInst->operands = {IROperand::makeReg("%param_" + p.name), IROperand::makeReg(ptrReg)};
        emit(std::move(storeInst));
    }

    if (node.name == "main") {
        for (VarDeclStmt* g : m_pendingGlobalInits) {
            if (g->initializer) {
                g->initializer->accept(*this);
                IROperand initVal = m_lastValue;
                auto storeInst = std::make_unique<IRInstruction>();
                storeInst->opcode = IROpcode::Store;
                storeInst->type = astTypeToIRType(
                    g->declaredType ? g->declaredType.get()
                                    : (g->initializer->inferredType ? g->initializer->inferredType.get() : nullptr));
                storeInst->operands = {initVal, IROperand::makeGlobal(g->name)};
                emit(std::move(storeInst));
            }
        }
    }

    if (node.body) {
        for (auto& s : node.body->statements) {
            s->accept(*this);
        }
    }

    // Ensure the last block has a terminator
    if (m_currentBlock->instructions.empty() ||
        (m_currentBlock->instructions.back()->opcode != IROpcode::Ret &&
         m_currentBlock->instructions.back()->opcode != IROpcode::Br &&
         m_currentBlock->instructions.back()->opcode != IROpcode::CondBr)) {
        auto retInst = std::make_unique<IRInstruction>();
        retInst->opcode = IROpcode::Ret;
        if (irFn->returnType == IRType::Void) {
            retInst->type = IRType::Void;
        } else {
            retInst->type = irFn->returnType;
            retInst->operands = {IROperand::makeImmInt(0)};
        }
        emit(std::move(retInst));
    }

    popEnv();
    m_module->functions.push_back(std::move(irFn));
    m_currentFunction = nullptr;
    m_currentBlock = nullptr;
}

void IRGenerator::visit(Program& node) {
    (void)node;
    (void)m_diag;
    // Handled in generate()
}

} // namespace ipar

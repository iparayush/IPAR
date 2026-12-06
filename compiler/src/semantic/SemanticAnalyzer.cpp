#include "ipar/semantic/SemanticAnalyzer.h"

namespace ipar {

namespace {

size_t exprHighlightLength(const Expr* expr) {
    if (!expr) return 1;
    if (const auto* id = dynamic_cast<const IdentifierExpr*>(expr)) return std::max<size_t>(1, id->name.size());
    if (const auto* il = dynamic_cast<const IntLiteralExpr*>(expr)) return std::to_string(il->value).size();
    if (const auto* fl = dynamic_cast<const FloatLiteralExpr*>(expr)) {
        std::string s = std::to_string(fl->value);
        while (s.size() > 3 && s.back() == '0') s.pop_back();
        return s.size();
    }
    if (const auto* bl = dynamic_cast<const BoolLiteralExpr*>(expr)) return bl->value ? 4 : 5;
    if (const auto* sl = dynamic_cast<const StringLiteralExpr*>(expr)) return sl->value.size() + 2;
    if (dynamic_cast<const CharLiteralExpr*>(expr)) return 3;
    if (const auto* ce = dynamic_cast<const CallExpr*>(expr)) return std::max<size_t>(1, ce->callee.size());
    if (const auto* bin = dynamic_cast<const BinaryExpr*>(expr)) return std::max<size_t>(1, binaryOpToString(bin->op).size());
    return 1;
}

} // namespace

SemanticAnalyzer::SemanticAnalyzer(DiagnosticEngine& diag)
    : m_diag(diag) {
    pushScope(); // Global scope
    registerBuiltins();
}

void SemanticAnalyzer::pushScope() {
    m_currentScope = std::make_shared<Scope>(m_currentScope);
}

void SemanticAnalyzer::popScope() {
    if (m_currentScope) {
        m_currentScope = m_currentScope->getParent();
    }
}

void SemanticAnalyzer::registerBuiltins() {
    auto v = Type::makeVoid();
    auto s = Type::makeString();
    auto i = Type::makeInt();
    auto f = Type::makeFloat();
    auto b = Type::makeBool();
    auto c = Type::makeChar();

    // print overloads
    m_functions["print"].push_back({"print", {s}, v, true, {}});
    m_functions["print"].push_back({"print", {i}, v, true, {}});
    m_functions["print"].push_back({"print", {f}, v, true, {}});
    m_functions["print"].push_back({"print", {b}, v, true, {}});
    m_functions["print"].push_back({"print", {c}, v, true, {}});

    // println overloads
    m_functions["println"].push_back({"println", {}, v, true, {}});
    m_functions["println"].push_back({"println", {s}, v, true, {}});
    m_functions["println"].push_back({"println", {i}, v, true, {}});
    m_functions["println"].push_back({"println", {f}, v, true, {}});
    m_functions["println"].push_back({"println", {b}, v, true, {}});
    m_functions["println"].push_back({"println", {c}, v, true, {}});

    // Show overloads (alias for println)
    m_functions["Show"].push_back({"Show", {}, v, true, {}});
    m_functions["Show"].push_back({"Show", {s}, v, true, {}});
    m_functions["Show"].push_back({"Show", {i}, v, true, {}});
    m_functions["Show"].push_back({"Show", {f}, v, true, {}});
    m_functions["Show"].push_back({"Show", {b}, v, true, {}});
    m_functions["Show"].push_back({"Show", {c}, v, true, {}});

    // input
    m_functions["input"].push_back({"input", {}, s, true, {}});

    // ipar_exit
    m_functions["ipar_exit"].push_back({"ipar_exit", {i}, v, true, {}});

    // string builtins
    m_functions["substring"].push_back({"substring", {s, i, i}, s, true, {}});
    m_functions["to_string"].push_back({"to_string", {i}, s, true, {}});
    m_functions["to_string"].push_back({"to_string", {f}, s, true, {}});
    m_functions["to_string"].push_back({"to_string", {b}, s, true, {}});
    m_functions["to_string"].push_back({"to_string", {c}, s, true, {}});
    m_functions["parse_int"].push_back({"parse_int", {s}, i, true, {}});

    // error handling builtins
    m_functions["panic"].push_back({"panic", {s}, v, true, {}});
    m_functions["panic"].push_back({"panic", {s, i}, v, true, {}});
    m_functions["assert"].push_back({"assert", {b, s}, v, true, {}});

    // file I/O builtins
    m_functions["read_file"].push_back({"read_file", {s}, s, true, {}});
    m_functions["write_file"].push_back({"write_file", {s, s}, b, true, {}});
    m_functions["file_exists"].push_back({"file_exists", {s}, b, true, {}});
}

const FunctionSignature* SemanticAnalyzer::lookupFunction(const std::string& name,
                                                         const std::vector<std::shared_ptr<Type>>& argTypes) const {
    auto it = m_functions.find(name);
    if (it == m_functions.end()) return nullptr;

    for (const auto& sig : it->second) {
        if (sig.paramTypes.size() != argTypes.size()) continue;
        bool match = true;
        for (size_t i = 0; i < argTypes.size(); ++i) {
            if (*sig.paramTypes[i] != *argTypes[i]) {
                match = false;
                break;
            }
        }
        if (match) return &sig;
    }
    return nullptr;
}

const std::vector<FunctionSignature>* SemanticAnalyzer::lookupFunctionsByName(const std::string& name) const {
    auto it = m_functions.find(name);
    if (it == m_functions.end()) return nullptr;
    return &it->second;
}

std::shared_ptr<Type> SemanticAnalyzer::resolveType(const std::shared_ptr<Type>& type, SourceLocation loc) {
    if (!type) return nullptr;
    if (type->kind == TypeKind::Array) {
        auto elem = resolveType(type->elementType, loc);
        return Type::makeArray(elem, type->arraySize);
    }
    if (type->kind == TypeKind::Custom || type->kind == TypeKind::Struct) {
        if (m_structs.find(type->name) != m_structs.end()) {
            return Type::makeStruct(type->name);
        }
        m_diag.error("E2032", "Unknown type '" + type->name + "'", loc, type->name.length());
        return Type::makeInt();
    }
    return type;
}

bool SemanticAnalyzer::analyze(Program& program) {
    // Pass 0: Register struct definitions
    for (auto& st : program.structs) {
        if (m_structs.find(st->name) != m_structs.end()) {
            m_diag.error("E2030", "Duplicate struct definition '" + st->name + "'",
                         st->location, st->name.length());
            continue;
        }
        StructInfo info;
        info.name = st->name;
        for (size_t i = 0; i < st->fields.size(); ++i) {
            if (info.fieldIndices.find(st->fields[i].name) != info.fieldIndices.end()) {
                m_diag.error("E2031", "Duplicate field '" + st->fields[i].name + "' in struct '" + st->name + "'",
                             st->fields[i].location, st->fields[i].name.length());
                continue;
            }
            info.fieldIndices[st->fields[i].name] = info.fields.size();
            info.fields.push_back(st->fields[i]);
        }
        m_structs[st->name] = std::move(info);
    }
    // Resolve field types after all struct names are known (allows self/mutual struct refs)
    for (auto& st : program.structs) {
        auto it = m_structs.find(st->name);
        if (it == m_structs.end()) continue;
        for (auto& f : it->second.fields) {
            f.type = resolveType(f.type, f.location);
        }
        for (auto& f : st->fields) {
            f.type = resolveType(f.type, f.location);
        }
    }

    // Pass 1: Register function signatures first so global initializers can call functions
    for (auto& fn : program.functions) {
        std::vector<std::shared_ptr<Type>> paramTypes;
        for (auto& p : fn->params) {
            p.type = resolveType(p.type, p.location);
            paramTypes.push_back(p.type);
        }
        fn->returnType = resolveType(fn->returnType, fn->location);
        // Check for duplicate function
        if (lookupFunction(fn->name, paramTypes)) {
            m_diag.error("E2001", "Function '" + fn->name + "' is already defined with these parameter types",
                         fn->location, fn->name.length());
        } else {
            m_functions[fn->name].push_back({fn->name, paramTypes, fn->returnType, false, fn->location});
        }
    }

    // Register and analyze globals in global scope
    for (auto& globalVar : program.globals) {
        globalVar->accept(*this);
    }

    // Pass 2: Analyze function bodies
    for (auto& fn : program.functions) {
        fn->accept(*this);
    }

    return !m_diag.hasErrors();
}

void SemanticAnalyzer::visit(IntLiteralExpr& node) {
    node.inferredType = Type::makeInt();
}

void SemanticAnalyzer::visit(FloatLiteralExpr& node) {
    node.inferredType = Type::makeFloat();
}

void SemanticAnalyzer::visit(BoolLiteralExpr& node) {
    node.inferredType = Type::makeBool();
}

void SemanticAnalyzer::visit(StringLiteralExpr& node) {
    node.inferredType = Type::makeString();
}

void SemanticAnalyzer::visit(CharLiteralExpr& node) {
    node.inferredType = Type::makeChar();
}

void SemanticAnalyzer::visit(IdentifierExpr& node) {
    const VariableSymbol* sym = m_currentScope->lookupVariable(node.name);
    if (!sym) {
        m_diag.error("E0012", "undefined variable '" + node.name + "'",
                     node.location, node.name.length(),
                     "declare '" + node.name + "' before using it");
        node.inferredType = Type::makeInt(); // Fallback to avoid cascade
        return;
    }
    node.inferredType = sym->type;
}

void SemanticAnalyzer::visit(BinaryExpr& node) {
    node.lhs->accept(*this);
    node.rhs->accept(*this);

    auto lt = node.lhs->inferredType;
    auto rt = node.rhs->inferredType;

    if (!lt || !rt) {
        node.inferredType = Type::makeInt();
        return;
    }

    switch (node.op) {
        case BinaryOp::Add:
            if (lt->isInt() && rt->isInt()) {
                node.inferredType = Type::makeInt();
            } else if (lt->isFloat() && rt->isFloat()) {
                node.inferredType = Type::makeFloat();
            } else if (lt->isString() && rt->isString()) {
                node.inferredType = Type::makeString();
            } else {
                m_diag.error("E0013", "cannot add " + lt->name + " and " + rt->name,
                             node.location, 1);
                node.inferredType = Type::makeInt();
            }
            break;

        case BinaryOp::Sub:
        case BinaryOp::Mul:
        case BinaryOp::Div:
        case BinaryOp::Mod:
            if (lt->isInt() && rt->isInt()) {
                node.inferredType = Type::makeInt();
            } else if (lt->isFloat() && rt->isFloat()) {
                node.inferredType = Type::makeFloat();
            } else {
                m_diag.error("E2002", "Operator '" + std::string(binaryOpToString(node.op)) + "' cannot be applied to " + lt->name + " and " + rt->name,
                             node.location, binaryOpToString(node.op).size());
                node.inferredType = Type::makeInt();
            }
            break;

        case BinaryOp::Equal:
        case BinaryOp::NotEqual:
            if (*lt != *rt) {
                m_diag.error("E2003", "Cannot compare different types: " + lt->name + " and " + rt->name,
                             node.location, 2);
            }
            node.inferredType = Type::makeBool();
            break;

        case BinaryOp::Less:
        case BinaryOp::Greater:
        case BinaryOp::LessEqual:
        case BinaryOp::GreaterEqual:
            if ((lt->isInt() && rt->isInt()) || (lt->isFloat() && rt->isFloat()) ||
                (lt->isString() && rt->isString())) {
                node.inferredType = Type::makeBool();
            } else {
                m_diag.error("E2004", "Comparison operator '" + std::string(binaryOpToString(node.op)) + "' requires numeric or string operands, got " + lt->name + " and " + rt->name,
                             node.location, binaryOpToString(node.op).size());
                node.inferredType = Type::makeBool();
            }
            break;

        case BinaryOp::And:
        case BinaryOp::Or:
            if (!lt->isBool() || !rt->isBool()) {
                m_diag.error("E2005", "Logical operator '" + std::string(binaryOpToString(node.op)) + "' requires bool operands",
                             node.location, 2);
            }
            node.inferredType = Type::makeBool();
            break;
    }
}

void SemanticAnalyzer::visit(UnaryExpr& node) {
    node.operand->accept(*this);
    auto t = node.operand->inferredType;
    if (!t) {
        node.inferredType = Type::makeInt();
        return;
    }

    if (node.op == UnaryOp::Neg) {
        if (!t->isInt() && !t->isFloat()) {
            m_diag.error("E2006", "Unary '-' cannot be applied to type " + t->name, node.location, 1);
        }
        node.inferredType = t;
    } else if (node.op == UnaryOp::Not) {
        if (!t->isBool()) {
            m_diag.error("E2007", "Unary '!' cannot be applied to type " + t->name, node.location, 1);
        }
        node.inferredType = Type::makeBool();
    }
}

void SemanticAnalyzer::visit(CallExpr& node) {
    std::vector<std::shared_ptr<Type>> argTypes;
    for (auto& arg : node.args) {
        arg->accept(*this);
        argTypes.push_back(arg->inferredType ? arg->inferredType : Type::makeInt());
    }

    // Polymorphic builtins: len(a|s) and push(a, val)
    if (node.callee == "len") {
        if (node.args.size() != 1 || (!argTypes[0]->isArray() && !argTypes[0]->isString())) {
            m_diag.error("E2009", "Builtin 'len' expects 1 array or string argument", node.location, 3);
        }
        node.inferredType = Type::makeInt();
        return;
    }
    if (node.callee == "push") {
        if (node.args.size() != 2 || !argTypes[0]->isArray()) {
            m_diag.error("E2009", "Builtin 'push' expects (array, element)", node.location, 4);
            node.inferredType = Type::makeVoid();
            return;
        }
        if (argTypes[0]->arraySize >= 0) {
            m_diag.error("E2028", "Cannot call 'push' on fixed-size array type " + argTypes[0]->name,
                         node.args[0]->location, exprHighlightLength(node.args[0].get()));
        }
        if (auto* id = dynamic_cast<IdentifierExpr*>(node.args[0].get())) {
            const VariableSymbol* sym = m_currentScope->lookupVariable(id->name);
            if (sym && sym->isConst) {
                m_diag.error("E2010", "Cannot mutate constant array '" + id->name + "'",
                             node.args[0]->location, id->name.length());
            }
        }
        if (argTypes[0]->elementType && *argTypes[0]->elementType != *argTypes[1]) {
            m_diag.error("E2014", "Cannot push " + argTypes[1]->name + " into array of " + argTypes[0]->elementType->name,
                         node.args[1]->location, exprHighlightLength(node.args[1].get()));
        }
        node.inferredType = Type::makeVoid();
        return;
    }

    const FunctionSignature* sig = lookupFunction(node.callee, argTypes);
    if (!sig) {
        auto fnList = lookupFunctionsByName(node.callee);
        if (!fnList) {
            m_diag.error("E2008", "Call to undefined function '" + node.callee + "'",
                         node.location, node.callee.length(), "ensure the function is defined or imported");
        } else {
            m_diag.error("E2009", "No matching overload for function '" + node.callee + "' with provided arguments",
                         node.location, node.callee.length());
        }
        node.inferredType = Type::makeVoid();
        return;
    }

    node.inferredType = sig->returnType;
}

void SemanticAnalyzer::visit(AssignExpr& node) {
    node.value->accept(*this);

    const VariableSymbol* sym = m_currentScope->lookupVariable(node.name);
    if (!sym) {
        m_diag.error("E0012", "undefined variable '" + node.name + "'",
                     node.location, node.name.length(),
                     "declare '" + node.name + "' before assigning to it");
        node.inferredType = node.value->inferredType;
        return;
    }

    if (sym->isConst) {
        m_diag.error("E2010", "Cannot reassign to constant '" + node.name + "'",
                     node.location, node.name.length(), "variable was declared as 'const'");
    }

    if (node.value->inferredType && *sym->type != *node.value->inferredType) {
        m_diag.error("E2011", "Cannot assign value of type " + node.value->inferredType->name + " to variable of type " + sym->type->name,
                     node.location, node.name.length());
    }

    node.inferredType = sym->type;
}

void SemanticAnalyzer::visit(UpdateExpr& node) {
    const VariableSymbol* sym = m_currentScope->lookupVariable(node.name);
    if (!sym) {
        m_diag.error("E0012", "undefined variable '" + node.name + "'",
                     node.location, node.name.length(),
                     "declare '" + node.name + "' before updating it");
        node.inferredType = Type::makeInt();
        return;
    }

    if (sym->isConst) {
        m_diag.error("E2010", "Cannot mutate constant '" + node.name + "'",
                     node.location, node.name.length(), "variable was declared as 'const'");
    }

    if (!sym->type->isInt() && !sym->type->isFloat()) {
        m_diag.error("E2002", std::string("Operator '") + (node.isIncrement ? "++" : "--") +
                                  "' requires numeric variable, got " + sym->type->name,
                     node.location, node.name.length());
    }

    node.inferredType = sym->type;
}

void SemanticAnalyzer::visit(RangeExpr& node) {
    node.start->accept(*this);
    node.end->accept(*this);

    if (node.start->inferredType && !node.start->inferredType->isInt()) {
        m_diag.error("E2012", "Range start must be an integer", node.start->location, exprHighlightLength(node.start.get()));
    }
    if (node.end->inferredType && !node.end->inferredType->isInt()) {
        m_diag.error("E2013", "Range end must be an integer", node.end->location, exprHighlightLength(node.end.get()));
    }

    node.inferredType = Type::makeInt();
}

void SemanticAnalyzer::visit(ArrayLiteralExpr& node) {
    if (node.elements.empty()) {
        // Leave inferredType null so VarDeclStmt can supply declared [T] or report error
        node.inferredType = nullptr;
        return;
    }

    std::shared_ptr<Type> firstType = nullptr;
    for (size_t i = 0; i < node.elements.size(); ++i) {
        node.elements[i]->accept(*this);
        auto et = node.elements[i]->inferredType;
        if (i == 0) {
            firstType = et;
        } else if (firstType && et && *firstType != *et) {
            m_diag.error("E2027", "Array literal element type mismatch: expected " + firstType->name + ", got " + et->name,
                         node.elements[i]->location, exprHighlightLength(node.elements[i].get()));
        }
    }
    node.inferredType = Type::makeArray(firstType ? firstType : Type::makeInt(),
                                        static_cast<int64_t>(node.elements.size()));
}

void SemanticAnalyzer::visit(IndexExpr& node) {
    node.array->accept(*this);
    node.index->accept(*this);

    auto arrT = node.array->inferredType;
    auto idxT = node.index->inferredType;

    if (!arrT || (!arrT->isArray() && !arrT->isString())) {
        m_diag.error("E2028", "Cannot index non-array/non-string type " + (arrT ? arrT->name : "unknown"),
                     node.array->location, exprHighlightLength(node.array.get()));
        node.inferredType = Type::makeInt();
        return;
    }

    if (!idxT || !idxT->isInt()) {
        m_diag.error("E2029", "Index must be an 'int', got " + (idxT ? idxT->name : "unknown"),
                     node.index->location, exprHighlightLength(node.index.get()));
    }

    if (arrT->isString()) {
        node.inferredType = Type::makeChar();
    } else {
        node.inferredType = arrT->elementType ? arrT->elementType : Type::makeInt();
    }
}

void SemanticAnalyzer::visit(IndexAssignExpr& node) {
    node.array->accept(*this);
    node.index->accept(*this);
    node.value->accept(*this);

    auto arrT = node.array->inferredType;
    auto idxT = node.index->inferredType;
    auto valT = node.value->inferredType;

    if (auto* id = dynamic_cast<IdentifierExpr*>(node.array.get())) {
        const VariableSymbol* sym = m_currentScope->lookupVariable(id->name);
        if (sym && sym->isConst) {
            m_diag.error("E2010", "Cannot mutate constant array '" + id->name + "'",
                         node.array->location, id->name.length());
        }
    }

    if (!arrT || !arrT->isArray()) {
        m_diag.error("E2028", "Cannot index-assign non-array type " + (arrT ? arrT->name : "unknown"),
                     node.array->location, exprHighlightLength(node.array.get()));
        node.inferredType = Type::makeInt();
        return;
    }

    if (!idxT || !idxT->isInt()) {
        m_diag.error("E2029", "Array index must be an 'int', got " + (idxT ? idxT->name : "unknown"),
                     node.index->location, exprHighlightLength(node.index.get()));
    }

    if (arrT->elementType && valT && *arrT->elementType != *valT) {
        m_diag.error("E2011", "Cannot assign value of type " + valT->name + " to element of type " + arrT->elementType->name,
                     node.value->location, exprHighlightLength(node.value.get()));
    }

    node.inferredType = arrT->elementType ? arrT->elementType : Type::makeInt();
}

void SemanticAnalyzer::visit(StructLiteralExpr& node) {
    auto it = m_structs.find(node.structName);
    if (it == m_structs.end()) {
        m_diag.error("E2032", "Unknown struct type '" + node.structName + "'",
                     node.location, node.structName.length());
        for (auto& f : node.fields) {
            if (f.value) f.value->accept(*this);
        }
        node.inferredType = Type::makeInt();
        return;
    }

    const StructInfo& info = it->second;
    std::vector<bool> seen(info.fields.size(), false);

    for (auto& f : node.fields) {
        if (f.value) {
            f.value->accept(*this);
        }
        auto fit = info.fieldIndices.find(f.name);
        if (fit == info.fieldIndices.end()) {
            m_diag.error("E2035", "Struct '" + node.structName + "' has no field named '" + f.name + "'",
                         f.location, f.name.length());
            continue;
        }
        size_t idx = fit->second;
        if (seen[idx]) {
            m_diag.error("E2031", "Field '" + f.name + "' specified more than once",
                         f.location, f.name.length());
            continue;
        }
        seen[idx] = true;
        f.resolvedIndex = idx;

        auto expectedT = info.fields[idx].type;
        auto gotT = f.value ? f.value->inferredType : nullptr;
        if (expectedT && gotT && *expectedT != *gotT) {
            m_diag.error("E2014", "Field '" + f.name + "' expects " + expectedT->name + ", got " + gotT->name,
                         f.value->location, exprHighlightLength(f.value.get()));
        }
    }

    for (size_t i = 0; i < info.fields.size(); ++i) {
        if (!seen[i]) {
            m_diag.error("E2033", "Missing field '" + info.fields[i].name + "' in '" + node.structName + "' literal",
                         node.location, node.structName.length());
        }
    }

    node.inferredType = Type::makeStruct(node.structName);
}

void SemanticAnalyzer::visit(MemberExpr& node) {
    node.object->accept(*this);
    auto objT = node.object->inferredType;
    if (!objT || !objT->isStruct()) {
        m_diag.error("E2034", "Cannot access field '" + node.member + "' on non-struct type " +
                                  (objT ? objT->name : "unknown"),
                     node.location, node.member.length());
        node.inferredType = Type::makeInt();
        return;
    }

    auto sit = m_structs.find(objT->name);
    if (sit == m_structs.end()) {
        m_diag.error("E2032", "Unknown struct type '" + objT->name + "'",
                     node.location, objT->name.length());
        node.inferredType = Type::makeInt();
        return;
    }

    auto fit = sit->second.fieldIndices.find(node.member);
    if (fit == sit->second.fieldIndices.end()) {
        m_diag.error("E2035", "Struct '" + objT->name + "' has no field named '" + node.member + "'",
                     node.location, node.member.length());
        node.inferredType = Type::makeInt();
        return;
    }

    node.fieldIndex = fit->second;
    node.inferredType = sit->second.fields[node.fieldIndex].type;
}

void SemanticAnalyzer::visit(MemberAssignExpr& node) {
    node.object->accept(*this);
    node.value->accept(*this);

    if (auto* id = dynamic_cast<IdentifierExpr*>(node.object.get())) {
        const VariableSymbol* sym = m_currentScope->lookupVariable(id->name);
        if (sym && sym->isConst) {
            m_diag.error("E2010", "Cannot mutate field of constant '" + id->name + "'",
                         node.object->location, id->name.length());
        }
    }

    auto objT = node.object->inferredType;
    if (!objT || !objT->isStruct()) {
        m_diag.error("E2034", "Cannot assign field '" + node.member + "' on non-struct type " +
                                  (objT ? objT->name : "unknown"),
                     node.location, node.member.length());
        node.inferredType = Type::makeInt();
        return;
    }

    auto sit = m_structs.find(objT->name);
    if (sit == m_structs.end()) {
        m_diag.error("E2032", "Unknown struct type '" + objT->name + "'",
                     node.location, objT->name.length());
        node.inferredType = Type::makeInt();
        return;
    }

    auto fit = sit->second.fieldIndices.find(node.member);
    if (fit == sit->second.fieldIndices.end()) {
        m_diag.error("E2035", "Struct '" + objT->name + "' has no field named '" + node.member + "'",
                     node.location, node.member.length());
        node.inferredType = Type::makeInt();
        return;
    }

    node.fieldIndex = fit->second;
    auto fieldT = sit->second.fields[node.fieldIndex].type;
    auto valT = node.value->inferredType;
    if (fieldT && valT && *fieldT != *valT) {
        m_diag.error("E2011", "Cannot assign value of type " + valT->name + " to field '" + node.member + "' of type " + fieldT->name,
                     node.value->location, exprHighlightLength(node.value.get()));
    }

    node.inferredType = fieldT;
}

void SemanticAnalyzer::visit(BlockStmt& node) {
    pushScope();
    for (auto& s : node.statements) {
        s->accept(*this);
    }
    popScope();
}

void SemanticAnalyzer::visit(VarDeclStmt& node) {
    std::shared_ptr<Type> varType = resolveType(node.declaredType, node.location);

    if (node.initializer) {
        node.initializer->accept(*this);
        auto initType = node.initializer->inferredType;

        if (!initType) {
            if (auto* arrLit = dynamic_cast<ArrayLiteralExpr*>(node.initializer.get())) {
                if (varType && varType->isArray() && varType->arraySize < 0) {
                    initType = varType;
                    arrLit->inferredType = varType;
                } else if (varType && varType->isArray() && varType->arraySize > 0) {
                    m_diag.error("E2014", "Fixed-size array " + varType->name + " cannot be initialized with empty '[]'",
                                 node.initializer->location, 2);
                    initType = varType;
                } else {
                    m_diag.error("E2026", "Cannot infer type of empty array literal '[]'",
                                 node.initializer->location, 2, "add an explicit type like ': [int]'");
                    initType = Type::makeArray(Type::makeInt());
                }
            }
        }

        if (varType) {
            if (initType && *varType != *initType) {
                m_diag.error("E2014", "Type mismatch in variable declaration: declared " + varType->name + " but initialized with " + initType->name,
                             node.initializer->location, exprHighlightLength(node.initializer.get()));
            }
        } else {
            // Inferred type
            varType = initType ? initType : Type::makeInt();
            // Default variable binding to dynamic array unless declared fixed
            if (varType->isArray() && varType->arraySize >= 0) {
                varType = Type::makeArray(varType->elementType, -1);
            }
        }
    } else {
        if (!varType) {
            m_diag.error("E2015", "Variable '" + node.name + "' must have a type annotation or an initializer",
                         node.location, node.name.length());
            varType = Type::makeInt();
        }
    }

    VariableSymbol sym{node.name, varType, node.isConst, node.initializer != nullptr, node.location};
    if (!m_currentScope->defineVariable(sym)) {
        m_diag.error("E2016", "Variable '" + node.name + "' is already declared in this scope",
                     node.location, node.name.length());
    }
}

void SemanticAnalyzer::visit(ExprStmt& node) {
    if (node.expr) {
        node.expr->accept(*this);
    }
}

void SemanticAnalyzer::visit(IfStmt& node) {
    node.condition->accept(*this);
    if (node.condition->inferredType && !node.condition->inferredType->isBool()) {
        m_diag.error("E2017", "if condition must be a boolean expression, got " + node.condition->inferredType->name,
                     node.condition->location, exprHighlightLength(node.condition.get()));
    }

    if (node.thenBlock) {
        node.thenBlock->accept(*this);
    }
    if (node.elseBlock) {
        node.elseBlock->accept(*this);
    }
}

void SemanticAnalyzer::visit(WhileStmt& node) {
    node.condition->accept(*this);
    if (node.condition->inferredType && !node.condition->inferredType->isBool()) {
        m_diag.error("E2018", "while condition must be a boolean expression, got " + node.condition->inferredType->name,
                     node.condition->location, exprHighlightLength(node.condition.get()));
    }

    if (node.body) {
        m_loopDepth++;
        node.body->accept(*this);
        m_loopDepth--;
    }
}

void SemanticAnalyzer::visit(ForStmt& node) {
    if (node.range) {
        node.range->accept(*this);
    }

    pushScope();
    // Define iterator variable in the loop scope
    VariableSymbol iterSym{node.iteratorName, Type::makeInt(), false, true, node.location};
    m_currentScope->defineVariable(iterSym);

    if (node.body) {
        m_loopDepth++;
        // Visit body statements without an extra nested scope
        for (auto& s : node.body->statements) {
            s->accept(*this);
        }
        m_loopDepth--;
    }
    popScope();
}

void SemanticAnalyzer::visit(BreakStmt& node) {
    if (m_loopDepth <= 0) {
        m_diag.error("E2024", "'break' statement outside of loop", node.location, 5,
                     "'break' can only be used inside a 'while' or 'for' loop");
    }
}

void SemanticAnalyzer::visit(ContinueStmt& node) {
    if (m_loopDepth <= 0) {
        m_diag.error("E2025", "'continue' statement outside of loop", node.location, 8,
                     "'continue' can only be used inside a 'while' or 'for' loop");
    }
}

void SemanticAnalyzer::visit(ReturnStmt& node) {
    if (!m_currentFunction) {
        m_diag.error("E2019", "Return statement outside of function", node.location, 6);
        return;
    }

    auto expected = m_currentFunction->returnType;
    if (node.value) {
        node.value->accept(*this);
        auto got = node.value->inferredType;
        if (expected->isVoid()) {
            m_diag.error("E2020", "Void function '" + m_currentFunction->name + "' should not return a value",
                         node.value->location, exprHighlightLength(node.value.get()));
        } else if (got && *expected != *got) {
            m_diag.error("E2021", "Mismatched return type: expected " + expected->name + ", got " + got->name,
                         node.value->location, exprHighlightLength(node.value.get()));
        }
    } else {
        if (!expected->isVoid()) {
            m_diag.error("E2022", "Non-void function '" + m_currentFunction->name + "' must return a value of type " + expected->name,
                         node.location, 6);
        }
    }
}

void SemanticAnalyzer::visit(StructDecl& node) {
    (void)node;
}

void SemanticAnalyzer::visit(FunctionDecl& node) {
    m_currentFunction = &node;
    int prevLoopDepth = m_loopDepth;
    m_loopDepth = 0;
    pushScope();

    for (const auto& param : node.params) {
        VariableSymbol sym{param.name, param.type, false, true, param.location};
        if (!m_currentScope->defineVariable(sym)) {
            m_diag.error("E2023", "Duplicate parameter name '" + param.name + "' in function '" + node.name + "'",
                         param.location, param.name.length());
        }
    }

    if (node.body) {
        // Statements in function body
        for (auto& s : node.body->statements) {
            s->accept(*this);
        }
    }

    auto alwaysReturns = [](auto& self, const Stmt* stmt) -> bool {
        if (!stmt) return false;
        if (dynamic_cast<const ReturnStmt*>(stmt)) return true;
        if (const auto* blk = dynamic_cast<const BlockStmt*>(stmt)) {
            for (const auto& s : blk->statements) {
                if (self(self, s.get())) return true;
            }
            return false;
        }
        if (const auto* ifs = dynamic_cast<const IfStmt*>(stmt)) {
            return ifs->elseBlock != nullptr &&
                   self(self, ifs->thenBlock.get()) &&
                   self(self, ifs->elseBlock.get());
        }
        return false;
    };

    if (node.returnType && !node.returnType->isVoid()) {
        if (!node.body || !alwaysReturns(alwaysReturns, node.body.get())) {
            m_diag.error("E2022",
                         "Non-void function '" + node.name + "' may exit without returning a value of type " + node.returnType->name,
                         node.location, node.name.length());
        }
    }

    popScope();
    m_loopDepth = prevLoopDepth;
    m_currentFunction = nullptr;
}

void SemanticAnalyzer::visit(Program& node) {
    (void)node;
    // Handled in analyze()
}

} // namespace ipar

#pragma once

#include "ipar/ast/AST.h"
#include "ipar/diagnostics/Diagnostic.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <memory>

namespace ipar {

struct VariableSymbol {
    std::string name;
    std::shared_ptr<Type> type;
    bool isConst{false};
    bool isInitialized{false};
    SourceLocation location;
};

struct FunctionSignature {
    std::string name;
    std::vector<std::shared_ptr<Type>> paramTypes;
    std::shared_ptr<Type> returnType;
    bool isBuiltin{false};
    SourceLocation location;
};

class Scope {
public:
    explicit Scope(std::shared_ptr<Scope> parent = nullptr) : m_parent(std::move(parent)) {}

    bool defineVariable(const VariableSymbol& sym) {
        if (m_variables.find(sym.name) != m_variables.end()) {
            return false; // Already declared in this scope
        }
        m_variables[sym.name] = sym;
        return true;
    }

    const VariableSymbol* lookupVariable(const std::string& name) const {
        auto it = m_variables.find(name);
        if (it != m_variables.end()) {
            return &it->second;
        }
        if (m_parent) {
            return m_parent->lookupVariable(name);
        }
        return nullptr;
    }

    std::shared_ptr<Scope> getParent() const { return m_parent; }

private:
    std::shared_ptr<Scope> m_parent;
    std::unordered_map<std::string, VariableSymbol> m_variables;
};

class SemanticAnalyzer : public ASTVisitor {
public:
    explicit SemanticAnalyzer(DiagnosticEngine& diag);

    bool analyze(Program& program);

    // Visitor methods
    void visit(IntLiteralExpr& node) override;
    void visit(FloatLiteralExpr& node) override;
    void visit(BoolLiteralExpr& node) override;
    void visit(StringLiteralExpr& node) override;
    void visit(CharLiteralExpr& node) override;
    void visit(IdentifierExpr& node) override;
    void visit(BinaryExpr& node) override;
    void visit(UnaryExpr& node) override;
    void visit(CallExpr& node) override;
    void visit(AssignExpr& node) override;
    void visit(UpdateExpr& node) override;
    void visit(RangeExpr& node) override;
    void visit(ArrayLiteralExpr& node) override;
    void visit(IndexExpr& node) override;
    void visit(IndexAssignExpr& node) override;
    void visit(StructLiteralExpr& node) override;
    void visit(MemberExpr& node) override;
    void visit(MemberAssignExpr& node) override;

    void visit(BlockStmt& node) override;
    void visit(VarDeclStmt& node) override;
    void visit(ExprStmt& node) override;
    void visit(IfStmt& node) override;
    void visit(WhileStmt& node) override;
    void visit(ForStmt& node) override;
    void visit(BreakStmt& node) override;
    void visit(ContinueStmt& node) override;
    void visit(ReturnStmt& node) override;

    void visit(StructDecl& node) override;
    void visit(FunctionDecl& node) override;
    void visit(Program& node) override;

    // Helper queries
    const FunctionSignature* lookupFunction(const std::string& name, const std::vector<std::shared_ptr<Type>>& argTypes) const;
    const std::vector<FunctionSignature>* lookupFunctionsByName(const std::string& name) const;

private:
    void pushScope();
    void popScope();
    void registerBuiltins();

    struct StructInfo {
        std::string name;
        std::vector<StructFieldDecl> fields;
        std::unordered_map<std::string, size_t> fieldIndices;
    };

    std::shared_ptr<Type> resolveType(const std::shared_ptr<Type>& type, SourceLocation loc);

    DiagnosticEngine& m_diag;
    std::shared_ptr<Scope> m_currentScope;
    std::unordered_map<std::string, std::vector<FunctionSignature>> m_functions;
    std::unordered_map<std::string, StructInfo> m_structs;
    const FunctionDecl* m_currentFunction{nullptr};
    int m_loopDepth{0};
};

} // namespace ipar

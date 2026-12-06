#pragma once

#include "ipar/ast/AST.h"
#include "ipar/ir/IR.h"
#include "ipar/diagnostics/Diagnostic.h"
#include <unordered_map>
#include <memory>

namespace ipar {

class IRGenerator : public ASTVisitor {
public:
    explicit IRGenerator(DiagnosticEngine& diag);

    std::unique_ptr<IRModule> generate(Program& program);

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

private:
    std::string newReg();
    std::string newLabel(const std::string& prefix = "L");
    void emit(std::unique_ptr<IRInstruction> inst);
    void emitAlloca(const std::string& regName, IRType type);
    void setBlock(IRBasicBlock* block);

    IRType astTypeToIRType(const Type* type) const;

    DiagnosticEngine& m_diag;
    std::unique_ptr<IRModule> m_module;
    IRFunction* m_currentFunction{nullptr};
    IRBasicBlock* m_currentBlock{nullptr};

    size_t m_regCounter{0};
    size_t m_labelCounter{0};

    // Symbol environment: maps variable name to its alloca pointer reg
    struct Env {
        std::unordered_map<std::string, IROperand> vars;
        std::shared_ptr<Env> parent;
    };
    std::shared_ptr<Env> m_env;

    void pushEnv();
    void popEnv();
    void defineVar(const std::string& name, IROperand ptr);
    IROperand lookupVar(const std::string& name) const;

    // Evaluated expression result operand
    IROperand m_lastValue;
    std::vector<VarDeclStmt*> m_pendingGlobalInits;
    std::unordered_map<std::string, size_t> m_structFieldCounts;

    struct LoopTarget {
        std::string continueLabel;
        std::string breakLabel;
    };
    std::vector<LoopTarget> m_loopStack;
};

} // namespace ipar

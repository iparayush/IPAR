#pragma once

#include "ipar/diagnostics/SourceLocation.h"
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <string_view>

namespace ipar {

enum class TypeKind {
    Void,
    Int,
    Float,
    Bool,
    String,
    Char,
    Array,
    Struct,
    Custom
};

struct Type {
    TypeKind kind;
    std::string name;
    std::shared_ptr<Type> elementType;
    int64_t arraySize{-1};

    Type(TypeKind k, std::string n = "", std::shared_ptr<Type> elem = nullptr, int64_t arrSize = -1)
        : kind(k), name(std::move(n)), elementType(std::move(elem)), arraySize(arrSize) {
        if (name.empty()) {
            switch (kind) {
                case TypeKind::Void: name = "void"; break;
                case TypeKind::Int: name = "int"; break;
                case TypeKind::Float: name = "float"; break;
                case TypeKind::Bool: name = "bool"; break;
                case TypeKind::String: name = "string"; break;
                case TypeKind::Char: name = "char"; break;
                case TypeKind::Array:
                    name = "[" + (elementType ? elementType->name : "unknown") +
                           (arraySize >= 0 ? "; " + std::to_string(arraySize) : "") + "]";
                    break;
                case TypeKind::Struct: name = "struct"; break;
                case TypeKind::Custom: name = "custom"; break;
            }
        }
    }

    bool isVoid() const { return kind == TypeKind::Void; }
    bool isInt() const { return kind == TypeKind::Int; }
    bool isFloat() const { return kind == TypeKind::Float; }
    bool isBool() const { return kind == TypeKind::Bool; }
    bool isString() const { return kind == TypeKind::String; }
    bool isChar() const { return kind == TypeKind::Char; }
    bool isArray() const { return kind == TypeKind::Array; }
    bool isStruct() const { return kind == TypeKind::Struct; }

    bool operator==(const Type& other) const {
        if (kind != other.kind) return false;
        if (kind == TypeKind::Array) {
            if (!elementType || !other.elementType) return elementType == other.elementType;
            if (*elementType != *other.elementType) return false;
            if (arraySize >= 0 && other.arraySize >= 0 && arraySize != other.arraySize) return false;
            return true;
        }
        return name == other.name;
    }
    bool operator!=(const Type& other) const {
        return !(*this == other);
    }

    static std::shared_ptr<Type> makeInt() { return std::make_shared<Type>(TypeKind::Int); }
    static std::shared_ptr<Type> makeFloat() { return std::make_shared<Type>(TypeKind::Float); }
    static std::shared_ptr<Type> makeBool() { return std::make_shared<Type>(TypeKind::Bool); }
    static std::shared_ptr<Type> makeString() { return std::make_shared<Type>(TypeKind::String); }
    static std::shared_ptr<Type> makeChar() { return std::make_shared<Type>(TypeKind::Char); }
    static std::shared_ptr<Type> makeVoid() { return std::make_shared<Type>(TypeKind::Void); }
    static std::shared_ptr<Type> makeArray(std::shared_ptr<Type> elem, int64_t size = -1) {
        return std::make_shared<Type>(TypeKind::Array, "", std::move(elem), size);
    }
    static std::shared_ptr<Type> makeStruct(std::string structName) {
        return std::make_shared<Type>(TypeKind::Struct, std::move(structName));
    }
};

enum class BinaryOp {
    Add, Sub, Mul, Div, Mod,
    Equal, NotEqual, Less, Greater, LessEqual, GreaterEqual,
    And, Or
};

std::string_view binaryOpToString(BinaryOp op);

enum class UnaryOp {
    Neg,
    Not
};

std::string_view unaryOpToString(UnaryOp op);

// Forward declarations
class ASTVisitor;

struct ASTNode {
    SourceLocation location;
    virtual ~ASTNode() = default;
    virtual void accept(ASTVisitor& visitor) = 0;
};

struct Expr : public ASTNode {
    std::shared_ptr<Type> inferredType;
};

struct Stmt : public ASTNode {};

// Expressions
struct IntLiteralExpr : public Expr {
    int64_t value{0};
    IntLiteralExpr(int64_t val, SourceLocation loc) : value(val) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct FloatLiteralExpr : public Expr {
    double value{0.0};
    FloatLiteralExpr(double val, SourceLocation loc) : value(val) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct BoolLiteralExpr : public Expr {
    bool value{false};
    BoolLiteralExpr(bool val, SourceLocation loc) : value(val) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct StringLiteralExpr : public Expr {
    std::string value;
    StringLiteralExpr(std::string val, SourceLocation loc) : value(std::move(val)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct CharLiteralExpr : public Expr {
    char value{'\0'};
    CharLiteralExpr(char val, SourceLocation loc) : value(val) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct IdentifierExpr : public Expr {
    std::string name;
    IdentifierExpr(std::string n, SourceLocation loc) : name(std::move(n)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct BinaryExpr : public Expr {
    BinaryOp op;
    std::unique_ptr<Expr> lhs;
    std::unique_ptr<Expr> rhs;
    BinaryExpr(BinaryOp o, std::unique_ptr<Expr> l, std::unique_ptr<Expr> r, SourceLocation loc)
        : op(o), lhs(std::move(l)), rhs(std::move(r)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct UnaryExpr : public Expr {
    UnaryOp op;
    std::unique_ptr<Expr> operand;
    UnaryExpr(UnaryOp o, std::unique_ptr<Expr> opnd, SourceLocation loc)
        : op(o), operand(std::move(opnd)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct CallExpr : public Expr {
    std::string callee;
    std::vector<std::unique_ptr<Expr>> args;
    CallExpr(std::string c, std::vector<std::unique_ptr<Expr>> a, SourceLocation loc)
        : callee(std::move(c)), args(std::move(a)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct AssignExpr : public Expr {
    std::string name;
    std::unique_ptr<Expr> value;
    AssignExpr(std::string n, std::unique_ptr<Expr> val, SourceLocation loc)
        : name(std::move(n)), value(std::move(val)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct UpdateExpr : public Expr {
    std::string name;
    bool isIncrement{true};
    bool isPrefix{false};
    UpdateExpr(std::string n, bool inc, bool pre, SourceLocation loc)
        : name(std::move(n)), isIncrement(inc), isPrefix(pre) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct RangeExpr : public Expr {
    std::unique_ptr<Expr> start;
    std::unique_ptr<Expr> end;
    RangeExpr(std::unique_ptr<Expr> s, std::unique_ptr<Expr> e, SourceLocation loc)
        : start(std::move(s)), end(std::move(e)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct ArrayLiteralExpr : public Expr {
    std::vector<std::unique_ptr<Expr>> elements;
    ArrayLiteralExpr(std::vector<std::unique_ptr<Expr>> elems, SourceLocation loc)
        : elements(std::move(elems)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct IndexExpr : public Expr {
    std::unique_ptr<Expr> array;
    std::unique_ptr<Expr> index;
    IndexExpr(std::unique_ptr<Expr> arr, std::unique_ptr<Expr> idx, SourceLocation loc)
        : array(std::move(arr)), index(std::move(idx)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct IndexAssignExpr : public Expr {
    std::unique_ptr<Expr> array;
    std::unique_ptr<Expr> index;
    std::unique_ptr<Expr> value;
    IndexAssignExpr(std::unique_ptr<Expr> arr, std::unique_ptr<Expr> idx, std::unique_ptr<Expr> val, SourceLocation loc)
        : array(std::move(arr)), index(std::move(idx)), value(std::move(val)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct StructLiteralField {
    std::string name;
    std::unique_ptr<Expr> value;
    SourceLocation location;
    size_t resolvedIndex{0};
};

struct StructLiteralExpr : public Expr {
    std::string structName;
    std::vector<StructLiteralField> fields;
    StructLiteralExpr(std::string name, std::vector<StructLiteralField> f, SourceLocation loc)
        : structName(std::move(name)), fields(std::move(f)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct MemberExpr : public Expr {
    std::unique_ptr<Expr> object;
    std::string member;
    size_t fieldIndex{0};
    MemberExpr(std::unique_ptr<Expr> obj, std::string mem, SourceLocation loc)
        : object(std::move(obj)), member(std::move(mem)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct MemberAssignExpr : public Expr {
    std::unique_ptr<Expr> object;
    std::string member;
    std::unique_ptr<Expr> value;
    size_t fieldIndex{0};
    MemberAssignExpr(std::unique_ptr<Expr> obj, std::string mem, std::unique_ptr<Expr> val, SourceLocation loc)
        : object(std::move(obj)), member(std::move(mem)), value(std::move(val)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

// Statements
struct BlockStmt : public Stmt {
    std::vector<std::unique_ptr<Stmt>> statements;
    explicit BlockStmt(SourceLocation loc) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct VarDeclStmt : public Stmt {
    bool isConst{false};
    std::string name;
    std::shared_ptr<Type> declaredType;
    std::unique_ptr<Expr> initializer;
    VarDeclStmt(bool isC, std::string n, std::shared_ptr<Type> dt, std::unique_ptr<Expr> init, SourceLocation loc)
        : isConst(isC), name(std::move(n)), declaredType(std::move(dt)), initializer(std::move(init)) {
        location = loc;
    }
    void accept(ASTVisitor& visitor) override;
};

struct ExprStmt : public Stmt {
    std::unique_ptr<Expr> expr;
    ExprStmt(std::unique_ptr<Expr> e, SourceLocation loc) : expr(std::move(e)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct IfStmt : public Stmt {
    std::unique_ptr<Expr> condition;
    std::unique_ptr<BlockStmt> thenBlock;
    std::unique_ptr<Stmt> elseBlock; // Can be BlockStmt or nested IfStmt (else if)
    IfStmt(std::unique_ptr<Expr> cond, std::unique_ptr<BlockStmt> thenB, std::unique_ptr<Stmt> elseB, SourceLocation loc)
        : condition(std::move(cond)), thenBlock(std::move(thenB)), elseBlock(std::move(elseB)) {
        location = loc;
    }
    void accept(ASTVisitor& visitor) override;
};

struct WhileStmt : public Stmt {
    std::unique_ptr<Expr> condition;
    std::unique_ptr<BlockStmt> body;
    WhileStmt(std::unique_ptr<Expr> cond, std::unique_ptr<BlockStmt> b, SourceLocation loc)
        : condition(std::move(cond)), body(std::move(b)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct ForStmt : public Stmt {
    std::string iteratorName;
    std::unique_ptr<RangeExpr> range;
    std::unique_ptr<BlockStmt> body;
    ForStmt(std::string name, std::unique_ptr<RangeExpr> r, std::unique_ptr<BlockStmt> b, SourceLocation loc)
        : iteratorName(std::move(name)), range(std::move(r)), body(std::move(b)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct ReturnStmt : public Stmt {
    std::unique_ptr<Expr> value;
    ReturnStmt(std::unique_ptr<Expr> val, SourceLocation loc) : value(std::move(val)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct BreakStmt : public Stmt {
    explicit BreakStmt(SourceLocation loc) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct ContinueStmt : public Stmt {
    explicit ContinueStmt(SourceLocation loc) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct FunctionParam {
    std::string name;
    std::shared_ptr<Type> type;
    SourceLocation location;
};

struct FunctionDecl : public ASTNode {
    std::string name;
    std::vector<FunctionParam> params;
    std::shared_ptr<Type> returnType;
    std::unique_ptr<BlockStmt> body;
    FunctionDecl(std::string n, std::vector<FunctionParam> p, std::shared_ptr<Type> ret, std::unique_ptr<BlockStmt> b, SourceLocation loc)
        : name(std::move(n)), params(std::move(p)), returnType(std::move(ret)), body(std::move(b)) {
        location = loc;
    }
    void accept(ASTVisitor& visitor) override;
};

struct StructFieldDecl {
    std::string name;
    std::shared_ptr<Type> type;
    SourceLocation location;
};

struct StructDecl : public ASTNode {
    std::string name;
    std::vector<StructFieldDecl> fields;
    StructDecl(std::string n, std::vector<StructFieldDecl> f, SourceLocation loc)
        : name(std::move(n)), fields(std::move(f)) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

struct ImportDecl {
    std::string path;
    SourceLocation location;
};

struct Program : public ASTNode {
    std::vector<ImportDecl> imports;
    std::vector<std::unique_ptr<StructDecl>> structs;
    std::vector<std::unique_ptr<FunctionDecl>> functions;
    std::vector<std::unique_ptr<VarDeclStmt>> globals;
    explicit Program(SourceLocation loc = {}) { location = loc; }
    void accept(ASTVisitor& visitor) override;
};

class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;
    virtual void visit(IntLiteralExpr& node) = 0;
    virtual void visit(FloatLiteralExpr& node) = 0;
    virtual void visit(BoolLiteralExpr& node) = 0;
    virtual void visit(StringLiteralExpr& node) = 0;
    virtual void visit(CharLiteralExpr& node) = 0;
    virtual void visit(IdentifierExpr& node) = 0;
    virtual void visit(BinaryExpr& node) = 0;
    virtual void visit(UnaryExpr& node) = 0;
    virtual void visit(CallExpr& node) = 0;
    virtual void visit(AssignExpr& node) = 0;
    virtual void visit(UpdateExpr& node) = 0;
    virtual void visit(RangeExpr& node) = 0;
    virtual void visit(ArrayLiteralExpr& node) = 0;
    virtual void visit(IndexExpr& node) = 0;
    virtual void visit(IndexAssignExpr& node) = 0;
    virtual void visit(StructLiteralExpr& node) = 0;
    virtual void visit(MemberExpr& node) = 0;
    virtual void visit(MemberAssignExpr& node) = 0;

    virtual void visit(BlockStmt& node) = 0;
    virtual void visit(VarDeclStmt& node) = 0;
    virtual void visit(ExprStmt& node) = 0;
    virtual void visit(IfStmt& node) = 0;
    virtual void visit(WhileStmt& node) = 0;
    virtual void visit(ForStmt& node) = 0;
    virtual void visit(BreakStmt& node) = 0;
    virtual void visit(ContinueStmt& node) = 0;
    virtual void visit(ReturnStmt& node) = 0;

    virtual void visit(StructDecl& node) = 0;
    virtual void visit(FunctionDecl& node) = 0;
    virtual void visit(Program& node) = 0;
};

} // namespace ipar

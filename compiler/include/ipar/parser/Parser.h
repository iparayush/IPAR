#pragma once

#include "ipar/ast/AST.h"
#include "ipar/lexer/Token.h"
#include "ipar/diagnostics/Diagnostic.h"
#include <vector>
#include <memory>

namespace ipar {

class Parser {
public:
    Parser(std::vector<Token> tokens, DiagnosticEngine& diag);

    std::unique_ptr<Program> parseProgram();

private:
    const Token& peek() const;
    const Token& peekNext() const;
    const Token& previous() const;
    bool isAtEnd() const;
    const Token& advance();
    bool check(TokenType type) const;
    bool match(TokenType type);
    bool match(std::initializer_list<TokenType> types);
    const Token& consume(TokenType type, const std::string& message, const std::string& help = "");

    void synchronize();

    // Declarations
    std::unique_ptr<StructDecl> parseStruct();
    std::unique_ptr<FunctionDecl> parseFunction();
    std::unique_ptr<VarDeclStmt> parseVarDecl(bool isConst);

    // Statements
    std::unique_ptr<Stmt> parseStatement();
    std::unique_ptr<BlockStmt> parseBlock();
    std::unique_ptr<Stmt> parseIfStatement();
    std::unique_ptr<Stmt> parseWhileStatement();
    std::unique_ptr<Stmt> parseForStatement();
    std::unique_ptr<Stmt> parseReturnStatement();
    std::unique_ptr<Stmt> parseExpressionStatement();

    // Expressions
    std::unique_ptr<Expr> parseExpression();
    std::unique_ptr<Expr> parseAssignment();
    std::unique_ptr<Expr> parseLogicalOr();
    std::unique_ptr<Expr> parseLogicalAnd();
    std::unique_ptr<Expr> parseEquality();
    std::unique_ptr<Expr> parseComparison();
    std::unique_ptr<Expr> parseRange();
    std::unique_ptr<Expr> parseTerm();
    std::unique_ptr<Expr> parseFactor();
    std::unique_ptr<Expr> parseUnary();
    std::unique_ptr<Expr> parsePrimary();

    // Types
    std::shared_ptr<Type> parseType();

    std::vector<Token> m_tokens;
    DiagnosticEngine& m_diag;
    size_t m_current{0};
    bool m_allowStructLiteral{true};
};

} // namespace ipar

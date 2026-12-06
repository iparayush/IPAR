#include "ipar/parser/Parser.h"

namespace ipar {

Parser::Parser(std::vector<Token> tokens, DiagnosticEngine& diag)
    : m_tokens(std::move(tokens)), m_diag(diag) {}

const Token& Parser::peek() const {
    static const Token kEmptyEof{};
    if (m_tokens.empty()) return kEmptyEof;
    if (m_current >= m_tokens.size()) return m_tokens.back();
    return m_tokens[m_current];
}

const Token& Parser::peekNext() const {
    static const Token kEmptyEof{};
    if (m_tokens.empty()) return kEmptyEof;
    if (m_current + 1 >= m_tokens.size()) return m_tokens.back();
    return m_tokens[m_current + 1];
}

const Token& Parser::previous() const {
    static const Token kEmptyEof{};
    if (m_tokens.empty()) return kEmptyEof;
    if (m_current == 0) return m_tokens[0];
    return m_tokens[m_current - 1];
}

bool Parser::isAtEnd() const {
    return peek().type == TokenType::Eof;
}

const Token& Parser::advance() {
    if (!isAtEnd()) m_current++;
    return previous();
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) return false;
    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

bool Parser::match(std::initializer_list<TokenType> types) {
    for (auto type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }
    return false;
}

const Token& Parser::consume(TokenType type, const std::string& message, const std::string& help) {
    if (check(type)) return advance();
    const Token& tok = peek();
    m_diag.error("E1001", message, tok.location, tok.length(), help);
    return tok;
}

void Parser::synchronize() {
    advance();
    while (!isAtEnd()) {
        if (previous().type == TokenType::Semicolon) return;
        switch (peek().type) {
            case TokenType::KwFn:
            case TokenType::KwStruct:
            case TokenType::KwImport:
            case TokenType::KwLet:
            case TokenType::KwConst:
            case TokenType::KwIf:
            case TokenType::KwWhile:
            case TokenType::KwFor:
            case TokenType::KwBreak:
            case TokenType::KwContinue:
            case TokenType::KwReturn:
                return;
            default:
                break;
        }
        advance();
    }
}

std::shared_ptr<Type> Parser::parseType() {
    if (match(TokenType::KwInt)) return Type::makeInt();
    if (match(TokenType::KwFloat)) return Type::makeFloat();
    if (match(TokenType::KwBool)) return Type::makeBool();
    if (match(TokenType::KwString)) return Type::makeString();
    if (match(TokenType::KwChar)) return Type::makeChar();
    if (match(TokenType::KwVoid)) return Type::makeVoid();

    if (match(TokenType::LBracket)) {
        auto elem = parseType();
        int64_t fixedSize = -1;
        if (match(TokenType::Semicolon)) {
            const Token& sz = consume(TokenType::IntLiteral, "Expected fixed array size integer",
                                      "e.g. [int; 5]");
            if (sz.type == TokenType::IntLiteral) {
                fixedSize = sz.intValue;
            }
        }
        consume(TokenType::RBracket, "Expected ']' after array element type");
        return Type::makeArray(elem, fixedSize);
    }

    if (match(TokenType::Identifier)) {
        return std::make_shared<Type>(TypeKind::Custom, previous().lexeme);
    }

    const Token& tok = peek();
    m_diag.error("E1002", "Expected type name, found '" + tok.lexeme + "'", tok.location, tok.length(),
                 "supported types: int, float, bool, string, char, void");
    return nullptr;
}

std::unique_ptr<StructDecl> Parser::parseStruct() {
    SourceLocation loc = previous().location;
    const Token& nameTok = consume(TokenType::Identifier, "Expected struct name after 'struct'");
    std::string name = nameTok.lexeme;

    consume(TokenType::LBrace, "Expected '{' after struct name");
    std::vector<StructFieldDecl> fields;

    while (!check(TokenType::RBrace) && !isAtEnd()) {
        const Token& fieldNameTok = consume(TokenType::Identifier, "Expected field name in struct");
        consume(TokenType::Colon, "Expected ':' after field name '" + fieldNameTok.lexeme + "'");
        auto fieldType = parseType();
        fields.push_back({fieldNameTok.lexeme, fieldType, fieldNameTok.location});

        if (!match(TokenType::Comma) && !match(TokenType::Semicolon)) {
            if (!check(TokenType::RBrace)) {
                consume(TokenType::Comma, "Expected ',' or '}' after struct field");
                break;
            }
        }
    }

    consume(TokenType::RBrace, "Expected '}' after struct body");
    return std::make_unique<StructDecl>(name, std::move(fields), loc);
}

std::unique_ptr<FunctionDecl> Parser::parseFunction() {
    SourceLocation loc = previous().location; // 'fn' token location
    const Token& nameTok = consume(TokenType::Identifier, "Expected function name after 'fn'");
    std::string name = nameTok.lexeme;

    consume(TokenType::LParen, "Expected '(' after function name", "e.g. fn " + name + "()");

    std::vector<FunctionParam> params;
    if (!check(TokenType::RParen)) {
        do {
            const Token& paramNameTok = consume(TokenType::Identifier, "Expected parameter name");
            consume(TokenType::Colon, "Expected ':' after parameter name '" + paramNameTok.lexeme + "'",
                    "e.g. " + paramNameTok.lexeme + ": int");
            auto paramType = parseType();
            params.push_back({paramNameTok.lexeme, paramType, paramNameTok.location});
        } while (match(TokenType::Comma));
    }
    consume(TokenType::RParen, "Expected ')' after parameter list");

    std::shared_ptr<Type> returnType = Type::makeVoid();
    if (match(TokenType::Arrow)) {
        returnType = parseType();
    }

    consume(TokenType::LBrace, "Expected '{' to start function body");
    auto body = parseBlock();

    return std::make_unique<FunctionDecl>(name, std::move(params), returnType, std::move(body), loc);
}

std::unique_ptr<VarDeclStmt> Parser::parseVarDecl(bool isConst) {
    SourceLocation loc = previous().location;
    const Token& nameTok = consume(TokenType::Identifier, "Expected variable name");
    std::string name = nameTok.lexeme;

    std::shared_ptr<Type> declaredType = nullptr;
    if (match(TokenType::Colon)) {
        declaredType = parseType();
    }

    std::unique_ptr<Expr> initializer = nullptr;
    if (match(TokenType::Equal)) {
        initializer = parseExpression();
    } else if (isConst) {
        m_diag.error("E1003", "Constant '" + name + "' must have an initializer", loc, name.length(),
                     "e.g. const " + name + " = <value>;");
    }

    consume(TokenType::Semicolon, "Expected ';' after variable declaration",
            "add ';' at the end of the declaration");

    return std::make_unique<VarDeclStmt>(isConst, name, declaredType, std::move(initializer), loc);
}

std::unique_ptr<BlockStmt> Parser::parseBlock() {
    SourceLocation loc = previous().location;
    auto block = std::make_unique<BlockStmt>(loc);

    while (!check(TokenType::RBrace) && !isAtEnd()) {
        size_t before = m_current;
        auto stmt = parseStatement();
        if (stmt) {
            block->statements.push_back(std::move(stmt));
        }
        if (m_current == before && !isAtEnd()) {
            synchronize();
        }
    }

    consume(TokenType::RBrace, "Expected '}' after block");
    return block;
}

std::unique_ptr<Stmt> Parser::parseIfStatement() {
    SourceLocation loc = previous().location; // 'if'
    bool prevAllow = m_allowStructLiteral;
    m_allowStructLiteral = false;
    auto condition = parseExpression();
    m_allowStructLiteral = prevAllow;

    consume(TokenType::LBrace, "Expected '{' after if condition");
    auto thenBlock = parseBlock();

    std::unique_ptr<Stmt> elseBlock = nullptr;
    if (match(TokenType::KwElse)) {
        if (match(TokenType::KwIf)) {
            elseBlock = parseIfStatement();
        } else {
            consume(TokenType::LBrace, "Expected '{' after else");
            elseBlock = parseBlock();
        }
    }

    return std::make_unique<IfStmt>(std::move(condition), std::move(thenBlock), std::move(elseBlock), loc);
}

std::unique_ptr<Stmt> Parser::parseWhileStatement() {
    SourceLocation loc = previous().location; // 'while'
    bool prevAllow = m_allowStructLiteral;
    m_allowStructLiteral = false;
    auto condition = parseExpression();
    m_allowStructLiteral = prevAllow;

    consume(TokenType::LBrace, "Expected '{' after while condition");
    auto body = parseBlock();

    return std::make_unique<WhileStmt>(std::move(condition), std::move(body), loc);
}

std::unique_ptr<Stmt> Parser::parseForStatement() {
    SourceLocation loc = previous().location; // 'for'
    const Token& iterTok = consume(TokenType::Identifier, "Expected iterator variable name");
    std::string iterName = iterTok.lexeme;

    consume(TokenType::KwIn, "Expected 'in' after iterator variable", "e.g. for " + iterName + " in 0..10");

    bool prevAllow = m_allowStructLiteral;
    m_allowStructLiteral = false;
    auto rangeExpr = parseRange();
    m_allowStructLiteral = prevAllow;
    std::unique_ptr<RangeExpr> range;
    if (dynamic_cast<RangeExpr*>(rangeExpr.get()) != nullptr) {
        range.reset(static_cast<RangeExpr*>(rangeExpr.release()));
    } else {
        SourceLocation errLoc = rangeExpr ? rangeExpr->location : loc;
        m_diag.error("E1004", "Expected range expression 'start..end' in for loop", errLoc, 1,
                     "use 'for " + iterName + " in start..end { ... }'");
        range = std::make_unique<RangeExpr>(
            std::make_unique<IntLiteralExpr>(0, errLoc),
            std::make_unique<IntLiteralExpr>(0, errLoc),
            errLoc);
    }

    consume(TokenType::LBrace, "Expected '{' after for loop header");
    auto body = parseBlock();

    return std::make_unique<ForStmt>(iterName, std::move(range), std::move(body), loc);
}

std::unique_ptr<Stmt> Parser::parseReturnStatement() {
    SourceLocation loc = previous().location; // 'return'
    std::unique_ptr<Expr> val = nullptr;

    if (!check(TokenType::Semicolon) && !check(TokenType::RBrace) && !isAtEnd()) {
        val = parseExpression();
    }

    consume(TokenType::Semicolon, "Expected ';' after return statement",
            "add ';' at the end of the return statement");

    return std::make_unique<ReturnStmt>(std::move(val), loc);
}

std::unique_ptr<Stmt> Parser::parseExpressionStatement() {
    SourceLocation loc = peek().location;
    auto expr = parseExpression();

    consume(TokenType::Semicolon, "Expected ';' after expression",
            "add ';' at the end of the statement");

    return std::make_unique<ExprStmt>(std::move(expr), loc);
}

std::unique_ptr<Stmt> Parser::parseStatement() {
    if (match(TokenType::KwLet)) {
        return parseVarDecl(false);
    }
    if (match(TokenType::KwConst)) {
        return parseVarDecl(true);
    }
    if (match(TokenType::KwIf)) {
        return parseIfStatement();
    }
    if (match(TokenType::KwWhile)) {
        return parseWhileStatement();
    }
    if (match(TokenType::KwFor)) {
        return parseForStatement();
    }
    if (match(TokenType::KwBreak)) {
        SourceLocation loc = previous().location;
        consume(TokenType::Semicolon, "Expected ';' after 'break'", "add ';' after break");
        return std::make_unique<BreakStmt>(loc);
    }
    if (match(TokenType::KwContinue)) {
        SourceLocation loc = previous().location;
        consume(TokenType::Semicolon, "Expected ';' after 'continue'", "add ';' after continue");
        return std::make_unique<ContinueStmt>(loc);
    }
    if (match(TokenType::KwReturn)) {
        return parseReturnStatement();
    }
    if (match(TokenType::LBrace)) {
        return parseBlock();
    }

    return parseExpressionStatement();
}

std::unique_ptr<Program> Parser::parseProgram() {
    auto prog = std::make_unique<Program>(peek().location);

    while (!isAtEnd()) {
        if (match(TokenType::KwFn)) {
            auto fn = parseFunction();
            if (fn) {
                prog->functions.push_back(std::move(fn));
            }
        } else if (match(TokenType::KwImport)) {
            SourceLocation loc = previous().location;
            const Token& pathTok = consume(TokenType::StringLiteral, "Expected string literal path after 'import'",
                                           "e.g. import \"utils.ipar\";");
            consume(TokenType::Semicolon, "Expected ';' after import statement",
                    "add ';' at the end of import");
            if (pathTok.type == TokenType::StringLiteral) {
                prog->imports.push_back({pathTok.stringValue, loc});
            }
        } else if (match(TokenType::KwStruct)) {
            auto st = parseStruct();
            if (st) {
                prog->structs.push_back(std::move(st));
            }
        } else if (match(TokenType::KwLet)) {
            auto var = parseVarDecl(false);
            if (var) {
                prog->globals.push_back(std::move(var));
            }
        } else if (match(TokenType::KwConst)) {
            auto var = parseVarDecl(true);
            if (var) {
                prog->globals.push_back(std::move(var));
            }
        } else {
            const Token& tok = peek();
            m_diag.error("E1005", "Unexpected token '" + tok.lexeme + "' at top level", tok.location, tok.length(),
                         "top-level declarations must be functions ('fn') or variables ('let' / 'const')");
            synchronize();
        }
    }

    return prog;
}

// Expressions
std::unique_ptr<Expr> Parser::parseExpression() {
    return parseAssignment();
}

std::unique_ptr<Expr> Parser::parseAssignment() {
    auto expr = parseLogicalOr();

    if (match(TokenType::Equal)) {
        SourceLocation loc = previous().location;
        auto value = parseAssignment();

        IdentifierExpr* id = dynamic_cast<IdentifierExpr*>(expr.get());
        if (id) {
            return std::make_unique<AssignExpr>(id->name, std::move(value), loc);
        }

        IndexExpr* idxExpr = dynamic_cast<IndexExpr*>(expr.get());
        if (idxExpr) {
            return std::make_unique<IndexAssignExpr>(
                std::move(idxExpr->array), std::move(idxExpr->index), std::move(value), loc);
        }

        MemberExpr* memExpr = dynamic_cast<MemberExpr*>(expr.get());
        if (memExpr) {
            return std::make_unique<MemberAssignExpr>(
                std::move(memExpr->object), memExpr->member, std::move(value), loc);
        }

        m_diag.error("E1006", "Invalid assignment target", loc, 1, "can only assign to a variable, array element, or struct field");
    } else if (match({TokenType::PlusEqual, TokenType::MinusEqual, TokenType::StarEqual,
                      TokenType::SlashEqual, TokenType::PercentEqual})) {
        TokenType opTok = previous().type;
        SourceLocation loc = previous().location;
        BinaryOp binOp = BinaryOp::Add;
        switch (opTok) {
            case TokenType::PlusEqual: binOp = BinaryOp::Add; break;
            case TokenType::MinusEqual: binOp = BinaryOp::Sub; break;
            case TokenType::StarEqual: binOp = BinaryOp::Mul; break;
            case TokenType::SlashEqual: binOp = BinaryOp::Div; break;
            case TokenType::PercentEqual: binOp = BinaryOp::Mod; break;
            default: break;
        }
        auto rhs = parseAssignment();
        IdentifierExpr* id = dynamic_cast<IdentifierExpr*>(expr.get());
        if (id) {
            auto lhsRead = std::make_unique<IdentifierExpr>(id->name, id->location);
            auto combined = std::make_unique<BinaryExpr>(binOp, std::move(lhsRead), std::move(rhs), loc);
            return std::make_unique<AssignExpr>(id->name, std::move(combined), loc);
        }

        m_diag.error("E1006", "Invalid compound assignment target", loc, 2,
                     "can only apply compound assignment to a variable identifier");
    }

    return expr;
}

std::unique_ptr<Expr> Parser::parseLogicalOr() {
    auto expr = parseLogicalAnd();

    while (match(TokenType::PipePipe)) {
        SourceLocation loc = previous().location;
        auto rhs = parseLogicalAnd();
        expr = std::make_unique<BinaryExpr>(BinaryOp::Or, std::move(expr), std::move(rhs), loc);
    }

    return expr;
}

std::unique_ptr<Expr> Parser::parseLogicalAnd() {
    auto expr = parseEquality();

    while (match(TokenType::AmpAmp)) {
        SourceLocation loc = previous().location;
        auto rhs = parseEquality();
        expr = std::make_unique<BinaryExpr>(BinaryOp::And, std::move(expr), std::move(rhs), loc);
    }

    return expr;
}

std::unique_ptr<Expr> Parser::parseEquality() {
    auto expr = parseComparison();

    while (match({TokenType::EqualEqual, TokenType::NotEqual})) {
        TokenType opTok = previous().type;
        SourceLocation loc = previous().location;
        BinaryOp op = (opTok == TokenType::EqualEqual) ? BinaryOp::Equal : BinaryOp::NotEqual;
        auto rhs = parseComparison();
        expr = std::make_unique<BinaryExpr>(op, std::move(expr), std::move(rhs), loc);
    }

    return expr;
}

std::unique_ptr<Expr> Parser::parseComparison() {
    auto expr = parseRange();

    while (match({TokenType::Less, TokenType::Greater, TokenType::LessEqual, TokenType::GreaterEqual})) {
        TokenType opTok = previous().type;
        SourceLocation loc = previous().location;
        BinaryOp op;
        switch (opTok) {
            case TokenType::Less: op = BinaryOp::Less; break;
            case TokenType::Greater: op = BinaryOp::Greater; break;
            case TokenType::LessEqual: op = BinaryOp::LessEqual; break;
            case TokenType::GreaterEqual: op = BinaryOp::GreaterEqual; break;
            default: op = BinaryOp::Equal; break;
        }
        auto rhs = parseRange();
        expr = std::make_unique<BinaryExpr>(op, std::move(expr), std::move(rhs), loc);
    }

    return expr;
}

std::unique_ptr<Expr> Parser::parseRange() {
    auto expr = parseTerm();

    if (match(TokenType::DotDot)) {
        SourceLocation loc = previous().location;
        auto rhs = parseTerm();
        return std::make_unique<RangeExpr>(std::move(expr), std::move(rhs), loc);
    }

    return expr;
}

std::unique_ptr<Expr> Parser::parseTerm() {
    auto expr = parseFactor();

    while (match({TokenType::Plus, TokenType::Minus})) {
        TokenType opTok = previous().type;
        SourceLocation loc = previous().location;
        BinaryOp op = (opTok == TokenType::Plus) ? BinaryOp::Add : BinaryOp::Sub;
        auto rhs = parseFactor();
        expr = std::make_unique<BinaryExpr>(op, std::move(expr), std::move(rhs), loc);
    }

    return expr;
}

std::unique_ptr<Expr> Parser::parseFactor() {
    auto expr = parseUnary();

    while (match({TokenType::Star, TokenType::Slash, TokenType::Percent})) {
        TokenType opTok = previous().type;
        SourceLocation loc = previous().location;
        BinaryOp op;
        switch (opTok) {
            case TokenType::Star: op = BinaryOp::Mul; break;
            case TokenType::Slash: op = BinaryOp::Div; break;
            case TokenType::Percent: op = BinaryOp::Mod; break;
            default: op = BinaryOp::Mul; break;
        }
        auto rhs = parseUnary();
        expr = std::make_unique<BinaryExpr>(op, std::move(expr), std::move(rhs), loc);
    }

    return expr;
}

std::unique_ptr<Expr> Parser::parseUnary() {
    if (match(TokenType::Minus)) {
        SourceLocation loc = previous().location;
        auto opnd = parseUnary();
        return std::make_unique<UnaryExpr>(UnaryOp::Neg, std::move(opnd), loc);
    }
    if (match(TokenType::Exclamation)) {
        SourceLocation loc = previous().location;
        auto opnd = parseUnary();
        return std::make_unique<UnaryExpr>(UnaryOp::Not, std::move(opnd), loc);
    }
    if (match({TokenType::PlusPlus, TokenType::MinusMinus})) {
        bool isInc = (previous().type == TokenType::PlusPlus);
        SourceLocation loc = previous().location;
        if (match(TokenType::Identifier)) {
            return std::make_unique<UpdateExpr>(previous().lexeme, isInc, true, loc);
        }
        m_diag.error("E1006", "Invalid increment/decrement target", loc, 2,
                     "use '++' or '--' with a variable identifier");
        return std::make_unique<IntLiteralExpr>(0, loc);
    }

    return parsePrimary();
}

std::unique_ptr<Expr> Parser::parsePrimary() {
    std::unique_ptr<Expr> expr;

    if (match(TokenType::IntLiteral)) {
        expr = std::make_unique<IntLiteralExpr>(previous().intValue, previous().location);
    } else if (match(TokenType::FloatLiteral)) {
        expr = std::make_unique<FloatLiteralExpr>(previous().floatValue, previous().location);
    } else if (match(TokenType::KwTrue)) {
        expr = std::make_unique<BoolLiteralExpr>(true, previous().location);
    } else if (match(TokenType::KwFalse)) {
        expr = std::make_unique<BoolLiteralExpr>(false, previous().location);
    } else if (match(TokenType::StringLiteral)) {
        expr = std::make_unique<StringLiteralExpr>(previous().stringValue, previous().location);
    } else if (match(TokenType::CharLiteral)) {
        expr = std::make_unique<CharLiteralExpr>(previous().charValue, previous().location);
    } else if (match(TokenType::LBracket)) {
        SourceLocation loc = previous().location;
        std::vector<std::unique_ptr<Expr>> elements;
        if (!check(TokenType::RBracket)) {
            do {
                elements.push_back(parseExpression());
            } while (match(TokenType::Comma));
        }
        consume(TokenType::RBracket, "Expected ']' after array literal");
        expr = std::make_unique<ArrayLiteralExpr>(std::move(elements), loc);
    } else if (match(TokenType::Identifier)) {
        std::string name = previous().lexeme;
        SourceLocation loc = previous().location;

        if (match(TokenType::LParen)) {
            std::vector<std::unique_ptr<Expr>> args;
            if (!check(TokenType::RParen)) {
                do {
                    args.push_back(parseExpression());
                } while (match(TokenType::Comma));
            }
            consume(TokenType::RParen, "Expected ')' after function arguments");
            expr = std::make_unique<CallExpr>(name, std::move(args), loc);
        } else if (m_allowStructLiteral && check(TokenType::LBrace) &&
                   (peekNext().type == TokenType::RBrace || peekNext().type == TokenType::Identifier)) {
            advance(); // consume '{'
            std::vector<StructLiteralField> fields;
            if (!check(TokenType::RBrace)) {
                do {
                    const Token& fname = consume(TokenType::Identifier, "Expected field name in struct literal");
                    consume(TokenType::Colon, "Expected ':' after field name '" + fname.lexeme + "'");
                    auto fval = parseExpression();
                    fields.push_back({fname.lexeme, std::move(fval), fname.location, 0});
                } while (match(TokenType::Comma) && !check(TokenType::RBrace));
            }
            consume(TokenType::RBrace, "Expected '}' after struct literal");
            expr = std::make_unique<StructLiteralExpr>(name, std::move(fields), loc);
        } else if (match({TokenType::PlusPlus, TokenType::MinusMinus})) {
            bool isInc = (previous().type == TokenType::PlusPlus);
            return std::make_unique<UpdateExpr>(name, isInc, false, loc);
        } else {
            expr = std::make_unique<IdentifierExpr>(name, loc);
        }
    } else if (match(TokenType::LParen)) {
        bool prevAllow = m_allowStructLiteral;
        m_allowStructLiteral = true;
        expr = parseExpression();
        m_allowStructLiteral = prevAllow;
        consume(TokenType::RParen, "Expected ')' after expression");
    } else {
        const Token& tok = peek();
        m_diag.error("E1007", "Expected expression, found '" + tok.lexeme + "'", tok.location, tok.length());
        advance(); // recover
        return std::make_unique<IntLiteralExpr>(0, tok.location);
    }

    // Postfix indexing and member access (supports a[i], p.x, pts[0].y, r.origin.x)
    while (true) {
        if (match(TokenType::LBracket)) {
            SourceLocation idxLoc = previous().location;
            auto index = parseExpression();
            consume(TokenType::RBracket, "Expected ']' after array index");
            expr = std::make_unique<IndexExpr>(std::move(expr), std::move(index), idxLoc);
        } else if (match(TokenType::Dot)) {
            const Token& memTok = consume(TokenType::Identifier, "Expected field name after '.'");
            expr = std::make_unique<MemberExpr>(std::move(expr), memTok.lexeme, memTok.location);
        } else {
            break;
        }
    }

    return expr;
}

} // namespace ipar

#include "ipar/lexer/Token.h"

namespace ipar {

std::string_view tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::Eof: return "EOF";
        case TokenType::Unknown: return "UNKNOWN";
        case TokenType::KwFn: return "fn";
        case TokenType::KwStruct: return "struct";
        case TokenType::KwImport: return "import";
        case TokenType::KwLet: return "let";
        case TokenType::KwConst: return "const";
        case TokenType::KwIf: return "if";
        case TokenType::KwElse: return "else";
        case TokenType::KwWhile: return "while";
        case TokenType::KwFor: return "for";
        case TokenType::KwIn: return "in";
        case TokenType::KwBreak: return "break";
        case TokenType::KwContinue: return "continue";
        case TokenType::KwReturn: return "return";
        case TokenType::KwTrue: return "true";
        case TokenType::KwFalse: return "false";
        case TokenType::KwInt: return "int";
        case TokenType::KwFloat: return "float";
        case TokenType::KwBool: return "bool";
        case TokenType::KwString: return "string";
        case TokenType::KwChar: return "char";
        case TokenType::KwVoid: return "void";
        case TokenType::Identifier: return "IDENTIFIER";
        case TokenType::IntLiteral: return "INT_LITERAL";
        case TokenType::FloatLiteral: return "FLOAT_LITERAL";
        case TokenType::StringLiteral: return "STRING_LITERAL";
        case TokenType::CharLiteral: return "CHAR_LITERAL";
        case TokenType::Plus: return "+";
        case TokenType::Minus: return "-";
        case TokenType::Star: return "*";
        case TokenType::Slash: return "/";
        case TokenType::Percent: return "%";
        case TokenType::PlusEqual: return "+=";
        case TokenType::MinusEqual: return "-=";
        case TokenType::StarEqual: return "*=";
        case TokenType::SlashEqual: return "/=";
        case TokenType::PercentEqual: return "%=";
        case TokenType::PlusPlus: return "++";
        case TokenType::MinusMinus: return "--";
        case TokenType::Equal: return "=";
        case TokenType::EqualEqual: return "==";
        case TokenType::NotEqual: return "!=";
        case TokenType::Less: return "<";
        case TokenType::Greater: return ">";
        case TokenType::LessEqual: return "<=";
        case TokenType::GreaterEqual: return ">=";
        case TokenType::AmpAmp: return "&&";
        case TokenType::PipePipe: return "||";
        case TokenType::Exclamation: return "!";
        case TokenType::Arrow: return "->";
        case TokenType::LParen: return "(";
        case TokenType::RParen: return ")";
        case TokenType::LBrace: return "{";
        case TokenType::RBrace: return "}";
        case TokenType::LBracket: return "[";
        case TokenType::RBracket: return "]";
        case TokenType::Colon: return ":";
        case TokenType::Semicolon: return ";";
        case TokenType::Comma: return ",";
        case TokenType::Dot: return ".";
        case TokenType::DotDot: return "..";
    }
    return "UNKNOWN";
}

} // namespace ipar

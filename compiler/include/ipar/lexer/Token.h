#pragma once

#include "ipar/diagnostics/SourceLocation.h"
#include <string>
#include <string_view>
#include <cstdint>

namespace ipar {

enum class TokenType {
    // End of file & special
    Eof,
    Unknown,

    // Keywords
    KwFn,
    KwStruct,
    KwImport,
    KwLet,
    KwConst,
    KwIf,
    KwElse,
    KwWhile,
    KwFor,
    KwIn,
    KwBreak,
    KwContinue,
    KwReturn,
    KwTrue,
    KwFalse,

    // Type Keywords
    KwInt,
    KwFloat,
    KwBool,
    KwString,
    KwChar,
    KwVoid,

    // Literals
    Identifier,
    IntLiteral,
    FloatLiteral,
    StringLiteral,
    CharLiteral,

    // Operators
    Plus,          // +
    Minus,         // -
    Star,          // *
    Slash,         // /
    Percent,       // %
    PlusEqual,     // +=
    MinusEqual,    // -=
    StarEqual,     // *=
    SlashEqual,    // /=
    PercentEqual,  // %=
    PlusPlus,      // ++
    MinusMinus,    // --
    Equal,         // =
    EqualEqual,    // ==
    NotEqual,      // !=
    Less,          // <
    Greater,       // >
    LessEqual,     // <=
    GreaterEqual,  // >=
    AmpAmp,        // &&
    PipePipe,      // ||
    Exclamation,   // !
    Arrow,         // ->

    // Delimiters
    LParen,        // (
    RParen,        // )
    LBrace,        // {
    RBrace,        // }
    LBracket,      // [
    RBracket,      // ]
    Colon,         // :
    Semicolon,     // ;
    Comma,         // ,
    Dot,           // .
    DotDot         // ..
};

struct Token {
    TokenType type{TokenType::Unknown};
    std::string lexeme;
    SourceLocation location;
    int64_t intValue{0};
    double floatValue{0.0};
    std::string stringValue;
    char charValue{'\0'};

    bool is(TokenType t) const { return type == t; }
    bool isNot(TokenType t) const { return type != t; }
    size_t length() const { return lexeme.empty() ? 1 : lexeme.size(); }
};

std::string_view tokenTypeToString(TokenType type);

} // namespace ipar

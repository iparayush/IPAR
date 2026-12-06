#pragma once

#include "ipar/lexer/Token.h"
#include "ipar/diagnostics/Diagnostic.h"
#include <string>
#include <string_view>
#include <vector>

namespace ipar {

class Lexer {
public:
    Lexer(std::string source, std::string filename, DiagnosticEngine& diag);

    std::vector<Token> tokenizeAll();
    Token nextToken();

private:
    char peek() const;
    char peekNext() const;
    char advance();
    bool match(char expected);
    bool isAtEnd() const;

    void skipWhitespaceAndComments();
    Token makeToken(TokenType type, std::string lexeme);
    Token scanIdentifierOrKeyword();
    Token scanNumber();
    Token scanString();
    Token scanChar();

    std::string m_source;
    std::string m_filename;
    DiagnosticEngine& m_diag;

    size_t m_start{0};
    size_t m_current{0};
    size_t m_line{1};
    size_t m_col{1};
    size_t m_tokenStartCol{1};
};

} // namespace ipar

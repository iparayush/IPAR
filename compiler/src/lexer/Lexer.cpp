#include "ipar/lexer/Lexer.h"
#include <cctype>
#include <unordered_map>

namespace ipar {

static const std::unordered_map<std::string, TokenType> kKeywords = {
    {"fn", TokenType::KwFn},
    {"struct", TokenType::KwStruct},
    {"import", TokenType::KwImport},
    {"let", TokenType::KwLet},
    {"const", TokenType::KwConst},
    {"if", TokenType::KwIf},
    {"else", TokenType::KwElse},
    {"while", TokenType::KwWhile},
    {"for", TokenType::KwFor},
    {"in", TokenType::KwIn},
    {"break", TokenType::KwBreak},
    {"continue", TokenType::KwContinue},
    {"return", TokenType::KwReturn},
    {"true", TokenType::KwTrue},
    {"false", TokenType::KwFalse},
    {"int", TokenType::KwInt},
    {"float", TokenType::KwFloat},
    {"bool", TokenType::KwBool},
    {"string", TokenType::KwString},
    {"char", TokenType::KwChar},
    {"void", TokenType::KwVoid},
};

Lexer::Lexer(std::string source, std::string filename, DiagnosticEngine& diag)
    : m_source(std::move(source)), m_filename(std::move(filename)), m_diag(diag) {}

char Lexer::peek() const {
    if (isAtEnd()) return '\0';
    return m_source[m_current];
}

char Lexer::peekNext() const {
    if (m_current + 1 >= m_source.size()) return '\0';
    return m_source[m_current + 1];
}

char Lexer::advance() {
    if (isAtEnd()) return '\0';
    char c = m_source[m_current++];
    if (c == '\n') {
        m_line++;
        m_col = 1;
    } else {
        m_col++;
    }
    return c;
}

bool Lexer::match(char expected) {
    if (isAtEnd() || m_source[m_current] != expected) return false;
    advance();
    return true;
}

bool Lexer::isAtEnd() const {
    return m_current >= m_source.size();
}

void Lexer::skipWhitespaceAndComments() {
    while (!isAtEnd()) {
        char c = peek();
        switch (c) {
            case ' ':
            case '\r':
            case '\t':
            case '\n':
                advance();
                break;
            case '/':
                if (peekNext() == '/') {
                    // Single-line comment
                    while (!isAtEnd() && peek() != '\n') {
                        advance();
                    }
                } else if (peekNext() == '*') {
                    // Block comment
                    advance(); // skip '/'
                    advance(); // skip '*'
                    size_t startLine = m_line;
                    size_t startCol = m_col - 2;
                    bool closed = false;
                    while (!isAtEnd()) {
                        if (peek() == '*' && peekNext() == '/') {
                            advance();
                            advance();
                            closed = true;
                            break;
                        }
                        advance();
                    }
                    if (!closed) {
                        m_diag.error("E0001", "Unterminated block comment",
                                     {m_filename, startLine, startCol, 0}, 2,
                                     "add '*/' to close the comment");
                    }
                } else {
                    return;
                }
                break;
            default:
                return;
        }
    }
}

Token Lexer::makeToken(TokenType type, std::string lexeme) {
    Token tok;
    tok.type = type;
    tok.lexeme = std::move(lexeme);
    tok.location = {m_filename, m_line, m_tokenStartCol, m_start};
    return tok;
}

Token Lexer::scanIdentifierOrKeyword() {
    while (!isAtEnd() && (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_')) {
        advance();
    }

    std::string text = m_source.substr(m_start, m_current - m_start);
    auto it = kKeywords.find(text);
    TokenType type = (it != kKeywords.end()) ? it->second : TokenType::Identifier;

    Token tok = makeToken(type, text);
    if (type == TokenType::KwTrue) {
        tok.intValue = 1;
    } else if (type == TokenType::KwFalse) {
        tok.intValue = 0;
    }
    return tok;
}

Token Lexer::scanNumber() {
    bool isFloat = false;
    while (!isAtEnd() && std::isdigit(static_cast<unsigned char>(peek()))) {
        advance();
    }

    // Check if there is a fractional part (ensure not ..)
    if (peek() == '.' && std::isdigit(static_cast<unsigned char>(peekNext()))) {
        isFloat = true;
        advance(); // consume '.'
        while (!isAtEnd() && std::isdigit(static_cast<unsigned char>(peek()))) {
            advance();
        }
    }

    std::string text = m_source.substr(m_start, m_current - m_start);
    Token tok = makeToken(isFloat ? TokenType::FloatLiteral : TokenType::IntLiteral, text);
    try {
        if (isFloat) {
            tok.floatValue = std::stod(text);
        } else {
            tok.intValue = std::stoll(text);
        }
    } catch (...) {
        m_diag.error("E0002", "Number literal out of range: " + text,
                     tok.location, tok.length(), "use a number within range");
    }
    return tok;
}

Token Lexer::scanString() {
    // Opening quote already consumed
    std::string value;
    bool hasError = false;

    while (!isAtEnd() && peek() != '"') {
        char c = advance();
        if (c == '\n') {
            m_diag.error("E0003", "Unterminated string literal",
                         {m_filename, m_line - 1, m_tokenStartCol, m_start},
                         m_current - m_start, "strings must be closed with '\"' on the same line");
            hasError = true;
            break;
        }
        if (c == '\\') {
            if (isAtEnd()) {
                m_diag.error("E0004", "Unterminated escape sequence in string",
                             {m_filename, m_line, m_col, m_current}, 1);
                hasError = true;
                break;
            }
            char esc = advance();
            switch (esc) {
                case 'n': value.push_back('\n'); break;
                case 't': value.push_back('\t'); break;
                case 'r': value.push_back('\r'); break;
                case '\\': value.push_back('\\'); break;
                case '"': value.push_back('"'); break;
                case '0': value.push_back('\0'); break;
                default:
                    m_diag.warning("W0001", std::string("Unknown escape sequence '\\") + esc + "'",
                                   {m_filename, m_line, m_col - 2, m_current - 2}, 2);
                    value.push_back(esc);
                    break;
            }
        } else {
            value.push_back(c);
        }
    }

    if (!hasError) {
        if (isAtEnd()) {
            m_diag.error("E0003", "Unterminated string literal at end of file",
                         {m_filename, m_line, m_tokenStartCol, m_start},
                         m_current - m_start, "add '\"' to terminate string");
        } else {
            advance(); // consume closing '"'
        }
    }

    std::string lexeme = m_source.substr(m_start, m_current - m_start);
    Token tok = makeToken(TokenType::StringLiteral, lexeme);
    tok.stringValue = std::move(value);
    return tok;
}

Token Lexer::scanChar() {
    // Opening quote already consumed
    char val = '\0';
    if (isAtEnd() || peek() == '\'') {
        m_diag.error("E0005", "Empty character literal",
                     {m_filename, m_line, m_tokenStartCol, m_start}, 2);
        if (!isAtEnd()) advance();
        return makeToken(TokenType::CharLiteral, "''");
    }

    char c = advance();
    if (c == '\\') {
        if (isAtEnd()) {
            m_diag.error("E0004", "Unterminated escape sequence in character literal",
                         {m_filename, m_line, m_col, m_current}, 1);
            return makeToken(TokenType::CharLiteral, "''");
        }
        char esc = advance();
        switch (esc) {
            case 'n': val = '\n'; break;
            case 't': val = '\t'; break;
            case 'r': val = '\r'; break;
            case '\\': val = '\\'; break;
            case '\'': val = '\''; break;
            case '0': val = '\0'; break;
            default:
                m_diag.warning("W0001", std::string("Unknown escape sequence '\\") + esc + "'",
                               {m_filename, m_line, m_col - 2, m_current - 2}, 2);
                val = esc;
                break;
        }
    } else {
        val = c;
    }

    if (!match('\'')) {
        m_diag.error("E0006", "Unclosed character literal",
                     {m_filename, m_line, m_tokenStartCol, m_start}, m_current - m_start,
                     "add closing single quote: '");
    }

    std::string lexeme = m_source.substr(m_start, m_current - m_start);
    Token tok = makeToken(TokenType::CharLiteral, lexeme);
    tok.charValue = val;
    tok.intValue = static_cast<int64_t>(val);
    return tok;
}

Token Lexer::nextToken() {
    skipWhitespaceAndComments();

    m_start = m_current;
    m_tokenStartCol = m_col;

    if (isAtEnd()) {
        return makeToken(TokenType::Eof, "");
    }

    char c = advance();

    if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
        return scanIdentifierOrKeyword();
    }

    if (std::isdigit(static_cast<unsigned char>(c))) {
        return scanNumber();
    }

    switch (c) {
        case '(': return makeToken(TokenType::LParen, "(");
        case ')': return makeToken(TokenType::RParen, ")");
        case '{': return makeToken(TokenType::LBrace, "{");
        case '}': return makeToken(TokenType::RBrace, "}");
        case '[': return makeToken(TokenType::LBracket, "[");
        case ']': return makeToken(TokenType::RBracket, "]");
        case ':': return makeToken(TokenType::Colon, ":");
        case ';': return makeToken(TokenType::Semicolon, ";");
        case ',': return makeToken(TokenType::Comma, ",");
        case '+':
            if (match('+')) return makeToken(TokenType::PlusPlus, "++");
            if (match('=')) return makeToken(TokenType::PlusEqual, "+=");
            return makeToken(TokenType::Plus, "+");
        case '*':
            if (match('=')) return makeToken(TokenType::StarEqual, "*=");
            return makeToken(TokenType::Star, "*");
        case '/':
            if (match('=')) return makeToken(TokenType::SlashEqual, "/=");
            return makeToken(TokenType::Slash, "/");
        case '%':
            if (match('=')) return makeToken(TokenType::PercentEqual, "%=");
            return makeToken(TokenType::Percent, "%");
        case '-':
            if (match('>')) return makeToken(TokenType::Arrow, "->");
            if (match('-')) return makeToken(TokenType::MinusMinus, "--");
            if (match('=')) return makeToken(TokenType::MinusEqual, "-=");
            return makeToken(TokenType::Minus, "-");
        case '=':
            if (match('=')) return makeToken(TokenType::EqualEqual, "==");
            return makeToken(TokenType::Equal, "=");
        case '!':
            if (match('=')) return makeToken(TokenType::NotEqual, "!=");
            return makeToken(TokenType::Exclamation, "!");
        case '<':
            if (match('=')) return makeToken(TokenType::LessEqual, "<=");
            return makeToken(TokenType::Less, "<");
        case '>':
            if (match('=')) return makeToken(TokenType::GreaterEqual, ">=");
            return makeToken(TokenType::Greater, ">");
        case '&':
            if (match('&')) return makeToken(TokenType::AmpAmp, "&&");
            m_diag.error("E0007", "Unexpected character '&', did you mean '&&'?",
                         {m_filename, m_line, m_tokenStartCol, m_start}, 1, "use '&&' for logical AND");
            return makeToken(TokenType::Unknown, "&");
        case '|':
            if (match('|')) return makeToken(TokenType::PipePipe, "||");
            m_diag.error("E0008", "Unexpected character '|', did you mean '||'?",
                         {m_filename, m_line, m_tokenStartCol, m_start}, 1, "use '||' for logical OR");
            return makeToken(TokenType::Unknown, "|");
        case '.':
            if (match('.')) return makeToken(TokenType::DotDot, "..");
            return makeToken(TokenType::Dot, ".");
        case '"':
            return scanString();
        case '\'':
            return scanChar();
        default:
            m_diag.error("E0009", std::string("Unexpected character '") + c + "'",
                         {m_filename, m_line, m_tokenStartCol, m_start}, 1);
            return makeToken(TokenType::Unknown, std::string(1, c));
    }
}

std::vector<Token> Lexer::tokenizeAll() {
    std::vector<Token> tokens;
    while (true) {
        Token tok = nextToken();
        tokens.push_back(tok);
        if (tok.type == TokenType::Eof) break;
    }
    return tokens;
}

} // namespace ipar

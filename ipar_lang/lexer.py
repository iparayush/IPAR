"""Lexer for IPAR: breaks input text into a flat list of tokens supporting modern symbol syntax."""

from .errors import LexError

class Token:
    __slots__ = ("type", "value", "line")

    def __init__(self, type_, value, line):
        self.type = type_
        self.value = value
        self.line = line

    def __repr__(self):
        return f"Token({self.type}, {self.value!r}, line={self.line})"


def tokenize(source):
    tokens = []
    line = 1
    i = 0
    n = len(source)

    while i < n:
        ch = source[i]

        # Newline
        if ch == "\n":
            # Only emit NEWLINE if the last token isn't already a NEWLINE or block start
            if tokens and tokens[-1].type not in ("NEWLINE", "EOF"):
                tokens.append(Token("NEWLINE", "\n", line))
            line += 1
            i += 1
            continue

        # Ignore other whitespaces
        if ch.isspace():
            i += 1
            continue

        # Comments (Note ... up to end of line)
        # Wait, since comments were "Note ... .", in the new line-separated syntax they can run until the end of the line!
        # That is standard in line-oriented languages. E.g. "Note comment text\n"
        if source[i:i+4].lower() == "note" and (i+4 == n or source[i+4].isspace()):
            start_comment = i
            i += 4
            while i < n and source[i] != "\n":
                i += 1
            comment_text = source[start_comment+5:i]
            tokens.append(Token("NOTE", comment_text, line))
            continue

        # String literals with double quotes
        if ch == '"':
            start = i
            i += 1
            chars = []
            while i < n and source[i] != '"':
                if source[i] == "\n":
                    line += 1
                chars.append(source[i])
                i += 1
            if i >= n:
                raise LexError("Unterminated string literal.", line)
            i += 1 # Consume the closing quote
            tokens.append(Token("STRING", "".join(chars), line))
            continue

        # Brackets and punctuation
        punctuations = {
            "(": "LPAREN",
            ")": "RPAREN",
            "[": "LBRACKET",
            "]": "RBRACKET",
            "{": "LBRACE",
            "}": "RBRACE",
            ":": "COLON",
            ",": "COMMA",
            ".": "PERIOD",
        }
        if ch in punctuations:
            tokens.append(Token(punctuations[ch], ch, line))
            i += 1
            continue

        # Two-character operators
        if source[i:i+2] == "==":
            tokens.append(Token("DOUBLE_EQUAL", "==", line))
            i += 2
            continue
        if source[i:i+2] == "!=":
            tokens.append(Token("BANG_EQUAL", "!=", line))
            i += 2
            continue
        if source[i:i+2] == ">=":
            tokens.append(Token("GREATER_EQUAL", ">=", line))
            i += 2
            continue
        if source[i:i+2] == "<=":
            tokens.append(Token("LESS_EQUAL", "<=", line))
            i += 2
            continue

        # Single-character operators
        operators = {
            "=": "EQUAL",
            ">": "GREATER",
            "<": "LESS",
            "+": "PLUS",
            "-": "MINUS",
            "*": "STAR",
            "/": "SLASH",
            "%": "PERCENT",
        }
        if ch in operators:
            tokens.append(Token(operators[ch], ch, line))
            i += 1
            continue

        # Numeric literals (int and float)
        if ch.isdigit():
            start = i
            while i < n and source[i].isdigit():
                i += 1
            if i < n and source[i] == "." and i + 1 < n and source[i+1].isdigit():
                i += 1 # consume '.'
                while i < n and source[i].isdigit():
                    i += 1
            tokens.append(Token("NUMBER", source[start:i], line))
            continue

        # Word/Identifier literals
        if ch.isalpha() or ch == "_":
            start = i
            while i < n and (source[i].isalnum() or source[i] == "_"):
                i += 1
            val = source[start:i]
            tokens.append(Token("WORD", val, line))
            continue

        # Catch-all Lex Error
        raise LexError(f"Unexpected character '{ch}' in input.", line)

    # Clean trailing newlines
    if tokens and tokens[-1].type == "NEWLINE":
        tokens.pop()
        
    tokens.append(Token("EOF", None, line))
    return tokens

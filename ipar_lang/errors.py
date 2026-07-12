"""Error types for IPAR. All messages are meant to be read by a human,
never a raw Python traceback."""


class IparError(Exception):
    def __init__(self, message, line=None):
        self.line = line
        if line is not None:
            message = f"Line {line}: {message}"
        super().__init__(message)


class LexError(IparError):
    """Raised when the source text contains a character that isn't a letter,
    digit, comma, or period."""
    pass


class ParseError(IparError):
    """Raised when the tokens don't form a valid IPAR statement."""
    pass


class IparRuntimeError(IparError):
    """Raised while a parsed program is executing (undefined variable, wrong
    argument count, dividing by zero, etc.)."""
    pass

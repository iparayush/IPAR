from .lexer import tokenize
from .parser import Parser
from .interpreter import Interpreter
from .environment import Environment
from .formatter import format_code
from .lsp import start_lsp_server
from .errors import IparError, LexError, ParseError, IparRuntimeError

__all__ = [
    "tokenize",
    "Parser",
    "Interpreter",
    "Environment",
    "format_code",
    "start_lsp_server",
    "IparError",
    "LexError",
    "ParseError",
    "IparRuntimeError",
    "run_source",
]


def run_source(source, interpreter=None):
    """Convenience helper: tokenize + parse + run a full source string."""
    interpreter = interpreter or Interpreter()
    tokens = tokenize(source)
    program = Parser(tokens).parse_program()
    interpreter.run(program)
    return interpreter

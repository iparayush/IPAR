import sys
import os
from .lexer import tokenize
from .parser import Parser
from .interpreter import Interpreter
from .formatter import format_code
from .lsp import start_lsp_server
from .errors import IparError

def run_file(path):
    if not os.path.exists(path):
        print(f"Error: File '{path}' not found.")
        sys.exit(1)
    with open(path, "r") as f:
        source = f.read()
    try:
        tokens = tokenize(source)
        program = Parser(tokens).parse_program()
        Interpreter().run(program)
    except IparError as e:
        print(f"IPAR error: {e}")
        sys.exit(1)

def repl():
    print("IPAR REPL. Write statements ending with a period.")
    print("Type 'exit.' to quit.\n")
    interpreter = Interpreter()
    buffer = ""
    while True:
        try:
            line = input("... " if buffer else ">>> ")
        except (EOFError, KeyboardInterrupt):
            print()
            break
        if not buffer and line.strip().lower() in ("exit.", "quit."):
            break
        buffer += " " + line
        if "." not in line:
            continue
        try:
            tokens = tokenize(buffer)
            program = Parser(tokens).parse_program()
            interpreter.run(program)
        except IparError as e:
            print(f"Error: {e}")
        buffer = ""

def format_file(path, in_place=False):
    if not os.path.exists(path):
        print(f"Error: File '{path}' not found.")
        sys.exit(1)
    with open(path, "r") as f:
        source = f.read()
    try:
        formatted = format_code(source)
        if in_place:
            with open(path, "w") as f:
                f.write(formatted)
            print(f"Formatted '{path}' in-place.")
        else:
            sys.stdout.write(formatted)
    except IparError as e:
        print(f"Formatter Error: {e}")
        sys.exit(1)

def main():
    if len(sys.argv) < 2:
        repl()
        return

    arg = sys.argv[1].lower()

    if arg == "lsp":
        start_lsp_server()
    elif arg == "format":
        if len(sys.argv) < 3:
            print("Usage: ipar format <filename> [--in-place]")
            sys.exit(1)
        in_place = "--in-place" in sys.argv
        filename = [x for x in sys.argv[2:] if x != "--in-place"][0]
        format_file(filename, in_place)
    elif arg == "run":
        if len(sys.argv) < 3:
            print("Usage: ipar run <filename>")
            sys.exit(1)
        run_file(sys.argv[2])
    elif arg in ("-h", "--help", "help"):
        print("IPAR Programming Language Interpreter")
        print("Usage:")
        print("  ipar                     - Start REPL")
        print("  ipar <filename>          - Run an .ipar file")
        print("  ipar run <filename>      - Run an .ipar file")
        print("  ipar format <filename>   - Format file and print to stdout")
        print("  ipar format <filename> --in-place - Format file in-place")
        print("  ipar lsp                 - Start Language Server")
    else:
        # If it's a file name directly, e.g. `ipar hello.ipar`
        run_file(sys.argv[1])

if __name__ == "__main__":
    main()

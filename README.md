# The IPAR Programming Language

IPAR is a modern, simple, and clean scripting language designed for beginners. It features readable block control structures (`If`, `While`, `Function`) combined with standard, symbol-based assignments, expressions, and function calls.

Script files use the `.ipar` extension.

---

## Installation & Packaging

You can install the IPAR language interpreter and its tools globally on your machine using Python's package manager:

```bash
# Install the package globally
pip install .

# Or install in editable mode for development
pip install -e .
```

After installation, the commands `ipar` and `ipm` will be available globally on your terminal.

---

## Standalone Executables Build

We support packaging the entire interpreter into standalone executables (binaries) using PyInstaller, so you can distribute and run them on machines without Python.

### Building Standalone Binaries:
```bash
# Run the build script
python3 build.py
```
This compiles both `ipar` and `ipm` binaries and outputs them in the `dist/` directory:
- macOS: `dist/ipar` & `dist/ipm`
- Linux: `dist/ipar` & `dist/ipm`
- Windows: `dist/ipar.exe` & `dist/ipm.exe`

---

## CLI Usage

### 1. Interactive REPL
Launch the interactive REPL by typing `ipar` without any arguments:
```bash
$ ipar
IPAR REPL. Write statements and press Enter.
Type 'exit()' to quit.

>>> Set x = 5
>>> Show(x)
5
```

### 2. Running a Script File
```bash
$ ipar hello.ipar
```

### 3. Formatting Code
Format any `.ipar` file dynamically:
```bash
# Print formatted code to stdout
$ ipar format my_file.ipar

# Format the file in-place
$ ipar format my_file.ipar --in-place
```

### 4. Language Server Protocol (LSP)
Launch the built-in LSP server over standard I/O (stdin/stdout):
```bash
$ ipar lsp
```
This is fully compatible with VS Code and other editors for real-time error checking and diagnostics.

---

## Package Manager (`ipm`)

IPAR includes a dedicated package manager named `ipm` to bootstrap, install, and run multi-file packages.

### Initialize a new package:
```bash
$ ipm init
```
This creates a package manifest (`ipm.json`) and standard entry point file (`main.ipar`).

### Install a dependency:
```bash
$ ipm install math
```
Downloads/creates the package in `ipm_packages/` and registers it in `ipm.json`. Standard mock registry packages available:
- `math`: Contains `square` and `absolute` helper functions.
- `utils`: Contains `max` and `min` comparison helper functions.

### Run the package:
```bash
$ ipm run
```
Pre-loads all dependencies in `ipm_packages/` and executes the package's main entry point.

---

## Editor Support (VS Code)

Syntax highlighting configurations are available in `editors/vscode/`. 

To load the extension locally in VS Code:
1. Copy the `editors/vscode/` directory to your VS Code extensions folder (`~/.vscode/extensions/`).
2. Reload VS Code.
3. Files ending with `.ipar` will now have syntax highlighting applied.

---

## Syntax Reference

### 1. Variables and Assignments
Assignments are introduced by the `Set` keyword and use the `=` sign:
```ipar
Set name = "Ayush"
Set age = 22
```

### 2. Data Types & Literals
- **String**: Always double-quoted, e.g. `"Hello World"`
- **Integer**: e.g. `123`, `-5`
- **Float**: e.g. `12.5`
- **Boolean**: `True`, `False`
- **Null**: `Null`
- **List**: e.g. `[1, 2, 3]`
- **Map/Object**: e.g. `{"name": "Ayush", "age": 22}`

### 3. Operators
- **Arithmetic**: `+` (addition / string concatenation), `-`, `*`, `/`, `%`
- **Comparisons**: `==`, `!=`, `>`, `<`, `>=`, `<=`
- **Logical**: `and`, `or`, `not`

### 4. Control Flow
Control flow blocks do not use period terminators, and end with the `End` keyword:
```ipar
If score >= 90
    Show("Grade: A")
ElseIf score >= 80
    Show("Grade: B")
Else
    Show("Grade: C")
End
```

### 5. Loops
```ipar
Set i = 0
While i < 5
    Set i = i + 1
    Show(i)
End

For item in [1, 2, 3]
    Show(item)
End
```

### 6. Functions & Recursion
Functions are defined using the `Function` keyword and parameters in parentheses. They return values using the `Return` keyword:
```ipar
Function factorial(n)
    If n <= 1
        Return 1
    End
    Return n * factorial(n - 1)
End

Show(factorial(5))
```

### 7. Built-in Functions
- `Show(value)` / `Print(value)`: Print values to output
- `Input(prompt)`: Read input from terminal
- `Length(value)`: Get length of a string, list, or map
- `Type(value)`: Get string type name (`"string"`, `"number"`, `"boolean"`, `"list"`, `"map"`, `"null"`)

### 8. Comments
```ipar
Note any comment text runs up to the end of the line
```
Comments start with the keyword `Note` and ignore everything else on the line.

---

## Project Structure

```
ipar/
├── ipar_lang/
│   ├── __init__.py       # package API
│   ├── lexer.py          # lexer implementation
│   ├── parser.py         # recursive descent parser
│   ├── ast_nodes.py      # AST node structures
│   ├── interpreter.py    # tree-walking interpreter
│   ├── environment.py    # execution scopes
│   ├── formatter.py      # formatter module
│   ├── lsp.py            # Language Server Protocol handler
│   ├── ipm.py            # package manager backend
│   └── errors.py         # custom error classes (LexError, ParseError, IparRuntimeError)
├── editors/
│   └── vscode/           # VS Code Extension files
├── tests/
│   └── test_ipar.py      # comprehensive test cases
├── examples/             # Code examples (.ipar files)
├── ipar.py               # interpreter entrypoint script
├── ipm.py                # package manager entrypoint script
├── build.py              # compiler builder tool
├── setup.py              # setuptools packaging script
├── pyproject.toml        # standard python build requirements
├── requirements.txt      # python requirements
└── README.md             # this file
```
# IPAR
# IPAR

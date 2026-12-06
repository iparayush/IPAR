# IPAR Programming Language — Complete Project Analysis Report

**Generated:** 2026-12-06  
**Workspace Root:** `/Volumes/AYUSH/PROJECT /ipar`  
**Compiler Binary:** `bin/iparc` (`1.1.0-dev`)

---

## 1. OVERVIEW

- **Language Name:** **IPAR** (compiler driver: `iparc`)
- **Purpose:** A systems programming language designed for readable syntax, static type safety, bare-metal native execution, and educational transparency in compiler construction (from lexing and parsing to IR, assembly, and native executables).
- **File Extension:** `.ipar`
- **Type:** **Native Ahead-of-Time (AOT) Compiled** (`iparc` compiles `.ipar` directly to native executables via two backends):
  - **LLVM IR backend** (`--backend=llvm`, default): lowers IPAR 3-address IR to LLVM IR (`.ll`), then invokes `clang` to emit an object file and link with `libipar_runtime.a`.
  - **ARM64 backend** (`--backend=arm64`): lowers IPAR IR to ARM64 assembly (`.s`) via `ARM64AsmEmitter`, then invokes `clang -c -x assembler` and links with `libipar_runtime.a`. *(Note: A direct binary `ARM64Encoder` and `MachOEmitter` exist in the codebase but are not wired into `Driver::run()`.)*
  - No interpreter, bytecode VM, or C/Python transpiler is used in the active C++ compiler.
- **Implementation Language & Version:**
  - **Compiler:** **C++20** (`clang++ -std=c++20`, `Apple clang version 21.0.0`, `CMakeLists.txt` version `1.1.0`, `Driver.cpp` version `1.1.0-dev`, `LANGUAGE_SPEC.md` version `1.0.0`).
  - **Runtime Library:** **C** (`runtime/src/runtime.c`, compiled to `runtime/libipar_runtime.a`).
  - **Auxiliary Scripts:** Python 3 (`tools/run_tests.py`) and Node.js (`tools/generate_pdf.js`).
- **Paradigm & Typing:**
  - **Paradigm:** Procedural / Imperative (top-level functions `fn`, mutable `let` and immutable `const` bindings, structured control flow, recursion; no classes or OOP methods).
  - **Typing:** **Static, nominal, monomorphic** typing with **local type inference** (`let x = 10;` or `let x: int = 10;`), enforced by a two-pass `SemanticAnalyzer`. No implicit coercion between `int` and `string`.

---

## 2. FOLDER STRUCTURE

### Full Workspace Tree (Excluding `.git/` Internals)

- `.` — Project root directory
  - `.DS_Store` — macOS Finder metadata file (should not be committed)
  - `.gitignore` — Untracked git ignore rules for binaries, `.o`/`.a`/`.s`, executables, `.DS_Store`, and legacy virtualenvs
  - `.agents/` — Agent configuration container
    - `.agents/skills/` — Installed workspace agent skills
      - `.agents/skills/ipar/SKILL.md` — Active IPAR v1.0 `iparc` compiler skill instructions
      - `.agents/skills/ipar-programming/` — Duplicate/partially outdated agent skill folder (contains updated `SKILL.md` header, older `README.md`, and legacy syntax examples/references/templates)
        - `.agents/skills/ipar-programming/.DS_Store` — macOS Finder metadata
        - `.agents/skills/ipar-programming/README.md` — Legacy/skill overview doc
        - `.agents/skills/ipar-programming/SKILL.md` — Skill instructions (slightly different from `ipar-skill/SKILL.md`)
        - `.agents/skills/ipar-programming/examples/` — Legacy-syntax `.ipar` examples (`arrays.ipar`, `classes.ipar`, `conditions.ipar`, `error-handling.ipar`, `functions.ipar`, `hello-world.ipar`, `helper.ipar`, `loops.ipar`, `modules.ipar`, `project-example.ipar`, `variables.ipar`)
        - `.agents/skills/ipar-programming/references/` — Legacy-syntax reference docs (`classes.md`, `errors.md`, `functions.md`, `keywords.md`, `modules.md`, `operators.md`, `standard-library.md`, `syntax.md`, `types.md`)
        - `.agents/skills/ipar-programming/templates/project-template/` — Aspirational project template (`README.md`, `ipm.json`, `main.ipar`, `utils.ipar`)
  - `BOOK.md` — Full 30-chapter textbook manuscript (*IPAR Programming Language: From Beginner to Native Machine Code*)
  - `CMakeLists.txt` — Cross-platform CMake 3.20+ build configuration (defines `ipar_runtime`, `ipar_compiler_core`, `iparc`, `ipar_tests`, optional system LLVM)
  - `COMPILER_ARCHITECTURE.md` — Detailed compiler architecture and pipeline specification
  - `CONTRIBUTING.md` — Contributor prerequisites and build/test workflow guide
  - `EXAMPLES.md` — Curated guide of IPAR example programs
  - `GLOSSARY.md` — Programming and compiler terminology glossary
  - `INSTALLATION_GUIDE.md` — macOS Apple Silicon installation and `PATH` configuration guide
  - `IPAR_Programming_Language_Book.pdf` — Generated PDF edition of `BOOK.md`
  - `LANGUAGE_SPEC.md` — Formal IPAR v1.0.0 language specification, feature matrix, EBNF, and type rules
  - `LICENSE` — MIT License (`Copyright (c) 2026 IPAR Language Contributors`)
  - `Makefile` — Primary BSD/GNU Make build script (`all`, `test`, `clean`, `install`, `uninstall`, `pdf`)
  - `README.md` — Project overview, architecture diagram, quick start, CLI summary, and doc links
  - `test.ipar` — Stray scratch test file in project root (`print("Hello from anywhere!\n");`)
  - `bin/` — Compiled output binaries directory
    - `bin/iparc` — Compiled IPAR compiler CLI executable
    - `bin/ipar_tests` — Compiled native C++ unit & E2E test runner executable
  - `bootstrap/` — Empty directory (reserved for future self-hosting compiler)
  - `build/` — Build artifacts directory
    - `build/book_body.html` — Intermediate HTML rendered from `BOOK.md` for PDF generation
    - `build/book_printable.html` — Styled printable HTML book used by `tools/generate_pdf.js`
  - `build.sh` — Convenience shell script that runs `make clean`, `make -j4`, and `make test`
  - `clean.sh` — Convenience shell script that runs `make clean` and deletes temporary `/tmp/ipar_*` and demo binaries
  - `install.sh` — Installs `iparc`, `libipar_runtime.a`, and `ipar_runtime.h` to `~/.local` (or `$PREFIX`)
  - `compiler/` — C++20 compiler implementation
    - `compiler/include/ipar/` — Public C++ header files
      - `compiler/include/ipar/ast/AST.h` — AST node definitions, `Type`/`TypeKind`, `BinaryOp`/`UnaryOp`, `ASTVisitor` interface
      - `compiler/include/ipar/codegen/arm64/ARM64AsmEmitter.h` — ARM64 `.s` assembly text emitter declaration
      - `compiler/include/ipar/codegen/arm64/ARM64CodeGen.h` — IR-to-ARM64 lowering pass declaration
      - `compiler/include/ipar/codegen/arm64/ARM64Encoder.h` — Direct 32-bit AArch64 machine word encoder declaration
      - `compiler/include/ipar/codegen/arm64/ARM64Instruction.h` — `ARM64Opcode`, `ARM64Cond`, `ARM64Instruction`, and `AsmFunction` structs
      - `compiler/include/ipar/codegen/arm64/ARM64Registers.h` — ARM64 general-purpose register enum (`X0`–`XZR`) and helpers
      - `compiler/include/ipar/codegen/llvm/LLVMIRCodeGen.h` — IPAR IR-to-LLVM IR (`.ll`) emitter declaration
      - `compiler/include/ipar/diagnostics/Diagnostic.h` — `DiagnosticLevel`, `Diagnostic`, and `DiagnosticEngine` declaration
      - `compiler/include/ipar/diagnostics/SourceLocation.h` — `SourceLocation` struct (`file`, `line`, `col`, `offset`)
      - `compiler/include/ipar/driver/Driver.h` — `DriverCommand`, `BackendKind`, `DriverOptions`, and `Driver` CLI controller
      - `compiler/include/ipar/ir/IR.h` — 3-address `IRModule`, `IRFunction`, `IRBasicBlock`, `IRInstruction`, `IROperand`, `IRType`
      - `compiler/include/ipar/ir/IRGenerator.h` — AST-to-IR lowering visitor declaration
      - `compiler/include/ipar/lexer/Lexer.h` — Lexical scanner class declaration
      - `compiler/include/ipar/lexer/Token.h` — `TokenType` enum and `Token` struct
      - `compiler/include/ipar/linker/Linker.h` — `LinkerConfig` and `Linker` declaration
      - `compiler/include/ipar/object/AssemblerDriver.h` — Wrapper invoking `clang` for `.s` and `.ll` object compilation
      - `compiler/include/ipar/object/MachOEmitter.h` — 64-bit Mach-O relocatable object file writer declaration
      - `compiler/include/ipar/parser/Parser.h` — Recursive-descent parser class declaration
      - `compiler/include/ipar/semantic/SemanticAnalyzer.h` — `VariableSymbol`, `FunctionSignature`, `Scope`, and two-pass `SemanticAnalyzer`
    - `compiler/src/` — C++20 compiler source files (plus compiled `.o` object files beside each `.cpp`)
      - `compiler/src/main.cpp` — Executable entry point calling `ipar::Driver::run(argc, argv)`
      - `compiler/src/ast/AST.cpp` — Visitor `accept()` dispatch implementations and operator string helpers
      - `compiler/src/codegen/arm64/ARM64AsmEmitter.cpp` — Emits Apple Silicon Mach-O `.s` assembly from `AsmFunction`s
      - `compiler/src/codegen/arm64/ARM64CodeGen.cpp` — Lowers `IRModule` to `ARM64Instruction` sequences (AAPCS64 stack frames)
      - `compiler/src/codegen/arm64/ARM64Encoder.cpp` — Encodes `ARM64Instruction`s into 32-bit machine code words and relocations (currently unused by `Driver`)
      - `compiler/src/codegen/arm64/ARM64Registers.cpp` — Maps `ARM64Reg` and `ARM64Cond` enums to assembly strings
      - `compiler/src/codegen/llvm/LLVMIRCodeGen.cpp` — Emits textual LLVM IR (`.ll`) with type coercions and runtime declarations
      - `compiler/src/diagnostics/Diagnostic.cpp` — Formats Rust-style colored source diagnostics with line gutters and `^^^` carets
      - `compiler/src/driver/Driver.cpp` — CLI argument parser, toolchain `doctor`, and full compilation/execution orchestrator
      - `compiler/src/ir/IR.cpp` — IR string formatting and string constant interning (`IRModule::addStringConstant`)
      - `compiler/src/ir/IRGenerator.cpp` — Lowers type-checked AST nodes into 3-address `IRModule` basic blocks
      - `compiler/src/lexer/Lexer.cpp` — Tokenizes `.ipar` source characters, literals, escapes, and `//` / `/* */` comments
      - `compiler/src/lexer/Token.cpp` — Converts `TokenType` enum values to readable names
      - `compiler/src/linker/Linker.cpp` — Invokes `clang` to link `.o` + `libipar_runtime.a` + `-lm` into a native binary
      - `compiler/src/object/AssemblerDriver.cpp` — Writes temp `.s`/`.ll` files and runs `clang -c` to emit `.o` object files
      - `compiler/src/object/MachOEmitter.cpp` — Writes raw 64-bit Mach-O `.o` files using `<mach-o/loader.h>` (currently unused by `Driver`)
      - `compiler/src/parser/Parser.cpp` — Parses tokens into AST declarations, statements, and precedence-ordered expressions
      - `compiler/src/semantic/SemanticAnalyzer.cpp` — Resolves symbols, checks types/constness/returns, infers types, registers builtins
  - `docs/` — Language and compiler documentation
    - `docs/ARCHITECTURE.md` — Compiler pipeline and ARM64 memory model overview
    - `docs/COMPILER.md` — Module-by-module internal compiler guide
    - `docs/ERRORS.md` — Diagnostic error code catalog (`E0001`–`E2023`)
    - `docs/LANGUAGE.md` — User-facing language syntax and types guide
    - `docs/STANDARD_LIBRARY.md` — Documentation for runtime I/O and exit builtins
    - `docs/book/` — Split Markdown chapters of `BOOK.md` (`00_front_matter.md`, `part1_ch01_to_ch05.md`, `part1_ch06_to_ch10.md`, `part1_ch11_to_ch17.md`, `part2_ch18_to_ch24.md`, `part2_ch25_to_ch30.md`, `appendix_answers.md`)
    - `docs/legacy/` — Legacy v0/English-syntax documentation and HTML files (`IPAR_BOOK.md`, `IPAR_GUIDE.md`, `book.html`, `book.md`, `playground.html`)
    - `docs/spec/` — Empty directory
  - `editors/` — Editor integrations
    - `editors/vscode/package.json` — VS Code extension manifest (`vscode-ipar`)
    - `editors/vscode/language-configuration.json` — VS Code comment/bracket rules (still configured for legacy `Note ... .` comments)
    - `editors/vscode/syntaxes/ipar.tmLanguage.json` — TextMate grammar (still highlights legacy English keywords instead of current `.ipar` syntax)
  - `examples/` — Official runnable `.ipar` example programs
    - `examples/add.ipar` — Function call & addition example
    - `examples/condition.ipar` — `if`/`else` conditional branching example
    - `examples/hello.ipar` — Minimal Hello World program
    - `examples/loop.ipar` — `while` and `for .. in ..` loop example
    - `examples/math.ipar` — Recursive `factorial` and `fibonacci` example
  - `ipar-skill/` — Standalone distributable copy of the agent skill (contains updated `README.md`/`SKILL.md` plus legacy `examples/`, `references/`, `templates/project-template/ipm.json`, and `.DS_Store`)
  - `runtime/` — Static C runtime library
    - `runtime/include/ipar_runtime.h` — C declarations for `print_*`, `println_*`, `ipar_input`, `ipar_exit`
    - `runtime/src/runtime.c` — C implementations of console I/O and process exit
    - `runtime/libipar_runtime.a` — Compiled static runtime archive (and `runtime/runtime.o`, `runtime/src/runtime.o`)
  - `stdlib/` — Empty directory (reserved for future `.ipar` standard library)
  - `tests/` — Test suites
    - `tests/cpp/test_main.cpp` — Native C++ unit and E2E test suite (10 tests)
    - `tests/integration/` — Integration `.ipar` fixtures (`test_hello.ipar`, `test_math.ipar`, `test_condition.ipar`, `test_loops.ipar`)
    - `tests/semantic/` — Negative semantic-check `.ipar` fixtures (`err_const_assign.ipar`, `err_return_mismatch.ipar`, `err_type_mismatch.ipar`, `err_undefined_var.ipar`)
    - `tests/codegen/`, `tests/lexer/`, `tests/parser/` — Empty placeholder directories
  - `tools/` — Developer utilities
    - `tools/generate_pdf.js` — Node.js script converting `BOOK.md` into `IPAR_Programming_Language_Book.pdf`
    - `tools/run_tests.py` — Python 3 CLI-driven test runner (11 tests)

*(Note: The workspace also contains macOS AppleDouble `._*` files alongside several tracked/untracked files, e.g. `._CMakeLists.txt`, `._Makefile`, `._bin`, and `._*.o` inside `compiler/src/`.)*

### Entry Point & How to Run the Language

- **Compiler Entry Point:** `compiler/src/main.cpp` → `ipar::Driver::run(argc, argv)` (`bin/iparc`).
- **IPAR Program Entry Point:** Every IPAR executable requires a top-level `fn main()` (returning `void` or `int`).
- **Build & Run Commands:**
  ```bash
  # Build compiler (bin/iparc) and runtime (runtime/libipar_runtime.a)
  make

  # Run an IPAR program directly (compiles to temp binary and executes)
  ./bin/iparc run examples/math.ipar

  # Compile to a standalone native executable
  ./bin/iparc build examples/hello.ipar -o hello
  ./hello

  # Install globally to ~/.local/bin/iparc
  ./install.sh
  ```

---

## 3. LANGUAGE DESIGN

### Complete List of Keywords (`compiler/src/lexer/Lexer.cpp` & `Token.h`)

17 reserved keywords:
- **Declarations & Control Flow:** `fn`, `let`, `const`, `if`, `else`, `while`, `for`, `in`, `return`
- **Boolean Literals:** `true`, `false`
- **Primitive Type Keywords:** `int`, `float`, `bool`, `string`, `char`, `void`

### Complete List of Operators & Delimiters (`Token.h` / `Lexer.cpp`)

- **Arithmetic:** `+`, `-`, `*`, `/`, `%`
- **Unary:** `-`, `!`
- **Assignment:** `=`
- **Comparison:** `==`, `!=`, `<`, `<=`, `>`, `>=`
- **Logical:** `&&`, `||`, `!`
- **Range & Type Arrow:** `..`, `->`
- **Delimiters:** `(`, `)`, `{`, `}`, `[`, `]`, `:`, `;`, `,`, `.` *(Note: `[`, `]`, and `.` are tokenized by the Lexer but not used in any Parser grammar rule yet.)*
- **Comments:** `//` (single-line), `/* ... */` (block)

### Data Types (`compiler/include/ipar/ast/AST.h`)

| Type | IR / LLVM Representation | Description |
| :--- | :--- | :--- |
| `int` | `IRType::I64` / `i64` | 64-bit signed integer |
| `float` | `IRType::F64` / `double` | 64-bit IEEE-754 double-precision float |
| `bool` | `IRType::I1` / `i1` | Boolean (`true` / `false`) |
| `string` | `IRType::Ptr` / `ptr` | Pointer to null-terminated UTF-8/ASCII C string |
| `char` | `IRType::I64` / `i64` | 8-bit character literal widened to 64-bit integer in IR |
| `void` | `IRType::Void` / `void` | Empty return type |
| `Custom` | `IRType::Ptr` / `ptr` | Parsed in `Parser::parseType()` for identifiers, but no user-defined types exist |

### Grammar / Syntax Rules (EBNF Verified Against `Parser.cpp`)

```ebnf
Program        ::= ( FunctionDecl | VarDecl )* EOF ;

FunctionDecl   ::= "fn" Identifier "(" [ ParamList ] ")" [ "->" Type ] Block ;
ParamList      ::= Param ( "," Param )* ;
Param          ::= Identifier ":" Type ;
Type           ::= "int" | "float" | "bool" | "string" | "char" | "void" | Identifier ;

Block          ::= "{" Statement* "}" ;
Statement      ::= VarDecl
                 | IfStmt
                 | WhileStmt
                 | ForStmt
                 | ReturnStmt
                 | Block
                 | ExprStmt ;

VarDecl        ::= ( "let" | "const" ) Identifier [ ":" Type ] [ "=" Expr ] [ ";" ] ;
IfStmt         ::= "if" Expr Block [ "else" ( IfStmt | Block ) ] ;
WhileStmt      ::= "while" Expr Block ;
ForStmt        ::= "for" Identifier "in" RangeExpr Block ;
ReturnStmt     ::= "return" [ Expr ] [ ";" ] ;
ExprStmt       ::= Expr [ ";" ] ;

Expr           ::= Assignment ;
Assignment     ::= Identifier "=" Assignment | LogicalOr ;
LogicalOr      ::= LogicalAnd ( "||" LogicalAnd )* ;
LogicalAnd     ::= Equality ( "&&" Equality )* ;
Equality       ::= Comparison ( ( "==" | "!=" ) Comparison )* ;
Comparison     ::= RangeExpr ( ( "<" | ">" | "<=" | ">=" ) RangeExpr )* ;
RangeExpr      ::= Term [ ".." Term ] ;
Term           ::= Factor ( ( "+" | "-" ) Factor )* ;
Factor         ::= Unary ( ( "*" | "/" | "%" ) Unary )* ;
Unary          ::= ( "-" | "!" ) Unary | Primary ;
Primary        ::= IntLiteral | FloatLiteral | "true" | "false" | StringLiteral | CharLiteral
                 | Identifier [ "(" [ ArgList ] ")" ]
                 | "(" Expr ")" ;
ArgList        ::= Expr ( "," Expr )* ;
```
*(Parser quirk: `parseExpressionStatement()` does not actually enforce `;` even between consecutive expression statements inside a block; `parseVarDecl()` and `parseReturnStatement()` only require `;` if not followed by `}` or `EOF`.)*

### Supported vs. Missing Features

- **Variables & Constants:** **SUPPORTED** (`let` mutable with optional type inference or `: type`; `const` immutable).
- **Loops:** **SUPPORTED** (`while cond { ... }` and `for var in start..end { ... }` half-open integer ranges). No `break` or `continue`.
- **Conditions:** **SUPPORTED** (`if cond { ... } else if cond { ... } else { ... }`; requires `bool` condition).
- **Functions:** **SUPPORTED** (top-level `fn`, typed params, optional `-> ReturnType`, recursion, out-of-order forward calls, builtin overloading for `print`/`println`/`Show`).
- **Classes / Structs:** **NOT FOUND / MISSING** (no `class`, `struct`, `enum`, `interface`, or methods in Lexer/Parser/AST).
- **Modules / Imports:** **NOT FOUND / MISSING** (single-file compilation only; no `import` keyword or multi-file linker orchestration in `iparc`).
- **Error Handling:** **NOT FOUND / MISSING** (no `try`/`catch`, `throw`, `Result<T, E>`, or `?` operator).
- **File I/O:** **NOT FOUND / MISSING** (runtime only supports `stdin`/`stdout` via `input()`, `print()`, `println()`, `Show()`).

### Missing or Half-Finished Features

1. **Global variables (`Program::globals`):** Parsed and type-checked by `Parser` and `SemanticAnalyzer`, then **completely skipped** by `IRGenerator::generate()` (which only iterates over `program.functions`).
2. **String concatenation (`string + string`):** Explicitly allowed in `SemanticAnalyzer::visit(BinaryExpr)` (`E0013` only triggers for mismatched types), but emits an invalid `Add` on `IRType::Ptr` instead of calling a runtime string-concat helper.
3. **String equality (`string == string`):** Allowed in `SemanticAnalyzer`, but lowers to pointer comparison (`icmp eq ptr` / `cmp x9, x10`) rather than `strcmp`.
4. **Short-circuit logical operators (`&&`, `||`):** Documented in `LANGUAGE_SPEC.md`, but `IRGenerator` evaluates both sides eagerly before emitting `And`/`Or`.
5. **Floating-point on `--backend=arm64`:** `ARM64CodeGen` has no `ImmFloat` handling or `D0`–`D7` FP instructions; `float` only works on `--backend=llvm`.
6. **`ipar_exit(code)` builtin:** Implemented in `runtime/src/runtime.c` and documented in `docs/STANDARD_LIBRARY.md`, but never registered in `SemanticAnalyzer::registerBuiltins()`.
7. **`Custom` type names:** `Parser::parseType()` accepts arbitrary identifiers as `TypeKind::Custom`, but `SemanticAnalyzer` has no type table to validate or resolve them.
8. **Empty planned directories:** `stdlib/`, `bootstrap/`, `docs/spec/`, `tests/lexer/`, `tests/parser/`, `tests/codegen/` are all empty.
9. **Arrays, structs, enums, `break`/`continue`, modules, generics, heap collections:** All missing.

### 5 Real Sample Programs from the Repo

**1. Hello World ([examples/hello.ipar](file:///Volumes/AYUSH/PROJECT%20/ipar/examples/hello.ipar))**
```ipar
fn main() {
    print("Hello, IPAR!");
}
```

**2. Functions & Addition ([examples/add.ipar](file:///Volumes/AYUSH/PROJECT%20/ipar/examples/add.ipar))**
```ipar
fn add(a: int, b: int) -> int {
    return a + b;
}

fn main() {
    let result = add(10, 20);
    print(result);
}
```

**3. Conditionals ([examples/condition.ipar](file:///Volumes/AYUSH/PROJECT%20/ipar/examples/condition.ipar))**
```ipar
fn main() {
    let x: int = 10;

    if x > 5 {
        print("Greater");
    } else {
        print("Smaller");
    }
}
```

**4. Loops ([examples/loop.ipar](file:///Volumes/AYUSH/PROJECT%20/ipar/examples/loop.ipar))**
```ipar
fn main() {
    let count = 0;
    while count < 5 {
        count = count + 1;
    }
    print("While count: ");
    println(count);

    print("For loop: ");
    for i in 0..5 {
        print(i);
        print(" ");
    }
    println();
}
```

**5. Recursion: Factorial & Fibonacci ([examples/math.ipar](file:///Volumes/AYUSH/PROJECT%20/ipar/examples/math.ipar))**
```ipar
fn factorial(n: int) -> int {
    if n <= 1 {
        return 1;
    }
    return n * factorial(n - 1);
}

fn fibonacci(n: int) -> int {
    if n <= 0 {
        return 0;
    }
    if n == 1 {
        return 1;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

fn main() {
    print("factorial(5) = ");
    println(factorial(5));

    print("fibonacci(7) = ");
    println(fibonacci(7));
}
```

---

## 4. INTERNALS

### Compiler & Runtime Pipeline

| Stage | Location | How It Works |
| :--- | :--- | :--- |
| **Driver / CLI** | `compiler/src/driver/Driver.cpp`, `compiler/src/main.cpp` | Parses CLI commands (`build`, `run`, `check`, `emit-*`, `doctor`), reads source file, orchestrates pipeline, manages temp `.o`/exe files. |
| **Diagnostics** | `compiler/src/diagnostics/Diagnostic.cpp` | Collects errors/warnings/notes with `SourceLocation` and renders Rust-style ANSI-colored snippets with line numbers, `^^^` underlines, and help hints. |
| **Lexer** | `compiler/src/lexer/Lexer.cpp`, `Token.cpp` | Hand-written scanner producing `Token`s with line/col/offset; handles escapes (`\n`, `\t`, `\r`, `\\`, `\"`, `\'`, `\0`), `//` and `/* */` comments, and range `..`. |
| **Parser & AST** | `compiler/src/parser/Parser.cpp`, `compiler/src/ast/AST.cpp` | Recursive-descent parser building `std::unique_ptr` AST nodes (`Program`, `FunctionDecl`, `VarDeclStmt`, `IfStmt`, `WhileStmt`, `ForStmt`, `BinaryExpr`, `CallExpr`, etc.) with `ASTVisitor` dispatch. |
| **Semantic Analyzer** | `compiler/src/semantic/SemanticAnalyzer.cpp` | Two-pass AST visitor: Pass 1 registers function signatures (supporting forward calls and overloading by param types); Pass 2 resolves lexical scopes (`Scope` chain), infers `let` types, enforces `const`, checks types and return signatures. |
| **IR & IRGen** | `compiler/src/ir/IR.cpp`, `IRGenerator.cpp` | Lowers AST into target-independent 3-address SSA-like quad instructions (`Alloca`, `Load`, `Store`, arithmetic, comparisons, `Br`, `CondBr`, `Call`, `Ret`) grouped into `IRBasicBlock`s inside `IRFunction`s; interns string literals. |
| **LLVM Backend** | `compiler/src/codegen/llvm/LLVMIRCodeGen.cpp` | Emits textual LLVM IR (`.ll`) with `target triple`, `private unnamed_addr` strings, `declare` runtime signatures, and basic type coercions (`zext`, `trunc`, `sitofp`, `icmp ne 0`). |
| **ARM64 Backend** | `compiler/src/codegen/arm64/ARM64CodeGen.cpp`, `ARM64AsmEmitter.cpp`, `ARM64Encoder.cpp`, `ARM64Registers.cpp` | Allocates 8-byte stack slots per virtual reg/local relative to `X29` (`FP`), builds 16-byte aligned AAPCS64 stack frames, emits `.s` text via `ARM64AsmEmitter`. (`ARM64Encoder` encodes 32-bit words directly but is unused.) |
| **Object & Linker** | `compiler/src/object/AssemblerDriver.cpp`, `MachOEmitter.cpp`, `compiler/src/linker/Linker.cpp` | `AssemblerDriver` writes temp `.ll`/`.s` and runs `clang -c` to build `.o`. `Linker` runs `clang` to link `.o` + `libipar_runtime.a` + `-lm`. (`MachOEmitter` is unused.) |
| **Runtime** | `runtime/src/runtime.c`, `runtime/include/ipar_runtime.h` | Minimal C runtime implementing `print_*`, `println_*`, `ipar_input` (4096-byte static `fgets` buffer), and `ipar_exit`. |

### Known Bugs, TODOs, Hacky Code, and Performance Problems

- **Explicit `TODO` / `FIXME` / `HACK` comments:** **NOT FOUND** (grep returned 0 matches in `compiler/`, `runtime/`, `tools/`, `tests/`).
- **Bugs & Half-Finished Behavior Found by Inspection:**
  1. **Dead code (`MachOEmitter` & `ARM64Encoder`):** `Driver.cpp` never calls `ARM64CodeGen::encodeAll()` or `MachOEmitter::writeObjectFile()`. Even `--backend=arm64` shells out to `clang -c -x assembler` via `AssemblerDriver::assemble()`.
  2. **Global variables silently dropped:** `IRGenerator::generate()` ignores `Program::globals`, causing any top-level `let`/`const` to reference `%undefined`.
  3. **`string + string` crashes/miscompiles:** Permitted in `SemanticAnalyzer.cpp:159`, emitted as `add i64 <ptr>, <ptr>` in `LLVMIRCodeGen.cpp` (invalid LLVM IR) and pointer addition in `ARM64CodeGen.cpp`.
  4. **Missing return-path analysis:** `SemanticAnalyzer` checks return types on `ReturnStmt`, but never verifies that all control-flow paths in a non-void function actually execute a `return`. `IRGenerator` and `LLVMIRCodeGen` silently fall back to returning `0` / `0.0` / `false` / `null`.
  5. **`--backend=arm64` lacks `float` support & 9+ arguments & large stack frames:** `ARM64CodeGen` skips `ImmFloat`, uses integer `X9`/`X10` for all ops, drops args beyond index 7, emits `mov reg, #imm` which fails assembly for arbitrary 64-bit constants, and uses `[x29, #-offset]` which breaks once local/temp slots exceed 32 (`-256` byte `stur` limit).
  6. **No short-circuiting on `&&` / `||`:** `IRGenerator::visit(BinaryExpr)` evaluates both `lhs` and `rhs` eagerly.
  7. **`std::cctype` UB in `Lexer.cpp`:** Calls `std::isalnum(peek())`, `std::isdigit(c)`, `std::isalpha(c)` without casting `char` to `unsigned char`.
  8. **Loop `Alloca` stack growth:** `IRGenerator::visit(VarDeclStmt)` emits `alloca` in the current block rather than the function entry block; declaring `let` variables inside a `while`/`for` loop grows the stack on every iteration in LLVM IR.
  9. **Parser recovery / semicolon gaps:** `Parser::consume()` does not advance on mismatch; `parseExpressionStatement()` silently skips missing `;`; `parseForStatement()` can construct a `ForStmt` with a null `range` pointer on invalid syntax (`E1004`).
  10. **CLI flag parsing & shell injection risks:** `Driver::parseArgs()` silently ignores unknown `-flags`; `Driver`, `AssemblerDriver`, and `Linker` build shell command strings passed to `popen()`/`std::system()` using naive `"..."` quoting.
  11. **Runtime `input()` static buffer & `ipar_exit`:** `ipar_input()` returns a single global `static char s_input_buffer[4096]` (overwritten on subsequent `input()` calls, truncates >4095 chars), and `ipar_exit` is missing from `SemanticAnalyzer::registerBuiltins()`.
- **Hacky Code & Performance Problems:**
  - `ARM64CodeGen` allocates a brand-new 8-byte stack slot for *every single virtual IR register* (`%r0`, `%r1`, ...) with zero register allocation, generating heavy stack load/store traffic for simple expressions.
  - `ARM64CodeGen` implements logical `&&` using `MUL` (`// For 0/1, mul acts as logical AND`).
  - `DiagnosticEngine::getLine()` constructs a new `std::stringstream` and rescans the entire source file from line 1 for every diagnostic (`O(lines * diagnostics)`), and `printAll()` always outputs ANSI color escapes even when stderr is not a TTY.
  - `Driver::run()` spawns external `clang` subprocesses twice per `build`/`run` (once to compile `.ll`/`.s` → `.o`, once to link `.o` → binary).

---

## 5. TOOLING

- **CLI Commands (`iparc`):**
  - `iparc build <file.ipar> [-o <out>]` — Compile to native executable
  - `iparc run <file.ipar>` — Compile to temp binary and run immediately
  - `iparc check <file.ipar>` — Run lexer, parser, and semantic analyzer only
  - `iparc emit-ir <file.ipar> [-o <out>]` — Print IPAR 3-address IR
  - `iparc emit-llvm <file.ipar> [-o <out>]` — Print LLVM IR (`.ll`)
  - `iparc emit-asm <file.ipar> [-o <out>]` — Print ARM64 assembly (`.s`)
  - `iparc emit-obj <file.ipar> [-o <out>]` — Emit native relocatable object file (`.o`)
  - `iparc doctor` — Check `clang`, `clang++`, `libipar_runtime.a`, `cmake`, and `llvm-config`
  - `iparc version` / `-v` / `--version`, `iparc help` / `-h` / `--help`
  - Flags: `--backend <llvm|arm64>`, `--target <triple>`, `--debug`, `--release`, `--verbose`
- **REPL:** **NOT FOUND**
- **Error Message Quality:** **Strong** for a v1 compiler — Rust-style colored diagnostics (`error[E2014]`, line gutters, `--> file:line:col`, `^^^` carets, and actionable `help:` hints), covering `E0001`–`E0009` (lexer), `E1001`–`E1007` (parser), `E0012`–`E0013` and `E2001`–`E2023` (semantic), plus `W0001`. Needs TTY detection for ANSI codes and more accurate token highlight lengths (many semantic errors pass `length = 1`).
- **Standard Library (`stdlib/`):** **NOT FOUND** (`stdlib/` directory is empty). Only the minimal C static runtime (`runtime/libipar_runtime.a`) exists with:
  - `print(val)` (`string`, `int`, `float`, `bool`, `char`)
  - `println()` / `println(val)` (`string`, `int`, `float`, `bool`, `char`)
  - `Show()` / `Show(val)` (builtin alias for `println` in `SemanticAnalyzer.cpp`)
  - `input() -> string`
  - `ipar_exit(code: int)` (in C runtime, not yet registered in compiler semantic builtins)
- **Package Manager:** **NOT FOUND** (an old Python `ipm.py` was deleted in the working tree; an aspirational `ipm.json` template remains in `ipar-skill/templates/project-template/ipm.json`).
- **Editor Support:** **PARTIAL / BROKEN** — `editors/vscode/` provides a `vscode-ipar` extension (`package.json`, `language-configuration.json`, `syntaxes/ipar.tmLanguage.json`), **but the TextMate grammar and comment config are completely out of date** (matching legacy English-like keywords `Set`, `Show`, `Note ... .`, `If ... then ... End` instead of `fn`, `let`, `const`, `//`, `/* */`, `int`, `float`). No LSP server exists despite the extension description claiming language server integration.

---

## 6. TESTING

### Existing Tests & How to Run Them

1. **Native C++ Test Suite (`tests/cpp/test_main.cpp` → `bin/ipar_tests`):**
   - Run via `make test` (or `./bin/ipar_tests`, or `ctest` when built with CMake).
   - Contains 10 unit + E2E tests covering Lexer tokens/locations, invalid string error, AST precedence, invalid syntax error, Semantic codes (`E0012`, `E2010`, `E2014`, `E2021`), LLVM IR unit generation, CLI meta commands (`--version`, `--help`, `doctor`), `Show("Hello, World!")` build+run, integration fixtures on both `llvm` and `arm64` backends, and LLVM float arithmetic + recursion.
2. **Python CLI Integration Suite (`tools/run_tests.py`):**
   - Run via `python3 tools/run_tests.py`.
   - Contains 11 CLI tests running `./bin/iparc` (`check`, `emit-ir`, `emit-asm`, `run`) against `examples/` and `tests/semantic/` + `tests/integration/`.
3. **Empty Test Directories:** `tests/lexer/`, `tests/parser/`, and `tests/codegen/` are empty (`NOT FOUND` inside them).

### Test Coverage Estimate & Untested Areas

- **Estimated Coverage:** **Low–Moderate (~30–40% of compiler surface; strong happy-path coverage for integers/control-flow, weak edge-case and negative-path coverage).**
- **Untested Areas:**
  - `float` arithmetic/comparisons on `--backend=arm64` (known broken)
  - `char` literals, escape sequences (`\t`, `\r`, `\\`, `\0`), and `/* ... */` block comments (including `E0001`)
  - Interactive `input()` runtime function
  - Logical `&&` / `||` / `!` and unary `-`
  - Global variables (`let` / `const` at top level — currently silently broken)
  - String concatenation (`"a" + "b"` — currently broken) and string equality
  - `emit-obj`, `--debug`, `--target`, and `Show()` with `bool`/`char`
  - Error recovery on malformed programs and remaining diagnostic codes (`E0002`, `E0004`–`E0009`, `E1001`–`E1007`, `E2001`–`E2009`, `E2011`–`E2013`, `E2015`–`E2020`, `E2022`–`E2023`)
  - `MachOEmitter` and `ARM64Encoder` (dead code, 0% tested)

### Live Test Execution Results (Run During This Audit)

**1. `make test` (`./bin/ipar_tests`):**
```text
Running IPAR Native C++ Compiler Test Suite

  Testing Lexer: tokens & source locations ... [PASS]
  Testing Lexer: invalid string diagnostic ... [PASS]
  Testing Parser/AST: operator precedence ... [PASS]
  Testing Parser: invalid syntax error ... [PASS]
  Testing Semantic: error codes (E0012/E2010/E2014/E2021) ... [PASS]
  Testing LLVM IR: module & float/string emission ... [PASS]
  Testing CLI: --version, --help, doctor ... [PASS]
  Testing E2E: build & run Show("Hello, World!") ... [PASS]
  Testing E2E: integration suite (llvm & arm64 backends) ... [PASS]
  Testing E2E: LLVM float arithmetic & recursion ... [PASS]

--------------------------------------------------
Total: 10 | Passed: 10 | Failed: 0
--------------------------------------------------
```

**2. `python3 tools/run_tests.py`:**
```text
Running IPAR Compiler Test Suite

[1. Lexer & Parser Tests]
  Testing Lexer & Parser Grammar Check................. [PASS]

[2. Semantic Analysis Tests]
  Testing Undefined Variable (E0012)................... [PASS]
  Testing Type Mismatch Check (E2014).................. [PASS]
  Testing Const Reassignment Check (E2010)............. [PASS]
  Testing Return Type Mismatch Check (E2021)........... [PASS]

[3. IR & ARM64 CodeGen Tests]
  Testing Intermediate Representation Emit............. [PASS]
  Testing ARM64 Target Assembly Emit................... [PASS]

[4. Native Execution Integration Tests]
  Testing hello.ipar -> Mach-O Executable.............. [PASS]
  Testing math.ipar -> Arithmetic & Functions.......... [PASS]
  Testing condition.ipar -> Branching & Chaining....... [PASS]
  Testing loops.ipar -> For & While Loop Execution..... [PASS]

--------------------------------------------------
Total Tests: 11 | Passed: 11 | Failed: 0
--------------------------------------------------
```

---

## 7. PUBLISH READINESS

- **Documentation & Community Files:**
  - `README.md`: **PRESENT** (needs minor updates to reflect default LLVM backend + `doctor`/`emit-llvm` vs `MachOEmitter` status)
  - `LICENSE`: **PRESENT** (MIT)
  - `CONTRIBUTING.md`: **PRESENT** (still mentions macOS-only + Python 3 even though C++ tests and CMake are cross-platform)
  - `docs/` + `LANGUAGE_SPEC.md` + `BOOK.md` + `IPAR_Programming_Language_Book.pdf`: **PRESENT** (very thorough, though `docs/legacy/` and `ipar-skill/`/`references/` contain conflicting legacy-syntax docs)
  - `examples/`: **PRESENT** (5 working `.ipar` files)
  - `CHANGELOG.md` / `.github/workflows/` CI: **NOT FOUND**
- **Packaging Files (Root):**
  - `pyproject.toml`: **NOT FOUND**
  - `package.json`: **NOT FOUND** at root (`editors/vscode/package.json` exists only for the VS Code extension)
  - `Cargo.toml`: **NOT FOUND**
  - `setup.py`: **NOT FOUND** *(legacy `ipar.egg-info/` was deleted from working tree)*
  - *(Build/install uses `Makefile`, `CMakeLists.txt`, and `install.sh`.)*
- **Git Status, Branches, Remote, Version:**
  - **Branch:** `main` (tracking `origin/main`)
  - **Remote URL:** `https://github.com/iparayush/IPAR.git`
  - **Git Tags:** **NOT FOUND** (no release tags exist)
  - **Version Number:** Inconsistent across files (`1.1.0-dev` in `Driver.cpp`, `1.1.0` in `CMakeLists.txt`, `1.0.0` in `LANGUAGE_SPEC.md`, `v0.1.0` in `docs/book/part2_ch25_to_ch30.md`)
  - **Working Tree State (CRITICAL):** **Dirty / Uncommitted Major Rewrite.** `git status` shows the previous Python implementation (`ipar_lang/`, `ipar.py`, `ipm.py`, `build/`, `dist/`, `my_project/`, and **1,983 deleted `venv/` files**) staged/unstaged for deletion, while the entire C++20 compiler (`compiler/`, `runtime/`, `CMakeLists.txt`, `.gitignore`, `docs/`, `tests/`, `tools/`) is currently **untracked (`??`)**. Also contains `.DS_Store`, `._*` AppleDouble files, compiled `.o`/`.a`/`bin/*` binaries, and stray `test.ipar`.
- **Name Conflicts (GitHub / PyPI / npm):**
  - Web search found **no prominent standalone programming language named "IPAR"** and **no exact-match `ipar` package on PyPI or npm**.
  - Existing partial collisions to be aware of:
    - **GitHub (`iparchive`):** *IPAR Project (InterPlanetary Archive)* uses `ipar-cli` (Go) and `ipar.tech` (TypeScript).
    - **PyPI:** `fastatomstruct` has an `ipar` submodule (`fastatomstruct.ipar`), and agricultural/crop libraries use iPAR (*Intercepted Photosynthetically Active Radiation*).
    - **Scientific Computing:** `ipar` is a common variable/array name in Fortran/C++ numerical solvers (Ipopt, Pardiso) and CERN ROOT.
    - **Conclusion:** Naming collision risk is **low** for a programming language, though `iparc` / `ipar-lang` is safer for package registries if ever published there.

---

## 8. FINAL OUTPUT

### Readiness Checklist (DONE / PARTIAL / MISSING)

| Area | Status | Notes |
| :--- | :--- | :--- |
| Core C++20 Lexer / Parser / AST | **DONE** | Clean recursive-descent frontend with 17 keywords & core expressions |
| Two-Pass Semantic Analyzer | **PARTIAL** | Type checking/inference/const work; missing return-path check, custom type check, `ipar_exit` |
| Target-Independent IR (`IPAR IR`) | **PARTIAL** | Clean 3-address IR; drops globals, lacks short-circuit `&&`/`\|\|`, puts loop `alloca` in loop body |
| LLVM IR Backend (`--backend=llvm`) | **DONE** | Supports `int`, `float`, `bool`, `char`, `string` literals, control flow, recursion |
| ARM64 Backend (`--backend=arm64`) | **PARTIAL** | Works for ints/loops/calls; lacks `float`, 9+ args, large offsets; `ARM64Encoder`/`MachOEmitter` dead code |
| CLI & Diagnostics (`iparc`) | **DONE** | `build`, `run`, `check`, `emit-*`, `doctor`, Rust-style colored diagnostics |
| Runtime & Standard Library | **PARTIAL** | C I/O runtime works (`print`, `println`, `Show`, `input`); `stdlib/` is empty; no file I/O or strings lib |
| Tests & CI | **PARTIAL** | 10 C++ tests + 11 Python tests pass; missing edge-case coverage and GitHub Actions CI |
| VS Code Extension | **PARTIAL** | Manifest exists, but TextMate grammar highlights obsolete English syntax |
| Compound Types (Arrays, Structs, Enums) | **MISSING** | Not implemented in compiler |
| Modules / Imports / Package Manager | **MISSING** | Single-file only; no `import` or `ipm` |
| REPL & LSP | **MISSING** | Not implemented |
| Clean Git Commit & Release Tagging | **MISSING** | Entire C++ rewrite is untracked; 1,983 `venv/` deletions uncommitted |

---

### Top 10 Priorities to Fix Before Public Release

1. **Clean up Git history & working tree:** Remove `.DS_Store`, `._*` AppleDouble files, stray `test.ipar`, and tracked `venv/`/`dist/`/`build/` artifacts; ensure `.gitignore` ignores `*.o`, `*.a`, `bin/`, `build/`, `.DS_Store`, `._*`; commit the C++20 compiler cleanly to `main`.
2. **Fix the critical silent compiler bugs:**
   - Emit `Program::globals` in `IRGenerator` (or reject top-level `let`/`const` cleanly until supported).
   - Either implement runtime `string + string` concatenation (and `strcmp` for `==`/`!=`) or reject `string + string` in `SemanticAnalyzer` instead of emitting broken LLVM IR.
   - Add control-flow return-path checking for non-void functions (`E2022`).
   - Register `ipar_exit` in `SemanticAnalyzer::registerBuiltins()`.
3. **Unify or clearly scope the two backends (`llvm` vs `arm64`):** Either implement `float` and large-immediate/large-frame handling in `ARM64CodeGen` (and wire or remove the unused `ARM64Encoder`/`MachOEmitter`), or document `--backend=arm64` explicitly as an integer-only educational backend while keeping `--backend=llvm` default.
4. **Fix `IRGenerator` correctness & safety issues:** Hoist `alloca` instructions to the function `entry` block (fixing stack growth inside loops), implement short-circuit evaluation for `&&` and `||`, and fix `Lexer.cpp` `<cctype>` `unsigned char` casts.
5. **Update the VS Code extension (`editors/vscode/`):** Rewrite `syntaxes/ipar.tmLanguage.json` and `language-configuration.json` to match the real `.ipar` v1.x grammar (`fn`, `let`, `const`, `if`/`else`, `while`, `for`, `in`, `return`, `//`, `/* */`, primitive types) and remove inaccurate LSP claims until an LSP exists.
6. **Eliminate conflicting legacy & duplicate docs:** Remove or clearly quarantine `docs/legacy/`, outdated legacy `.ipar` files inside `ipar-skill/examples/` and `.agents/skills/ipar-programming/`, and deduplicate `ipar-skill/` vs `.agents/skills/`.
7. **Align version numbers & documentation:** Reconcile `1.1.0-dev` (`Driver.cpp`), `1.1.0` (`CMakeLists.txt`), `1.0.0` (`LANGUAGE_SPEC.md`), and `v0.1.0` (`BOOK.md` roadmap), and document the LLVM backend accurately in `README.md` and `CONTRIBUTING.md`.
8. **Harden CLI & process invocation:** Validate unknown CLI flags in `Driver::parseArgs()`, add TTY detection to `DiagnosticEngine` (or `--color=never`), and avoid fragile shell quoting in `AssemblerDriver`/`Linker`/`Driver` (`execvp`/`CreateProcess` or strict escaping).
9. **Add GitHub Actions CI & expand test coverage:** Automate `cmake` / `make test` + `python3 tools/run_tests.py` on macOS (and Linux via LLVM backend) in `.github/workflows/ci.yml`, and populate `tests/lexer/`, `tests/parser/`, `tests/codegen/` with edge-case and negative tests.
10. **Populate `stdlib/` or add basic compound types (`[T]` / `struct`) if targeting v1.0:** At minimum, provide basic array/string/math utilities or clearly label the current release as `v0.1.0` / `v1.0.0-alpha` (educational/systems core) so users' expectations match implemented features.

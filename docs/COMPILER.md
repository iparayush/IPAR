# IPAR Compiler Internals (`iparc`)

This document describes the internal modules of the `iparc` compiler (`compiler/src/`).

---

## Compiler Pipeline

1. **Source Management & Diagnostics (`diagnostics/`)**:
   - `SourceLocation`: Tracks line, column, length, and source file index.
   - `DiagnosticEngine`: Multi-file source registry with line caching, TTY/`NO_COLOR` color detection, `--color=auto|always|never`, caret spans, and codes `E0001`–`E2035` + `W0001`.

2. **Driver, Formatter & REPL (`driver/`)**:
   - `Driver`: CLI parsing (`build`, `run`, `check`, `emit-ir`, `emit-llvm`, `emit-asm`, `emit-obj`, `fmt`, `repl`, `doctor`, `version`, `help`), multi-file `import` loading with cycle detection (`E1008`, `E1009`), and toolchain dispatch.
   - `Process`: `execvp`-based subprocess execution avoiding shell command injection or quoting bugs.
   - `Formatter`: Deterministic source formatter backing `iparc fmt`.

3. **Lexical Analysis (`lexer/`)**:
   - `Lexer`: Safe `unsigned char` scanning of identifiers, keywords, numbers, chars, strings, escapes, `//` and `/* */` comments.

4. **Parser & AST (`parser/`, `ast/`)**:
   - `Parser`: Recursive-descent + Pratt operator-precedence parser constructing AST nodes for globals, imports, structs, functions, control flow (`if`/`while`/`for`/`break`/`continue`), arrays, indexing, member access, compound updates, and literals.

5. **Semantic Analysis (`semantic/`)**:
   - `SemanticAnalyzer`: Multi-pass validation covering struct definitions, globals, function overload signatures, lexical scopes, type inference, array/struct checks, return-path exhaustiveness (`E2022`), loop-context checks (`E2024`, `E2025`), and builtin signatures.

6. **Intermediate Representation (`ir/`)**:
   - `IRGenerator`: Emits 3-address SSA-style IR with hoisted entry-block `Alloca` instructions, short-circuit CFG lowering for `&&`/`||`, `L_for_step` loop continue targets, array/struct/string runtime lowering, and global declarations.

7. **Code Generation & Linking (`codegen/`, `object/`, `linker/`)**:
   - `LLVMIRCodeGen` *(default)*: Emits host-triple LLVM IR targeting macOS and Linux via `clang` (`-O0`..`-O3`).
   - `ARM64CodeGen` / `ARM64AsmEmitter` *(experimental, integer-only)*: Emits AAPCS64 assembly text (explicitly rejects `float` / `>8` args); `experimental/` archives unused early `MachOEmitter` and `ARM64Encoder` prototypes.
   - `AssemblerDriver` & `Linker`: Invokes `clang` via `execvp` to compile LLVM IR / assembly and statically link `libipar_runtime.a`.

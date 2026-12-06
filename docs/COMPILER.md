# IPAR Compiler Internals (`iparc`)

This document describes the internal modules and design of the `iparc` native compiler.

---

## Compiler Pipeline

1. **Source Manager & Diagnostics (`diagnostics/`)**:
   - `SourceLocation`: Line, column, byte offset, filename.
   - `DiagnosticEngine`: Formats rust-style compiler errors with source line previews, caret underlines, error codes (`E0001` - `E2023`), and helpful hints.

2. **Lexical Analysis (`lexer/`)**:
   - `Lexer`: Scans the raw character stream into strongly-typed `Token` objects.
   - Recognizes keywords, literals, punctuation, operators, escape codes, single-line `//` and multi-line `/* */` comments.

3. **Parser & AST (`parser/`, `ast/`)**:
   - `Parser`: Recursive descent parser with operator precedence parsing for binary expressions.
   - Produces strongly-typed AST nodes (`FunctionDecl`, `VarDeclStmt`, `IfStmt`, `WhileStmt`, `ForStmt`, `BinaryExpr`, `CallExpr`, etc.).

4. **Semantic Analysis (`semantic/`)**:
   - `SemanticAnalyzer`: Implements two-pass AST validation:
     - Pass 1: Global declarations and function signatures (supports out-of-order calls).
     - Pass 2: Type checking, type inference, symbol scoping, variable initialization, const mutation prevention, return type checks.

5. **Intermediate Representation (`ir/`)**:
   - Target-independent 3-address quad code organized into basic blocks and functions.
   - Instructions: `alloca`, `load`, `store`, `add`, `sub`, `mul`, `sdiv`, `srem`, `eq`, `ne`, `lt`, `gt`, `le`, `ge`, `cbr`, `br`, `ret`, `call`.

6. **ARM64 Code Generation (`codegen/arm64/`)**:
   - Lowers IPAR IR to ARM64 instructions complying with the **AAPCS64** procedure call standard.
   - Generates 16-byte aligned stack frames, sets up FP/LR pair (`stp fp, lr, [sp, #-16]!`), allocates local slots, and teardown (`ldp fp, lr, [sp], #16`, `ret`).
   - Translates branches to function-scoped local labels (`L_<func>_<block>`).

7. **Binary Machine Code Encoding (`codegen/arm64/ARM64Encoder.cpp`)**:
   - Converts `ARM64Instruction` instances directly into 32-bit little-endian machine instruction words:
     - `RET`: `0xd65f03c0`
     - `ADD/SUB`: shifted register and immediate forms
     - `MUL/SDIV/MSUB`: hardware multiply, divide, and modulo
     - `CMP/CSET`: condition testing and boolean flags
     - `STP/LDP`: frame register pair management
     - `LDR/STR`: load/store with signed/unsigned offsets
     - `ADRP/ADD`: PC-relative literal address generation for strings

8. **Mach-O Object Generation & Linking (`object/`, `linker/`)**:
   - `MachOEmitter`: Generates 64-bit Mach-O relocatable object files (`MH_OBJECT`, `CPU_TYPE_ARM64`).
   - `Linker`: Invokes the platform linker to link the object file with `libipar_runtime.a` into a final native executable binary.

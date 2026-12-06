# IPAR Compiler Architecture & Engineering Specification

**Compiler Name:** `iparc`  
**Target:** macOS Apple Silicon (AArch64 / ARM64)  
**Binary Format:** Mach-O 64-bit Relocatable & Executable  
**Author:** Ayush Suresh Ipar  

---

## 1. High-Level Pipeline

The `iparc` compiler translates IPAR source files into standalone machine code binaries without intermediate C transpilation or runtime bytecode interpretation:

```text
IPAR Source (*.ipar)
        │
        ▼
   [ Lexer ]             Tokenizes character stream into Tokens with source locations
        │
        ▼
   [ Parser ]            Constructs Abstract Syntax Tree (AST) using Recursive Descent
        │
        ▼
[ Semantic Analyzer ]    Validates types, scope bindings, and symbol declarations
        │
        ▼
 [ IR Generator ]        Lowers AST into target-independent 3-Address Intermediate Representation
        │
        ▼
[ ARM64 Backend ]        Performs stack frame allocation & AAPCS64 instruction selection
        │
        ▼
[ Machine Encoder ]      Encodes ARM64 instructions into binary 32-bit machine words
        │
        ▼
 [ Mach-O Emitter ]      Constructs 64-bit Mach-O object file (__text, __cstring, symbols, relocs)
        │
        ▼
   [ Linker ]            Links object file with libipar_runtime.a using macOS linker
        │
        ▼
Native Executable        Mach-O 64-bit arm64 standalone binary
```

---

## 2. Compilation Stages

### Stage 1: Lexical Analysis (`lexer/`)
The Lexer ([Lexer.cpp](file:///Users/ayushipar/Desktop/PROJECT%20/ipar/compiler/src/lexer/Lexer.cpp)) maintains a continuous stream of characters from the source buffer, tracking 1-indexed `line` and `col` coordinates. It uses lookahead (`peek()`, `peekNext()`) to differentiate single-character delimiters from multi-character operators (`=` vs `==`, `.` vs `..`, `-` vs `->`).

### Stage 2: Recursive Descent Parser (`parser/`)
The Parser ([Parser.cpp](file:///Users/ayushipar/Desktop/PROJECT%20/ipar/compiler/src/parser/Parser.cpp)) consumes the token stream to build an AST ([AST.h](file:///Users/ayushipar/Desktop/PROJECT%20/ipar/compiler/include/ipar/ast/AST.h)). It uses precedence climbing for binary expressions:

```text
Precedence Level 1 (Lowest):  ||
Precedence Level 2:           &&
Precedence Level 3:           ==, !=
Precedence Level 4:           <, <=, >, >=
Precedence Level 5:           .. (range)
Precedence Level 6:           +, -
Precedence Level 7 (Highest): *, /, %
```

### Stage 3: Semantic Analyzer (`semantic/`)
The Semantic Analyzer ([SemanticAnalyzer.cpp](file:///Users/ayushipar/Desktop/PROJECT%20/ipar/compiler/src/semantic/SemanticAnalyzer.cpp)) executes two distinct passes over the AST:
1. **Header Collection Pass**: Populates global functions and variable signatures into the root `Scope`, enabling functions to call each other out-of-order without forward declarations.
2. **Analysis Pass**: Recursively walks function bodies to enforce type rules, variable declaration before use, const immutability, and return type matching.

### Stage 4: Intermediate Representation (`ir/`)
The IPAR IR ([IR.h](file:///Users/ayushipar/Desktop/PROJECT%20/ipar/compiler/include/ipar/ir/IR.h)) is a quad-based, target-independent representation with virtual registers (`%r0`, `%r1`, ...) and basic blocks. Control flow is expressed strictly through unconditional (`br`) and conditional (`cbr`) jumps:

```text
function @add(a: i64, b: i64) -> i64 {
entry:
    %a_ptr = alloca i64
    store i64 %param_a, %a_ptr
    %b_ptr = alloca i64
    store i64 %param_b, %b_ptr
    %r0 = load i64 %a_ptr
    %r1 = load i64 %b_ptr
    %r2 = add i64 %r0, %r1
    ret i64 %r2
}
```

### Stage 5: ARM64 Instruction Selection (`codegen/arm64/`)
The code generator translates each IR basic block into ARM64 instructions following Apple Silicon ABI rules:
- **Calling Convention (AAPCS64)**: Arguments 0 through 7 are passed in registers `X0` through `X7`. Integer return values are placed in `X0`.
- **Stack Alignment**: The stack pointer `SP` must remain 16-byte aligned at all times.
- **Frame Layout**:
  ```text
  [ High Memory ]
    Caller Stack
    -------------------------
    Saved Link Register (X30 / LR)
    Saved Frame Pointer (X29 / FP)  <-- FP points here
    -------------------------
    Local Variables & Virtual Slots (-8(FP), -16(FP), ...)
    -------------------------
    16-Byte Padding / Outgoing Call Space  <-- SP points here
  [ Low Memory ]
  ```

### Stage 6: Machine Code Encoding (`codegen/arm64/ARM64Encoder.cpp`)
Instructions are encoded directly into 32-bit little-endian machine words:

- **`RET`**: `0xd65f03c0`
- **`MOV` (register to register)**: `ORR Xd, XZR, Xm` -> `0xaa0003e0 | (Rm << 16) | Rd`
- **`MOVZ` (immediate)**: `0xd2800000 | (imm16 << 5) | Rd`
- **`ADD` (immediate)**: `0x91000000 | (imm12 << 10) | (Rn << 5) | Rd`
- **`SUB` (immediate)**: `0xd1000000 | (imm12 << 10) | (Rn << 5) | Rd`
- **`MUL`**: `MADD Xd, Xn, Xm, XZR` -> `0x9b007c00 | (Rm << 16) | (Rn << 5) | Rd`
- **`SDIV`**: `0x9ac00c00 | (Rm << 16) | (Rn << 5) | Rd`
- **`MSUB` (Modulo)**: `0x9b008000 | (Rm << 16) | (Ra << 10) | (Rn << 5) | Rd`
- **`B.cond`**: `0x54000000 | (imm19 << 5) | cond`
- **`STP` (pre-indexed)**: `0xa9bf0000 | (simm7 << 15) | (Xt2 << 10) | (Xn << 5) | Xt1`
- **`LDP` (post-indexed)**: `0xa8c00000 | (simm7 << 15) | (Xt2 << 10) | (Xn << 5) | Xt1`

### Stage 7: Mach-O Object File Generation (`object/MachOEmitter.cpp`)
The emitter outputs valid 64-bit Mach-O relocatable object files (`MH_OBJECT`, `CPU_TYPE_ARM64`):
- `mach_header_64` (Magic: `0xfeedfacf`)
- `LC_SEGMENT_64`:
  - `__text` Section: Pure ARM64 machine code.
  - `__cstring` Section: String constants (null-terminated).
- `LC_BUILD_VERSION`: Declares macOS platform target (SDK 11.0+).
- `LC_SYMTAB`: Symbol table (`nlist_64`) containing external definitions (`_main`, `_add`) and undefined references (`_print_string`, `_print_int`).
- `LC_DYSYMTAB`: Dynamic symbol indices.
- Relocations: `ARM64_RELOC_BRANCH26` for function calls and `ARM64_RELOC_PAGE21` / `PAGEOFF12` for string literal addressing.

### Stage 8: Linking & System Driver (`linker/Linker.cpp`)
The linker driver combines the generated Mach-O object file with `libipar_runtime.a` using Apple's linker (`clang` driver / `ld64`), resolving the entry point and linking against macOS `libSystem.B.dylib`.

---

## 3. Runtime Library (`runtime/`)

The IPAR runtime library is a lightweight, zero-dependency static library written in C:
- Provides fast, buffered console output (`print_int`, `print_string`, `print_bool`, `print_float`, `print_char`).
- Provides safe, non-overflowing line input (`ipar_input`).
- Pre-compiled into `libipar_runtime.a` so client compilations link instantaneously.

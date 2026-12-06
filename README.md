# IPAR Programming Language

**IPAR** (`v0.1.0-alpha`) is a statically typed, native compiled programming language designed for clarity, safety, and direct CPU performance on macOS and Linux.

The IPAR compiler (`iparc`) compiles `.ipar` source code through a C++20 compiler pipeline to **LLVM IR** (default, cross-platform via `clang`) or **ARM64 assembly** (experimental, integer-only on Apple Silicon), statically linked against `libipar_runtime.a`.

---

## Architecture Pipeline

```text
IPAR Source Code (*.ipar + imports)
        ↓
      Lexer          (Character stream → Typed Token stream)
        ↓
      Parser         (Recursive Descent Pratt parser → Typed AST)
        ↓
 Semantic Analysis   (Globals, structs, arrays, type inference, return-path & scope checks)
        ↓
     IPAR IR         (Target-independent 3-address SSA-style IR with hoisted allocas)
        ↓
  ┌──────────────────────────────┬────────────────────────────────┐
  ▼                              ▼                                ▼
LLVM IR CodeGen (Default)    ARM64 CodeGen (Experimental)     `iparc fmt` / `repl`
  │                              │
  └──────────────► clang (-O0..-O3) + libipar_runtime.a ◄─────────┘
                                 │
                                 ▼
                         Native Executable
```

---

## Key Features

- **True Native Compilation**: Compiles directly to native macOS and Linux binaries via LLVM IR + `clang` (no interpreter, bytecode VM, or C source transpilation).
- **Rich Type System & Syntax**: `int`, `float`, `bool`, `char`, `string`, `void`, local type inference, top-level globals (`let` / `const`), compound assignment (`+=`, `-=`, `*=`, `/=`, `%=`), and `++` / `--`.
- **Composite Data Structures**: Dynamic (`[T]`) and fixed (`[T; N]`) arrays with runtime bounds checking, and user-defined `struct` types with dot field access and mutation.
- **Structured Control Flow**: `if`/`else if`/`else`, `while`, half-open `for i in start..end` loops, `break` / `continue`, short-circuit `&&` / `||`, and non-void return-path verification.
- **Modules & Standard Library**: Multi-file `import "file.ipar";` resolution with cycle detection, plus standard modules (`stdlib/math.ipar`, `stdlib/string.ipar`, `stdlib/array.ipar`, `stdlib/io.ipar`).
- **Rust-Style Diagnostics**: TTY-aware ANSI colors (`--color=auto|always|never`, `NO_COLOR`), caret underlines, and cataloged error codes (`E0001`–`E2035`, `W0001`).
- **Developer Tooling**: Built-in `iparc fmt` source formatter and `iparc repl` interactive evaluator.

---

## Quick Start

### 1. Build & Install the Compiler

Prerequisites: C++20 `clang++`, `clang`, `make`, and `python3` (on Linux, install `clang make python3 cmake`).

```bash
make
make install
```

This installs to `~/.local`:
- Executable: `~/.local/bin/iparc`
- Runtime Library: `~/.local/lib/libipar_runtime.a`
- Header: `~/.local/include/ipar/ipar_runtime.h`
- Standard Library: `~/.local/share/ipar/stdlib/`

### 2. First Program (`examples/hello.ipar`)

```ipar
fn main() {
    println("Hello, World!");
}
```

Compile and run:

```bash
./bin/iparc build examples/hello.ipar -o hello
./hello
```

Or compile and run immediately:

```bash
./bin/iparc run examples/hello.ipar
```

---

## CLI Commands & Flags

```bash
# Compilation & Execution
iparc build <file.ipar> [-o output]   # Compile and link native executable
iparc run <file.ipar>                 # Compile to temp binary and run
iparc check <file.ipar>               # Lex, parse, and type-check without linking

# Inspection & Tooling
iparc emit-ir <file.ipar>             # Output target-independent IPAR IR
iparc emit-llvm <file.ipar>           # Output LLVM IR (.ll)
iparc emit-asm <file.ipar>            # Output target assembly (.s)
iparc emit-obj <file.ipar>            # Output relocatable object file (.o)
iparc fmt [-w] [-o out] <file.ipar>   # Format IPAR source file
iparc repl                            # Start interactive IPAR REPL

# Options
#   --backend <llvm|arm64>            Select codegen backend (default: llvm; arm64 is experimental, integer-only)
#   --target <triple>                 Override clang target triple
#   -O0 | -O1 | -O2 | -O3             Set optimization level passed to clang
#   --debug | --release               Debug info or -O2 release optimization
#   --color=<auto|always|never>       Control colored diagnostics
#   --verbose                         Print invoked toolchain commands

# Meta
iparc doctor                          # Check toolchain environment
iparc version                         # Display version and backend summary
iparc help                            # Display command line help
```

---

## Documentation

- [Language Guide](docs/LANGUAGE.md)
- [Formal Language Specification](LANGUAGE_SPEC.md)
- [Compiler Internals](docs/COMPILER.md)
- [Architecture Guide](docs/ARCHITECTURE.md)
- [Diagnostic Error Index](docs/ERRORS.md)
- [Standard Library & Runtime](docs/STANDARD_LIBRARY.md)
- [Package Manager Design (`ipm`)](docs/PACKAGE_MANAGER.md)
- [Contributing Guide](CONTRIBUTING.md)
- [Changelog](CHANGELOG.md)

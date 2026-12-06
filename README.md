# IPAR Programming Language

**IPAR** is a modern, statically typed, native compiled systems programming language designed for clarity, safety, and raw CPU performance.

The IPAR compiler (`iparc`) compiles IPAR source code directly into **native ARM64 machine instructions and Mach-O executables** on Apple Silicon (macOS) through a clean, multi-stage compiler pipeline.

---

## Architecture Pipeline

```text
IPAR Source Code (*.ipar)
        ↓
      Lexer          (Character stream → Typed Token stream)
        ↓
      Parser         (Recursive Descent Pratt parser → Strongly-typed AST)
        ↓
 Semantic Analysis   (Symbol resolution, type inference & scope checking)
        ↓
     IPAR IR         (Target-independent 3-address Intermediate Representation)
        ↓
  ARM64 CodeGen      (AAPCS64 calling convention & stack frame allocation)
        ↓
 Machine Encoding    (Binary AArch64 machine instruction encoding)
        ↓
   Mach-O Object     (Mach-O 64-bit relocatable object file with symbols & relocs)
        ↓
      Linker         (System linker integration with libipar_runtime.a)
        ↓
Native Executable    (Direct CPU execution, zero interpreter overhead)
```

---

## Key Features

- **True Native Compilation**: Generates real ARM64 instructions and Mach-O executables—no interpreter, no bytecode, no Python/C runtime transpilation.
- **Expressive Syntax**: Clean syntax with typed functions, type inference, constants, loops, and conditions.
- **Independent IR**: Intermediate Representation decouples language frontend from architecture backends (ARM64, x86_64, RISC-V, WASM).
- **Rust-Style Diagnostics**: Clear, pinpoint compiler errors with ANSI colors, line gutters, caret underlines, and actionable suggestions.
- **Standalone Binaries**: Generated executables run independently without requiring the compiler at runtime.

---

## Quick Start

### 1. Build & Install the Compiler

```bash
./install.sh
```

Or using `make`:

```bash
make install
```

This installs:
- Executable: `~/.local/bin/iparc`
- Runtime Library: `~/.local/lib/libipar_runtime.a`
- Header: `~/.local/include/ipar/ipar_runtime.h`

### 2. First Program (`hello.ipar`)

```ipar
fn main() {
    print("Hello, IPAR!\n");
}
```

Compile and run:

```bash
./bin/iparc build examples/hello.ipar -o hello
./hello
```

Or compile and execute immediately in one step:

```bash
./bin/iparc run examples/hello.ipar
```

---

## CLI Commands & Flags

```bash
# Compilation & Execution
iparc build <file.ipar> [-o output]   # Compile to native binary
iparc run <file.ipar>                 # Compile and run immediately
iparc check <file.ipar>               # Syntax and semantic verification

# Inspection & Debugging
iparc emit-ir <file.ipar>             # Output target-independent IR
iparc emit-asm <file.ipar>            # Output ARM64 assembly text
iparc emit-obj <file.ipar>            # Output Mach-O object file (.o)

# Meta
iparc version                         # Display version and target
iparc help                            # Display command line help
```

---

## Documentation

- [Language Specification](docs/LANGUAGE.md)
- [Compiler Internals](docs/COMPILER.md)
- [Architecture Guide](docs/ARCHITECTURE.md)
- [Diagnostic Error Index](docs/ERRORS.md)
- [Standard Library & Runtime](docs/STANDARD_LIBRARY.md)
- [Contributing Guide](CONTRIBUTING.md)

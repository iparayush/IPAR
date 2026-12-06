---
name: ipar-programming
description: Write, compile, debug, test, and optimize native code in the IPAR systems programming language using the iparc compiler on macOS Apple Silicon (ARM64).
---

# IPAR Programming Language Agent Skill

**IPAR** is a modern, statically typed, native compiled systems programming language created by **Ayush Suresh Ipar** designed for clarity, memory safety, and direct bare-metal execution on Apple Silicon (ARM64 / macOS).

The compiler driver **`iparc`** compiles `.ipar` source code directly into native ARM64 machine instructions and Mach-O executables linked against `libipar_runtime.a` without an interpreter, bytecode VM, or transpiler.

---

## 1. Core Operating Principles

1. **Source of Truth**:
   - Compiler driver: `iparc` (installed at `~/.local/bin/iparc` or built in `bin/iparc` of the repository).
   - Architecture: Native ARM64 / Mach-O on Apple Silicon.
   - Runtime library: `libipar_runtime.a` (provides standard I/O: `print`, `println`, `input`, `ipar_exit`).
   - Repository root: `/Users/ayushipar/Desktop/PROJECT /ipar`.

2. **Strict Non-Hallucination & Grammar Rules**:
   - **Comments**: Single-line `// comment`, multi-line `/* comment */`. (Do NOT use `Note` or `#`).
   - **Entry Point**: Always `fn main() { ... }`.
   - **Functions**: `fn name(param: type) -> return_type { ... }` (return type omitted for void).
   - **Variables**: `let name = expr;` (mutable), `const NAME = expr;` (immutable).
   - **Statements**: Terminated with semicolons `;`.
   - **Blocks**: Enclosed in curly braces `{ ... }`.
   - **Conditionals**: `if cond { ... } else if cond { ... } else { ... }` (no parentheses required around condition).
   - **Loops**: `while cond { ... }` and `for var in start..end { ... }`.
   - **Unsupported in v1.0**: Do NOT hallucinate classes, interfaces, OOP methods, async/await, or try/catch.

---

## 2. CLI Tooling & Compilation Commands (`iparc`)

The compiler executable is `iparc`.

| Command | Usage | Description |
|---|---|---|
| `iparc run <file.ipar>` | Compile & Run | Compiles to a temporary executable and immediately executes it |
| `iparc build <file.ipar> [-o <out>]` | Build Binary | Compiles directly into a native standalone Mach-O executable |
| `iparc check <file.ipar>` | Syntax & Semantic Check | Verifies lexing, parsing, and type correctness without emitting binaries |
| `iparc emit-ir <file.ipar>` | Inspect IR | Emits 3-address target-independent Intermediate Representation |
| `iparc emit-asm <file.ipar>` | Inspect Assembly | Emits target ARM64 assembly instructions |
| `iparc emit-obj <file.ipar>` | Object File | Emits relocatable Mach-O `.o` object file |
| `iparc version` | Version | Prints `iparc` version and target architecture |
| `iparc help` | Help | Displays compiler usage documentation |

---

## 3. Language Syntax & Types

### 3.1 Primitive Types
- `int`: 64-bit signed two's-complement integer (`int64_t`).
- `float`: 64-bit IEEE-754 double-precision float (`double`).
- `bool`: Boolean `true` or `false`.
- `string`: Null-terminated string literal (`const char*`).
- `char`: 8-bit character literal (e.g. `'a'`, `'\n'`).
- `void`: Empty return type.

### 3.2 Functions & Control Flow
```ipar
fn add(a: int, b: int) -> int {
    return a + b;
}

fn main() {
    let x = 10;
    let y = 20;
    println(add(x, y));

    if x < y {
        println("x is less than y");
    }

    for i in 0..5 {
        print(i);
        print(" ");
    }
    println();
}
```

---

## 4. Built-in Runtime Functions

The standard runtime (`libipar_runtime.a`) provides:

| Builtin | Signature | Description |
|---|---|---|
| `print(val)` | `val: int\|float\|bool\|string\|char` | Outputs value without trailing newline |
| `println(val)` | `val: int\|float\|bool\|string\|char` | Outputs value with trailing newline |
| `println()` | *none* | Outputs an empty newline |
| `input()` | *none* -> `string` | Reads a line from stdin up to newline |
| `ipar_exit(code)` | `int` | Terminates process with status code |

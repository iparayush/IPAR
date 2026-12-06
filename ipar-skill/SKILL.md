---
name: ipar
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

### Command Options:
- `-o, --output <file>`: Specify output binary name.
- `--verbose`: Detailed pipeline timing and phase logs.
- `--debug`: Preserve intermediate assembly and object files.

---

## 3. Language Syntax & Types

### 3.1 Primitive Types
- `int`: 64-bit signed two's-complement integer (`int64_t`).
- `float`: 64-bit IEEE-754 double-precision float (`double`).
- `bool`: Boolean `true` or `false`.
- `string`: Null-terminated string literal (`const char*`).
- `char`: 8-bit character literal (e.g. `'a'`, `'\n'`).
- `void`: Empty return type.

### 3.2 Functions
Functions are declared with `fn`:
```ipar
// Function with parameters and return type
fn add(a: int, b: int) -> int {
    return a + b;
}

// Void function
fn greet(name: string) {
    print("Hello, ");
    println(name);
}

// Main entry point
fn main() {
    let sum = add(15, 25);
    println(sum);
}
```

### 3.3 Variable Declarations & Mutation
```ipar
let a = 10;                // Inferred as int
let b: int = 20;           // Explicitly typed int
let pi: float = 3.14159;   // Explicitly typed float
let active = true;         // Inferred as bool
let message = "IPAR";      // Inferred as string

a = a + 5;                 // Mutation (semicolon required)

const MAX_USERS = 500;     // Immutable constant
```

### 3.4 Operators
- **Arithmetic**: `+`, `-`, `*`, `/`, `%`
- **Assignment**: `=`
- **Comparison**: `==`, `!=`, `<`, `<=`, `>`, `>=`
- **Logical**: `&&`, `||`, `!`
- **Range**: `start..end` (used in `for` loops)

### 3.5 Control Flow

#### Conditionals (`if` / `else if` / `else`):
```ipar
fn classify(x: int) {
    if x > 0 {
        println("Positive");
    } else if x < 0 {
        println("Negative");
    } else {
        println("Zero");
    }
}
```

#### While Loops:
```ipar
let count = 0;
while count < 5 {
    print("Count: ");
    println(count);
    count = count + 1;
}
```

#### For Loops:
Range `start..end` is half-open (iterates from `start` up to `end - 1`):
```ipar
// Iterates 0, 1, 2, 3, 4
for i in 0..5 {
    print(i);
    print(" ");
}
println();

// Inclusive 1 through 10
for i in 1..11 {
    println(i);
}
```

---

## 4. Built-in Runtime Functions

The standard runtime (`libipar_runtime.a`) provides:

| Builtin | Parameter | Description |
|---|---|---|
| `print(val)` | `string`, `int`, `bool`, `float`, `char` | Outputs value without trailing newline |
| `println(val)` | `string`, `int`, `bool`, `float`, `char` | Outputs value with trailing newline |
| `println()` | *none* | Outputs an empty newline |
| `input()` | *none* -> `string` | Reads a line from stdin up to newline |
| `ipar_exit(code)` | `int` | Terminates process with status code |

---

## 5. Verified Idiomatic Examples

### Hello World:
```ipar
fn main() {
    print("Hello, World!\n");
}
```

### Arithmetic & Math:
```ipar
fn main() {
    let x = 42;
    let y = 7;

    print("Sum: ");
    println(x + y);

    print("Product: ");
    println(x * y);

    print("Quotient: ");
    println(x / y);
}
```

### Recursion (Factorial & Fibonacci):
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
    print("factorial(6) = ");
    println(factorial(6));

    print("fibonacci(8) = ");
    println(fibonacci(8));
}
```

### User Input Prompt:
```ipar
fn main() {
    print("Enter your name: ");
    let name = input();
    print("Hello, ");
    print(name);
    println("!");
}
```

---

## 6. Rust-Style Compiler Diagnostics

`iparc` emits Rust-style diagnostics with caret indicators, line gutters, and error codes:
- `E0001` - `E0999`: Lexical errors (unterminated strings, invalid tokens).
- `E1000` - `E1999`: Syntactic errors (missing semicolon, mismatched braces).
- `E2000` - `E2999`: Semantic errors (type mismatches, undeclared variables).

Example:
```text
error[E2001]: mismatched types in variable initialization
  --> main.ipar:2:18
   |
 2 |     let x: int = "hello";
   |                  ^^^^^^^ expected 'int', found 'string'
```

---

## 7. Developer & Agent Workflow Checklist

When writing or modifying IPAR programs:
1. Always include a top-level `fn main() { ... }` function.
2. Put semicolons `;` after all statement lines and variable initializations.
3. Use braces `{ ... }` for function, loop, and conditional bodies.
4. Verify code before finishing:
   ```bash
   iparc check file.ipar
   ```
5. Test execute:
   ```bash
   iparc run file.ipar
   ```
6. Build standalone binary:
   ```bash
   iparc build file.ipar -o my_binary
   ```

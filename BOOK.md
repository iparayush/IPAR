# IPAR Programming Language: From Beginner to Native Machine Code

### Learn Programming, Build Applications, and Understand How Compilers Work

**Author:** Ayush Suresh Ipar  
**Edition:** First Edition (2026)  
**Target Platform:** macOS Apple Silicon (ARM64 / AArch64)  
**Compiler:** `iparc`  

---

## Copyright Notice

Copyright © 2026 by Ayush Suresh Ipar. All rights reserved.

No part of this publication may be reproduced, distributed, or transmitted in any form or by any means, including photocopying, recording, or other electronic or mechanical methods, without the prior written permission of the author, except in the case of brief quotations embodied in critical reviews and certain other noncommercial uses permitted by copyright law.

---

## About the Author

**Ayush Suresh Ipar** is a software engineer, systems programmer, and compiler architect. Passionate about low-level computer architecture, machine code generation, and developer tooling, Ayush designed and built the IPAR programming language and its native ARM64 compiler to make low-level systems programming accessible, transparent, and enjoyable for developers worldwide.

---

## Preface

Welcome to **IPAR Programming Language: From Beginner to Native Machine Code**.

For decades, the art of building programming languages and compilers was shrouded in academic complexity. Students were often told that compilers are mystical black boxes reserved only for seasoned computer scientists with decades of experience.

This book breaks down that barrier.

IPAR was built from zero to prove that modern systems programming can be clean, accessible, and fast. By following this book, you will not only master how to write clean software in IPAR, but you will also embark on a guided expedition inside the compiler itself: from scanning raw text characters, to building abstract syntax trees, to emitting 32-bit ARM64 machine instructions and linking native Mach-O executables on Apple Silicon.

Whether you are a college student writing your first line of code, an experienced software engineer seeking to understand what really happens when code executes, or an aspiring language designer building your own language, this book was written for you.

---

## Table of Contents

### Part I: The IPAR Programming Language
- **Chapter 1:** Introduction to IPAR
- **Chapter 2:** Installing and Configuring IPAR
- **Chapter 3:** Your First IPAR Program
- **Chapter 4:** IPAR Syntax and Program Structure
- **Chapter 5:** Variables and Constants
- **Chapter 6:** Data Types and Type Inference
- **Chapter 7:** Operators and Expressions
- **Chapter 8:** Standard Input and Output
- **Chapter 9:** Conditional Statements
- **Chapter 10:** Loops and Iteration
- **Chapter 11:** Functions and Parameters
- **Chapter 12:** Scope and Variable Lifetime
- **Chapter 13:** Strings and Collections
- **Chapter 14:** Structs and User-Defined Types *(Roadmap)*
- **Chapter 15:** Error Handling and Recovery
- **Chapter 16:** Code Organization and Modules
- **Chapter 17:** Standard Library and Runtime

### Part II: Inside the Compiler: From Source to ARM64
- **Chapter 18:** How Compilers Work: The Big Picture
- **Chapter 19:** Lexical Analysis: Building the Tokenizer
- **Chapter 20:** Parsing and the Abstract Syntax Tree (AST)
- **Chapter 21:** Semantic Analysis and Symbol Tables
- **Chapter 22:** Intermediate Representation (IPAR IR)
- **Chapter 23:** ARM64 Apple Silicon Assembly Fundamentals
- **Chapter 24:** 32-Bit Machine Code Encoding
- **Chapter 25:** Mach-O Object File Format
- **Chapter 26:** Linking and Native Executable Generation
- **Chapter 27:** Debugging and Compiler Diagnostics
- **Chapter 28:** Test-Driven Compiler Verification
- **Chapter 29:** Building a Complete Project in IPAR
- **Chapter 30:** Advanced Topics and the Future Roadmap

### Appendix
- **Appendix A:** Review Question Answer Keys & Exercise Solutions
- **Appendix B:** Compiler Diagnostic Error Code Reference

# Part I: The IPAR Programming Language

---

# Chapter 1: Introduction to IPAR

When you run a script in a language like Python, an interpreter reads your file and executes instructions on your behalf while the program is running. That extra layer makes writing quick scripts pleasant, but it hides what the processor is actually doing and adds memory and startup overhead every time your code runs.

Move to the other end of the spectrum—C or C++—and the hardware is right in front of you. Your code compiles directly into machine instructions for the CPU. The catch is decades of historical baggage: preprocessor macros, header files, cryptic linker errors, and toolchains that feel intimidating when you just want to understand how programs become native executables.

**IPAR** was created to sit cleanly in the middle. It is a statically typed, ahead-of-time compiled systems language whose source files end in `.ipar`, compiled by the `iparc` compiler written in C++20 and linked against a small C static runtime (`libipar_runtime.a`). The language syntax stays clean and approachable, while the compiler remains small enough that you can read its source code and follow every step from text file to native executable.

---

## Why Build IPAR?

Most programmers spend years writing code without ever seeing how a text file turns into something macOS or Linux can launch as a standalone binary. Textbooks often make compilers sound like giant black boxes built only inside research labs.

Building IPAR started from a straightforward idea: design a real language whose syntax stays readable for beginners, yet whose compiler architecture stays transparent enough to serve as a practical tour of systems programming. Nothing in `iparc` uses a bytecode virtual machine or delegates `.ipar` parsing to Python or GCC. Instead, the compiler itself scans characters, builds syntax trees, checks types, lowers code into an intermediate form, and hands standard target representations to host `clang` to produce real native executables.

Whether your goal is to write fast command-line programs in IPAR or to understand how compilers actually work from the inside out, every feature in the language connects directly to real compiler code you can inspect.

---

## Interpreted, Bytecode, and Native Compilation

To see where IPAR fits, compare the three main ways programming languages turn source text into running software.

In an **interpreted language**, a separate program (the interpreter) stays loaded in memory and evaluates your statements one by one while the program executes. In a **bytecode or JIT virtual machine** language, a compiler first translates your code into instructions for an imaginary CPU, and a runtime VM interprets or compiles those instructions on the fly.

In a **natively compiled language** like IPAR, compilation happens ahead of time before a user ever runs the binary:

```text
Source (*.ipar) ─► Lexer ─► Parser (AST) ─► Semantic Analyzer ─► IPAR IR
                                                                    │
               ┌────────────────────────────────────────────────────┴──────────────────────┐
               ▼                                                                           ▼
    LLVM IR Backend (Default)                                                  ARM64 Backend (Experimental)
    Emits .ll for macOS & Linux                                                Integer-only AArch64 .s
               └──────────────────────────► clang + libipar_runtime.a ◄────────────────────┘
                                                        │
                                                        ▼
                                            Native Executable (Mach-O / ELF)
```

It helps to be accurate about how `iparc` produces that executable in `v0.1.0-alpha`:

1. **Default LLVM backend (`--backend llvm`):** `iparc` lowers IPAR Intermediate Representation (IR) into host-triple **LLVM IR** (`.ll`), then invokes host `clang` to optimize, generate object code, and link statically with `libipar_runtime.a`. LLVM handles register allocation, target code generation, and optimization across both macOS Apple Silicon and Linux.
2. **Experimental ARM64 backend (`--backend arm64`):** `iparc` also contains a direct Apple Silicon **AArch64** assembly emitter (`.s`) for learning and integer-only programs up to eight function arguments, assembled and linked through `clang`. Early direct binary prototypes (`MachOEmitter` and `ARM64Encoder`) are preserved under `experimental/` for reference rather than used in normal builds.

Because `iparc` emits standard LLVM IR or assembly and lets `clang` drive object emission and system linking, every `.ipar` binary is a real native executable that runs directly on your CPU—without shipping an interpreter alongside it.

---

## Why Apple Silicon (ARM64) Is the Primary Target

Apple Silicon Macs (M-series chips) run on the **ARM64 (AArch64)** architecture, a modern **RISC** (Reduced Instruction Set Computer) design. Unlike older x86-64 processors with variable-length instructions ranging from 1 to 15 bytes and centuries of backward-compatibility rules, ARM64 uses clean, consistent conventions:

- Every machine instruction is fixed at 32 bits (4 bytes) wide.
- Functions have 31 general-purpose 64-bit registers (`X0` through `X30`) following a clean calling convention (AAPCS64).
- Memory loads and stores are explicit, keeping arithmetic instructions simple and predictable.

That clean hardware design makes Apple Silicon an ideal workstation for studying assembly and native code generation firsthand. At the same time, defaulting to LLVM IR means your `.ipar` programs are not trapped on a single CPU—they compile cleanly on Linux x86_64 as well.

---

## Your First Look at IPAR Code

Here is a complete IPAR program that prints a greeting to the terminal:

```ipar
fn main() {
    Show("Hello, World!");
}
```

Even in three lines, you can already see several core rules of the language:

- Line 1 declares the `main` function using the `fn` keyword. Standalone IPAR executables always start running at `fn main()`. If `main` takes no parameters and returns nothing, no `-> Type` annotation is required.
- Line 2 calls the built-in `Show` function with the string literal `"Hello, World!"`, ending the statement with a semicolon `;`. (`Show` prints any value followed by a newline, just like `println`.)
- Line 3 closes the function body with `}`. IPAR groups code blocks with curly braces, not indentation.

If you save this file as `hello.ipar` and run it with `iparc`, here is what happens:

```bash
iparc run hello.ipar
```

Expected output:

```text
Hello, World!
```

Behind that single terminal line, `iparc` ran its entire pipeline. Using `iparc emit-ir hello.ipar`, you can actually watch how the compiler represents your program before LLVM ever touches it:

```text
l_.str.0 = string "Hello, World!"

function @main() -> void {
entry:
    call void @println_string(l_.str.0)
    ret void
}
```

And with `iparc emit-llvm hello.ipar`, you see the generated LLVM IR that `clang` compiles and links against `libipar_runtime.a`:

```llvm
define i32 @main() {
entry:
    call void @println_string(ptr @.l_.str.0)
    ret i32 0
}
```

From three lines of readable code, `iparc` produces a standalone executable that enters at `main`, prints `"Hello, World!"` via the runtime library, and exits cleanly with status `0`.

---

## What Works Today vs. What Comes Later

Software engineering works best when documentation tells the truth about what is finished and what is still under construction. At `v0.1.0-alpha`, IPAR implements functions, local and global `let`/`const` bindings with type inference, `if`/`else`, `while` and half-open `for .. in` loops, `break`/`continue`, dynamic (`[T]`) and fixed (`[T; N]`) arrays, `struct` composite types, heap strings, multi-file `import` statements, `panic`/`assert`, basic file I/O, `stdlib/` helper modules, an interactive REPL (`iparc repl`), and a source formatter (`iparc fmt`) via the default LLVM backend.

At the same time, `--backend arm64` remains experimental and integer-only (rejecting `float` values and calls with more than eight arguments cleanly), while features such as tagged `enum`s, `match` expressions, algebraic `Result<T, E>` types, a package manager (`ipm`), and a Language Server Protocol (LSP) integration remain planned for later releases.

---

## Common Beginner Mistakes

Forgetting braces or semicolons is the quickest way to trip the parser when coming from Python. Every block requires `{ ... }`, and simple statements end with `;`. Leaving out `fn main()` will also prevent building a standalone executable, because IPAR requires an explicit program entry point rather than running loose top-level statements on startup. Finally, remember that `iparc` relies on host `clang` for assembling and linking—if `clang` is missing, `iparc doctor` will flag it right away.

---

## Try This Yourself

1. Open your terminal and run `uname -m` to confirm your processor architecture (`arm64` on Apple Silicon Macs, or `x86_64` on Intel/Linux PCs).
2. In the IPAR repository, run `./bin/iparc emit-ir examples/hello.ipar` and compare its output with `./bin/iparc emit-llvm examples/hello.ipar`. Notice how the high-level `print("Hello, IPAR!");` call turns into a static string constant and a runtime function call in both stages.

---

# Chapter 2: Installing and Configuring IPAR

### Learning Objectives
By the end of this chapter, you will:
- Verify system prerequisites on macOS Apple Silicon.
- Build the `iparc` compiler and standard runtime library from source.
- Install `iparc` to your personal binary path (`~/.local/bin`).
- Configure your shell profile (`~/.zshrc`) to run `iparc` from any directory.
- Verify your installation using compiler diagnostic commands.

---

### 2.1 System Prerequisites

Before installing IPAR, ensure you have the Apple Command Line Tools installed. Open Terminal and run:

```bash
clang++ --version
make --version
uname -m
```

If `clang++` is missing, macOS will prompt you to install it, or you can run:

```bash
xcode-select --install
```

---

### 2.2 Installing IPAR

From the IPAR repository directory:

```bash
cd "/Users/ayushipar/Desktop/PROJECT /ipar"
./install.sh
```

The script will:
1. Clean previous build artifacts (`clean.sh`).
2. Compile the static runtime library (`runtime/libipar_runtime.a`).
3. Compile all C++20 compiler modules into `bin/iparc`.
4. Copy `iparc` to `/Users/ayushipar/.local/bin/iparc`.
5. Copy the runtime library to `/Users/ayushipar/.local/lib/libipar_runtime.a`.

---

### 2.3 Configuring Your Shell PATH

To use the `iparc` command anywhere, ensure `~/.local/bin` is in your `PATH`. Open `~/.zshrc` in an editor:

```bash
nano ~/.zshrc
```

Add this line if it is not already present:
```bash
export PATH="$HOME/.local/bin:$PATH"
```

Save (`Ctrl+O`, `Enter`) and exit (`Ctrl+X`), then reload your shell:
```bash
source ~/.zshrc
```

---

### 2.4 Verifying the Installation

Test that `iparc` is globally accessible:

```bash
which iparc
iparc version
```

Expected output:
```text
/Users/ayushipar/.local/bin/iparc
iparc version 0.1.0-alpha (arm64-apple-darwin)
IPAR Native Systems Programming Language Compiler (LLVM + Native ARM64)
```

---

### 2.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `zsh: command not found: iparc` | `~/.local/bin` is not in your current shell's PATH. | Run `export PATH="$HOME/.local/bin:$PATH"` or add it to `~/.zshrc`. |
| `Linker error: cannot find libipar_runtime.a` | The runtime library is not in standard paths. | Set `export IPAR_RUNTIME="$HOME/.local/lib/libipar_runtime.a"`. |

---

### Practical Exercises
1. Run `iparc help` in your terminal and read through every available command option.
2. Run `which iparc` to verify the exact absolute path where the compiler binary is installed.

---

### Chapter Summary
- IPAR requires Apple Clang with C++20 support and macOS on ARM64.
- Running `./install.sh` builds and installs `iparc` and `libipar_runtime.a`.
- Adding `~/.local/bin` to your `PATH` allows you to compile programs from any folder.

---

### Review Questions
1. Where is the `iparc` binary installed by default?
2. What role does `libipar_runtime.a` play during the compilation process?
3. How do you check which version of the IPAR compiler is installed?
4. What command reloads your `~/.zshrc` configuration in the terminal?
5. What environment variable can override the runtime library path?

---

# Chapter 3: Your First IPAR Program

### Learning Objectives
By the end of this chapter, you will:
- Write, save, and compile your first IPAR source file.
- Understand the two ways to execute IPAR programs: `iparc run` and `iparc build`.
- Inspect the generated native Mach-O binary using macOS system utilities.
- Prove that your executable runs without requiring the compiler at runtime.

---

### 3.1 Writing `hello.ipar`

Open your favorite text editor or terminal and create a file called `hello.ipar`:

```ipar
fn main() {
    print("Hello, IPAR!\n");
}
```

Let's dissect this line by line:
- `fn`: The keyword used to declare a function.
- `main()`: The special name for the program entry point. The empty parentheses `()` mean it accepts no parameters.
- `{ ... }`: The block containing the code statements.
- `print(...)`: A built-in standard library function that prints text to the screen.
- `"\n"`: The newline escape sequence that moves the cursor to the next line.
- `;`: Semicolon terminating the statement.

---

### 3.2 Compiling and Running in One Step

For rapid development and testing, use the `run` command:

```bash
iparc run hello.ipar
```

**Output:**
```text
Hello, IPAR!
```

Under the hood, `iparc run` compiles your code into a temporary native binary in `/tmp`, executes it, and displays the output.

---

### 3.3 Building a Standalone Native Executable

To produce a permanent standalone executable that you can distribute to any Apple Silicon Mac:

```bash
iparc build hello.ipar -o hello
```

Then run your binary directly:

```bash
./hello
```

**Output:**
```text
Hello, IPAR!
```

---

### 3.4 Proving It Is a Real Machine Code Binary

Let's inspect the resulting file using macOS's `file` command:

```bash
file hello
```

**Output:**
```text
hello: Mach-O 64-bit executable arm64
```

This proves that `hello` is not a script or bytecode archive—it is a genuine 64-bit Mach-O executable containing ARM64 machine instructions. You can even copy `hello` to another Apple Silicon Mac that does not have IPAR installed, and it will run instantly!

---

### 3.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error: Could not open input file: hello.ipar` | You ran the command from a directory where `hello.ipar` does not exist. | Check your current directory with `pwd`, or provide the full path to `hello.ipar`. |
| `error[E1001]: Expected ';' after statement` | Forgot the trailing semicolon on `print(...)`. | Add `;` at the end of the line. |

---

### Practical Exercises
1. Modify `hello.ipar` so it prints your own name on the first line and your favorite hobby on the second line.
2. Build the modified program using `iparc build hello.ipar -o my_intro`, run `./my_intro`, and check its size using `ls -lh my_intro`.

---

### Chapter Summary
- IPAR files use the `.ipar` extension.
- `iparc run <file>` compiles and executes code immediately.
- `iparc build <file> -o <binary>` builds a standalone native Mach-O executable.
- Built binaries are independent and run without needing the IPAR compiler.

---

### Review Questions
1. What keyword declares a function in IPAR?
2. What does `\n` inside a string literal do?
3. What is the difference between `iparc run` and `iparc build`?
4. What output does `file <binary>` give when inspecting an IPAR-generated executable on macOS?
5. Does the generated `hello` executable require Python or Node.js to run?

---

# Chapter 4: IPAR Syntax and Program Structure

### Learning Objectives
By the end of this chapter, you will:
- Understand IPAR's lexical layout, punctuation, and statement terminators.
- Learn how comments work in IPAR (both single-line and multi-line).
- Understand how blocks and nested scopes are structured.
- Learn about identifiers, naming conventions, and reserved keywords.

---

### 4.1 Program Anatomy

An IPAR program is composed of top-level declarations:
1. **Functions (`fn`)**: Reusable blocks of logic.
2. **Global Variables (`let`, `const`)**: Variables accessible across the program.

Execution always begins at `fn main()`.

```ipar
// Global constant
const APP_VERSION = 1;

// Helper function
fn greet() {
    println("Welcome to the system!");
}

// Program entry point
fn main() {
    greet();
}
```

---

### 4.2 Semicolons and Statement Termination

In IPAR, statements that declare variables, return values, or execute expressions must end with a semicolon `;`:

```ipar
let age = 22;      // Required
print(age);        // Required
return;            // Required
```

Blocks enclosed in braces `{ ... }` (such as function bodies, `if` statements, and loops) do not require a trailing semicolon after the closing brace `}`.

---

### 4.3 Comments

Comments are notes written for humans that the compiler ignores completely during lexical analysis:

```ipar
// This is a single-line comment. Everything after // on this line is ignored.

/*
   This is a multi-line block comment.
   It can span across multiple lines.
   The compiler skips everything until the closing delimiter.
*/
```

---

### 4.4 Identifiers and Naming Conventions

Identifiers are names given to variables, constants, functions, and parameters.
- Must begin with an ASCII letter (`a-z`, `A-Z`) or an underscore `_`.
- Subsequent characters can include digits (`0-9`) and underscores.
- **Conventions:**
  - Functions and variables use `snake_case` (e.g. `user_count`, `calculate_total`).
  - Constants typically use `SCREAMING_SNAKE_CASE` (e.g. `MAX_SIZE`, `PI`).

Reserved keywords (`fn`, `let`, `const`, `if`, `else`, `while`, `for`, `in`, `return`, `true`, `false`, `int`, `float`, `bool`, `string`, `char`, `void`) cannot be used as identifier names.

---

### 4.5 Common Errors & Solutions

| Error Code | Error Message | Cause & Solution |
| :--- | :--- | :--- |
| `E0001` | `Unterminated block comment` | You opened a `/*` comment but forgot to close it with `*/`. |
| `E1005` | `Unexpected token at top level` | You placed raw executable statements outside of a function. Wrap them inside `fn main() { ... }`. |

---

### Practical Exercises
1. Write a valid IPAR program containing both single-line and multi-line comments explaining what each section does.
2. Test what happens if you forget to close a block comment `/*` and run `iparc check`. Observe the compiler's diagnostic report.

---

### Chapter Summary
- IPAR statements end with semicolons `;`.
- Blocks are enclosed in braces `{}`.
- Single-line comments use `//`; block comments use `/* ... */`.
- Code execution starts in `fn main()`.

---

### Review Questions
1. Which symbol begins a single-line comment in IPAR?
2. Which symbols enclose a multi-line block comment?
3. Can an identifier start with a number (e.g. `1st_player`)?
4. Do closing braces `}` on function definitions require a semicolon?
5. What compiler error code is generated when a block comment is left open?

---

# Chapter 5: Variables and Constants

### Learning Objectives
By the end of this chapter, you will:
- Understand the difference between mutable variables (`let`) and immutable constants (`const`).
- Learn how to declare and initialize variables.
- Master variable reassignment rules.
- Understand how the compiler detects reassignment to constants at compile time.

---

### 5.1 Declaring Variables with `let`

In IPAR, variables are declared using the `let` keyword:

```ipar
let age = 20;
let name = "Ayush";
let active = true;
```

Variables declared with `let` are mutable, meaning their value can be updated later in the program using the assignment operator `=`:

```ipar
fn main() {
    let score = 50;
    println(score);

    score = 75; // Reassignment
    println(score);
}
```

**Output:**
```text
50
75
```

---

### 5.2 Declaring Constants with `const`

Constants are immutable values declared with the `const` keyword. Once initialized, a constant can never be changed:

```ipar
const MAX_USERS = 100;
const PI = 3.14159;
```

Constants must always have an initializer value at the point of declaration.

---

### 5.3 Immutability Enforcement at Compile Time

If you attempt to reassign a constant, the IPAR semantic analyzer will immediately reject your program before any machine code is generated:

```ipar
fn main() {
    const TAX_RATE = 15;
    TAX_RATE = 20; // ERROR!
}
```

When you check or compile this file:

```bash
iparc check bad_const.ipar
```

The compiler reports:
```text
error[E2010]: Cannot reassign to constant 'TAX_RATE'
  --> bad_const.ipar:3:5
   |
 3 |     TAX_RATE = 20;
   |     ^^^^^^^^
   = help: variable was declared as 'const'
```

---

### 5.4 Common Errors & Solutions

| Error Code | Error Message | Cause & Solution |
| :--- | :--- | :--- |
| `E0012` | `undefined variable 'x'` | You tried to read or assign to `x` before declaring it with `let x = ...`. |
| `E1003` | `Constant 'C' must have an initializer` | Declared `const C;` without `= <value>;`. |
| `E2010` | `Cannot reassign to constant` | You assigned a value to a constant. Change `const` to `let` if mutability is required. |

---

### Practical Exercises
1. Write a program that declares a variable `let balance = 1000;`, simulates two bank deposits by reassigning `balance = balance + 250;`, and prints the final balance.
2. Declare a constant `const DAYS_IN_WEEK = 7;`. Verify that printing it works, and confirm that attempting to change it produces error `E2010`.

---

### Chapter Summary
- `let` declares mutable variables whose values can be modified.
- `const` declares immutable values that cannot be reassigned after declaration.
- Reassignment to constants is caught and prevented at compile time with error `E2010`.
- All variables must be declared before they are referenced (`E0012`).

---

### Review Questions
1. What keyword is used to declare a mutable variable in IPAR?
2. What keyword is used to declare an immutable constant?
3. What happens if you try to reassign a constant in an IPAR program?
4. What error code is triggered when referencing an undeclared variable?
5. Must a `const` declaration always include an initial value?

# Chapter 6: Data Types and Type Inference

### Learning Objectives
By the end of this chapter, you will:
- Understand the primitive data types supported natively by the IPAR compiler (`int`, `float`, `bool`, `string`, `char`, `void`).
- Learn how IPAR represents each data type at the hardware and memory level (registers vs. heap memory).
- Understand IPAR's type inference system and how `let` infers types from literal initializers.
- Master explicit type annotations (`let x: int = 42;`).
- Avoid common static type errors during compilation.

---

### 6.1 Overview of Primitive Types in IPAR

In IPAR, every variable, constant, expression, and function return value has a statically determined type at compile time.

| Type Name | Bit Width | Memory / Register Representation | Example Literals |
| :--- | :--- | :--- | :--- |
| `int` | 64-bit signed | Two's complement integer in 64-bit general-purpose register (`X0`–`X30`) | `0`, `42`, `-100`, `999999` |
| `float` | 64-bit IEEE 754 | Double-precision floating-point in 64-bit SIMD/FP register (`D0`–`D31`) | `3.14159`, `0.0`, `-2.718` |
| `bool` | 8-bit / 64-bit | `1` for `true`, `0` for `false` (evaluated in general-purpose registers) | `true`, `false` |
| `char` | 8-bit (ASCII/byte) | Unsigned 8-bit byte integer literal | `'A'`, `'z'`, `'0'`, `'\n'` |
| `string` | Pointer (64-bit) | Null-terminated UTF-8 byte buffer located in `.cstring` or heap allocated | `"Hello, World!"`, `""` |
| `void` | 0-bit | Unit / Absence of value; only valid as a function return type | Used implicitly or explicitly on `fn` |

---

### 6.2 The `int` Type

The `int` type represents a 64-bit signed integer. It can store values from $-2^{63}$ up to $2^{63} - 1$ (approximately $-9.22 \times 10^{18}$ to $9.22 \times 10^{18}$).

```ipar
fn main() {
    let positive: int = 1000;
    let negative: int = -42;
    let zero = 0; // Type inferred as int
    println("Numbers:", positive, negative, zero);
}
```

At the machine level, IPAR emits 64-bit AArch64 arithmetic instructions (`ADD`, `SUB`, `MUL`, `SDIV`) operating on 64-bit `X` registers.

---

### 6.3 The `float` Type

The `float` type represents a double-precision (64-bit) IEEE 754 floating-point number.

```ipar
fn main() {
    let pi: float = 3.14159;
    let gravity = 9.81; // Inferred as float
    println("Pi is:", pi);
    println("Gravity is:", gravity);
}
```

---

### 6.4 The `bool` Type

The `bool` type has only two valid values: `true` and `false`. Booleans are fundamental for controlling program flow in `if` statements and `while` loops.

```ipar
fn main() {
    let is_active: bool = true;
    let is_admin = false; // Inferred as bool
    if is_active {
        println("User is active.");
    }
}
```

---

### 6.5 The `char` Type

A `char` represents a single ASCII character, enclosed in single quotes `'a'`.

```ipar
fn main() {
    let grade: char = 'A';
    let newline = '\n';
    println("Grade:", grade);
}
```

---

### 6.6 The `string` Type

A `string` represents a sequence of human-readable characters enclosed in double quotes `"..."`.

```ipar
fn main() {
    let message: string = "IPAR Native Machine Code";
    let greeting = "Hello, Developer!";
    println(message);
    println(greeting);
}
```

In the compiled binary, string literals are stored inside the `__TEXT,__cstring` section of the Mach-O file. When passed to functions or `println`, the pointer to this memory address is loaded into register `X0`.

---

### 6.7 Type Inference vs. Explicit Annotation

IPAR gives you the choice between conciseness and explicit documentation:

```ipar
// Explicit typing
let age: int = 25;
let score: float = 98.5;
let valid: bool = true;

// Type inference (compiler inspects the RHS expression)
let inferred_age = 25;       // Inferred as int
let inferred_score = 98.5;   // Inferred as float
let inferred_valid = true;   // Inferred as bool
let inferred_str = "Ayush";  // Inferred as string
```

> [!NOTE]
> Once a variable is declared with an inferred type, its type is permanently fixed! IPAR is strictly statically typed. You cannot reassign an `int` variable to a `string`.

---

### 6.8 Complete Code Example

Save this program as `types_demo.ipar`:

```ipar
fn main() {
    let product_id: int = 404;
    let price: float = 19.99;
    let in_stock: bool = true;
    let category: char = 'E';
    let product_name: string = "Wireless Mouse";

    println("Product Name:", product_name);
    println("Product ID:  ", product_id);
    println("Price:       ", price);
    println("Category:    ", category);
    println("In Stock:    ", in_stock);
}
```

#### Compilation & Execution
```bash
iparc run types_demo.ipar
```

#### Expected Output
```text
Product Name: Wireless Mouse
Product ID:   404
Price:        19.99
Category:     E
In Stock:     true
```

---

### 6.9 Step-by-Step Execution
1. The compiler lexer tokenizes type keywords (`int`, `float`, `bool`, etc.).
2. The semantic analyzer registers each variable into the symbol table with its exact type.
3. The IR generator creates typed virtual registers (`%v0: int`, `%v1: float`).
4. The ARM64 backend maps integers to general registers (`X0`–`X7`) and floats to floating-point registers (`D0`–`D7`).
5. The program prints the values through the runtime printing routines.

---

### 6.10 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E2014]: Type mismatch: variable 'x' declared as 'int' cannot be assigned 'string'` | Attempting to assign an incompatible type. | Ensure values assigned to variables match their declared type. |
| `error [E2001]: Unknown type identifier 'integer'` | Typo in primitive type keyword. | Use `int` instead of `integer`. |
| `error [E1003]: Expected expression after '='` | Declaration without initial value when required. | Provide an initial value: `let x: int = 0;`. |

---

### Practical Exercises
1. Declare a variable for your age (`int`), height in meters (`float`), and first letter of your name (`char`). Print them in a single formatted block.
2. Intentionally try assigning a string `"hello"` to an `int` variable. Run `iparc check` and study the exact error code emitted.
3. Write a program calculating body mass index (BMI) using `float` variables: `weight / (height * height)`.

---

### Chapter Summary
- IPAR primitives include `int` (64-bit), `float` (64-bit IEEE 754), `bool` (8-bit), `char` (8-bit ASCII), `string` (pointer to UTF-8 buffer), and `void`.
- IPAR supports both explicit type annotations and automatic type inference.
- All types are verified at compile time; runtime type confusion is impossible.

---

### Review Questions
1. How many bits are used by the IPAR `int` data type?
2. What register bank does the ARM64 CPU use for `float` numbers?
3. Can a variable inferred as `bool` later store an `int`? Why or why not?
4. Where are string literal bytes stored in the compiled Mach-O binary?
5. What is the type of a function that does not return any value?

---

# Chapter 7: Operators and Expressions

### Learning Objectives
By the end of this chapter, you will:
- Master IPAR's arithmetic, comparison, logical, and range operators.
- Understand operator precedence and associativity rules in the parser.
- Know how expressions are converted into ARM64 machine instructions.
- Learn to evaluate complex mathematical expressions safely.

---

### 7.1 Arithmetic Operators

IPAR provides five standard arithmetic operators for integer and floating-point computations:

| Operator | Name | Example | ARM64 Instruction |
| :--- | :--- | :--- | :--- |
| `+` | Addition | `a + b` | `add x0, x1, x2` |
| `-` | Subtraction | `a - b` | `sub x0, x1, x2` |
| `*` | Multiplication | `a * b` | `mul x0, x1, x2` |
| `/` | Division | `a / b` | `sdiv x0, x1, x2` |
| `%` | Modulo (Remainder) | `a % b` | `sdiv` + `msub` sequence |

```ipar
fn main() {
    let a = 20;
    let b = 6;

    println("Sum:        ", a + b); // 26
    println("Difference: ", a - b); // 14
    println("Product:    ", a * b); // 120
    println("Quotient:   ", a / b); // 3 (integer division)
    println("Remainder:  ", a % b); // 2
}
```

---

### 7.2 Comparison Operators

Comparison operators compare two values of compatible types and produce a `bool` result (`true` or `false`).

| Operator | Meaning | Example | True Condition |
| :--- | :--- | :--- | :--- |
| `==` | Equal to | `a == b` | `a` is identical to `b` |
| `!=` | Not equal to | `a != b` | `a` is different from `b` |
| `<` | Less than | `a < b` | `a` is strictly smaller than `b` |
| `<=` | Less than or equal to | `a <= b` | `a` is smaller or equal |
| `>` | Greater than | `a > b` | `a` is strictly larger than `b` |
| `>=` | Greater than or equal to | `a >= b` | `a` is larger or equal |

```ipar
fn main() {
    let score = 85;
    println("Passing?  ", score >= 50);
    println("Perfect?  ", score == 100);
    println("Not zero? ", score != 0);
}
```

At the machine level, comparison generates a `cmp` instruction followed by a conditional set (`cset`) instruction on ARM64.

---

### 7.3 Logical Operators

Logical operators operate on `bool` operands:

| Operator | Name | Logic |
| :--- | :--- | :--- |
| `&&` | Logical AND | Returns `true` only if both operands are `true` |
| `\|\|` | Logical OR | Returns `true` if at least one operand is `true` |
| `!` | Logical NOT | Inverts the boolean value (`!true` becomes `false`) |

```ipar
fn main() {
    let has_license = true;
    let has_helmet = false;

    let can_ride = has_license && has_helmet;
    let warning = !has_helmet;

    println("Allowed to ride:", can_ride);
    println("Warning needed: ", warning);
}
```

---

### 7.4 The Range Operator `..`

The half-open range operator `..` creates a sequence from a starting number up to (but excluding) an ending number: `start..end`.

This is primarily used in `for` loops:

```ipar
fn main() {
    // Iterates 0, 1, 2, 3, 4
    for i in 0..5 {
        print(i, " ");
    }
    println();
}
```

---

### 7.5 Operator Precedence Table

When an expression contains multiple operators, the IPAR parser evaluates them based on strict precedence levels:

| Level | Operators | Description | Associativity |
| :--- | :--- | :--- | :--- |
| 1 (Highest) | `()`, `[]`, `.`, function calls, postfix `++`/`--` | Grouping, indexing, member access, invocation | Left to right |
| 2 | `!`, unary `-`, prefix `++`/`--` | Logical NOT, negation, increment/decrement | Right to left |
| 3 | `*`, `/`, `%` | Multiplicative | Left to right |
| 4 | `+`, `-` | Additive (and string concatenation for `+`) | Left to right |
| 5 | `..` | Range creation | Non-associative |
| 6 | `<`, `<=`, `>`, `>=` | Relational comparison | Left to right |
| 7 | `==`, `!=` | Equality | Left to right |
| 8 | `&&` | Logical AND (short-circuiting) | Left to right |
| 9 | `\|\|` | Logical OR (short-circuiting) | Left to right |
| 10 (Lowest) | `=`, `+=`, `-=`, `*=`, `/=`, `%=` | Assignment and compound assignment | Right to left |

Always use parentheses `()` when you wish to clarify or override evaluation order:

```ipar
let result = (10 + 5) * 2; // 30, not 20
```

---

### 7.6 Complete Code Example: Calculator Expressions

```ipar
fn main() {
    let x = 12;
    let y = 5;

    let arithmetic_result = (x * 2) + (y * 3) - 4;
    let comparison_result = (x > 10) && (y < 10);

    println("Arithmetic Result: ", arithmetic_result);
    println("Comparison Result: ", comparison_result);
}
```

#### Compilation & Execution
```bash
iparc run calc_expr.ipar
```

#### Expected Output
```text
Arithmetic Result: 35
Comparison Result: true
```

---

### 7.7 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E0013]: Type mismatch in '+' binary operator` | Trying to add two incompatible types (e.g. `int` and `string`). | Both operands of arithmetic operators must be the same numeric type. |
| `error [E1005]: Unexpected token '='` | Using assignment `=` instead of equality `==` in a condition. | Use `==` for comparison: `if a == 5 { ... }`. |

---

### Practical Exercises
1. Write a program that converts Fahrenheit to Celsius using the formula `(f - 32) * 5 / 9`.
2. Compute the compound interest formula expression in IPAR using variables.
3. Test the remainder operator `%` with negative numbers and examine the output.

---

### Chapter Summary
- Arithmetic operators include `+`, `-`, `*`, `/`, and `%`.
- Comparison operators produce boolean values (`==`, `!=`, `<`, `<=`, `>`, `>=`).
- Logical operators compose conditions (`&&`, `||`, `!`).
- The parser evaluates expressions based on standard precedence hierarchy, which can be modified using parentheses `()`.

---

### Review Questions
1. What does the expression `17 % 5` evaluate to in IPAR?
2. What is the difference between `=` and `==`?
3. In the expression `3 + 4 * 2`, which operation executes first?
4. What instruction does ARM64 use to implement 64-bit integer division?
5. Does the range `1..5` include the number 5?

---

# Chapter 8: Input and Output

### Learning Objectives
By the end of this chapter, you will:
- Master IPAR’s standard output built-ins: `print()` and `println()`.
- Read dynamic user input from standard input using `input()`.
- Understand how IPAR interfaces with POSIX system calls (`write`, `read`) through `libipar_runtime.a`.
- Build interactive terminal applications.

---

### 8.1 Standard Output: `print` vs. `println`

IPAR offers two standard functions for printing information to standard output (file descriptor 1):

1. **`print(...)`**: Prints one or more arguments separated by spaces, without appending a trailing newline.
2. **`println(...)`**: Prints one or more arguments separated by spaces, and appends an end-of-line newline character (`\n`). Calling `println()` with no arguments prints a blank newline.

```ipar
fn main() {
    print("Loading");
    print(".");
    print(".");
    print(".\n");

    println("Done!");
    println(); // Empty line
    println("Next task ready.");
}
```

#### Output
```text
Loading...
Done!

Next task ready.
```

---

### 8.2 Printing Multiple Values and Mixed Types

Both `print` and `println` accept variadic arguments of mixed primitive types (`int`, `float`, `bool`, `string`, `char`):

```ipar
fn main() {
    let name = "Ayush";
    let score = 98;
    let average = 95.4;
    let passed = true;

    println("Student:", name, "Score:", score, "Avg:", average, "Status:", passed);
}
```

The IPAR runtime inspects the passed types and formats each argument seamlessly into human-readable text.

---

### 8.3 Reading User Input: `input()`

Interactive software requires user input. IPAR provides the built-in function `input()`, which pauses execution, reads a line of text from standard input (stdin) until the user presses Enter, strips the newline character, and returns the result as a `string`:

```ipar
fn main() {
    print("Enter your name: ");
    let name = input();
    println("Hello,", name, "! Welcome to the IPAR language.");
}
```

#### Interactive Terminal Session
```bash
$ iparc run hello_name.ipar
Enter your name: Ayush
Hello, Ayush ! Welcome to the IPAR language.
```

---

### 8.4 Under the Hood: The Runtime System Call Layer

How does `println` actually put characters on your terminal screen?
In native machine code, a program cannot draw pixels or control terminal emulators directly. It must ask the operating system kernel for assistance.

In macOS ARM64:
1. The IPAR compiler links against `libipar_runtime.a`.
2. `libipar_runtime.a` invokes the C standard library or invokes POSIX system call `write(1, buffer, len)`.
3. At the assembly level, arguments are placed in `X0` (fd = 1), `X1` (buffer pointer), and `X2` (length), followed by the `svc #0x80` kernel trap or branch to `_write`.
4. The macOS Darwin kernel streams the bytes to your terminal window.

```text
[IPAR Code: println("Hi")]
          │
          ▼
[ARM64: bl _ipar_println_str]
          │
          ▼
[libipar_runtime.a: printf / write(1, ...)]
          │
          ▼
[macOS Darwin Kernel Syscall]
          │
          ▼
[Terminal Output: "Hi\n"]
```

---

### 8.5 Complete Interactive Application: Greeter

```ipar
fn main() {
    println("=================================");
    println("   IPAR GREETING ASSISTANT       ");
    println("=================================");
    
    print("Please enter your first name: ");
    let first = input();
    
    print("Please enter your city: ");
    let city = input();

    println();
    println("Nice to meet you,", first, "from", city, "!");
}
```

---

### 8.6 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E0012]: Undefined function 'printline'` | Typo in standard library function name. | The built-in name is `println`, not `printline` or `printf`. |
| Program hangs unexpectedly | `input()` is waiting for user keystrokes in terminal. | Type text and press the Enter key. |

---

### Practical Exercises
1. Create a program that prompts for the user’s favorite language, captures it with `input()`, and prints an encouraging message.
2. Build a terminal banner using multiple calls to `print` and `println`.
3. Explore what happens if you pass no arguments to `print()` vs `println()`.

---

### Chapter Summary
- `print(...)` outputs data without a newline.
- `println(...)` outputs data with an automatic newline, and accepts variable numbers and types of arguments.
- `input()` halts execution, reads a line from stdin, and returns a `string`.
- Terminal I/O is routed through `libipar_runtime.a` into POSIX kernel services.

---

### Review Questions
1. What is the fundamental difference between `print()` and `println()`?
2. What return type does the `input()` function produce?
3. Which operating system file descriptor corresponds to standard output?
4. Can `println()` print an `int` and a `string` in the same call?
5. What static library provides the runtime implementation of `println` in IPAR?

---

# Chapter 9: Conditional Statements

### Learning Objectives
By the end of this chapter, you will:
- Master branching logic using `if`, `else if`, and `else`.
- Understand how boolean conditions dictate program paths.
- Learn how the compiler translates conditional blocks into ARM64 branch instructions (`B`, `B.EQ`, `B.NE`, `B.GT`).
- Write robust decision-making algorithms.

---

### 9.1 The `if` Statement

Computers make decisions by checking conditions. The fundamental conditional construct in IPAR is the `if` statement:

```ipar
fn main() {
    let temperature = 32;
    if temperature > 30 {
        println("It is a hot day!");
    }
}
```

**Syntax Rules:**
- The condition following `if` must evaluate to a `bool`.
- Parentheses around the condition are optional (`if x > 5` or `if (x > 5)`).
- The body of the condition **must** be enclosed in curly braces `{ ... }`.

---

### 9.2 The `else` Clause

When a condition is false, you can provide an alternative execution path using `else`:

```ipar
fn main() {
    let score = 45;
    if score >= 50 {
        println("Status: Passed");
    } else {
        println("Status: Failed");
    }
}
```

---

### 9.3 Multi-Way Branching: `else if`

When you have more than two mutually exclusive conditions, chain them using `else if`:

```ipar
fn main() {
    let score = 88;

    if score >= 90 {
        println("Grade: A");
    } else if score >= 80 {
        println("Grade: B");
    } else if score >= 70 {
        println("Grade: C");
    } else if score >= 60 {
        println("Grade: D");
    } else {
        println("Grade: F");
    }
}
```

---

### 9.4 Nested Conditionals

You can nest `if` statements inside another block whenever secondary criteria must be verified:

```ipar
fn main() {
    let age = 20;
    let has_id = true;

    if age >= 18 {
        if has_id {
            println("Entry permitted.");
        } else {
            println("Entry denied: Identification required.");
        }
    } else {
        println("Entry denied: Underage.");
    }
}
```

---

### 9.5 Machine-Level Representation: ARM64 Conditional Branches

In ARM64 assembly, the CPU does not have high-level `if` statements. Instead, it uses **comparison instructions** followed by **conditional branch instructions**:

```ipar
if a > b {
    println("A is greater");
}
```

The IPAR compiler generates intermediate representation with basic blocks:
```text
BB0:
    cmp x0, x1          ; Compare register X0 (a) and X1 (b)
    b.le BB2            ; Branch to BB2 if Less than or Equal (condition failed)
BB1:                    ; Then block
    ... println code ...
    b BB2               ; Jump to continuation
BB2:                    ; Merge point
    ...
```

If the condition `a > b` is true, CPU execution falls through into `BB1`. If false, the processor jumps straight to `BB2`, skipping `BB1` entirely.

---

### 9.6 Complete Code Example: Number Classifier

```ipar
fn main() {
    let n = -15;

    print("Analyzing number ", n, ": ");
    if n > 0 {
        println("Positive");
    } else if n < 0 {
        println("Negative");
    } else {
        println("Zero");
    }

    if n % 2 == 0 {
        println("Parity: Even");
    } else {
        println("Parity: Odd");
    }
}
```

#### Compilation & Output
```bash
iparc run classifier.ipar
```
```text
Analyzing number -15 : Negative
Parity: Odd
```

---

### 9.7 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E2015]: Condition expression must be of type 'bool', found 'int'` | Writing `if x` where `x` is an integer (C-style truthiness). | Explicitly compare against zero: `if x != 0 { ... }`. |
| `error [E1002]: Expected '{' before block` | Omitting braces around an `if` body. | Always wrap conditional bodies in `{ ... }`. |

---

### Practical Exercises
1. Write a program to determine if a given year is a leap year (divisible by 4 and not 100, or divisible by 400).
2. Write a program that takes three numbers and prints the maximum of the three.
3. Build a simple password gate check using `if/else`.

---

### Chapter Summary
- `if` evaluates a boolean expression and executes its block if `true`.
- `else if` chains multiple alternative conditions.
- `else` handles the fallback default case.
- Conditions compile down to ARM64 `cmp` and conditional branch instructions (`b.gt`, `b.le`, `b.eq`).

---

### Review Questions
1. Does IPAR allow non-boolean conditions like `if 1 { ... }`?
2. What ARM64 instruction compares two register values?
3. What is the difference between `b` and `b.eq` in AArch64 assembly?
4. Are braces `{}` optional for single-line `if` bodies in IPAR?
5. How can multiple conditions be combined inside a single `if` statement?

---

# Chapter 10: Loops and Iteration

### Learning Objectives
By the end of this chapter, you will:
- Master conditional loops using `while`.
- Master range-based iteration using `for .. in ..`.
- Understand loop control variables, step counters, and termination criteria.
- Learn how the compiler builds loop header, body, and exit basic blocks.
- Avoid infinite loops.

---

### 10.1 The `while` Loop

The `while` loop repeatedly executes a block of code as long as a specified boolean condition remains `true`.

```ipar
fn main() {
    let count = 1;
    while count <= 5 {
        println("Count is:", count);
        count = count + 1;
    }
    println("Loop completed.");
}
```

#### Output
```text
Count is: 1
Count is: 2
Count is: 3
Count is: 4
Count is: 5
Loop completed.
```

#### Execution Steps:
1. The condition `count <= 5` is evaluated.
2. If `true`, the statements inside `{ ... }` run.
3. The counter variable `count` is incremented.
4. Execution loops back to Step 1.
5. Once `count` reaches 6, the condition evaluates to `false`, and the loop exits.

---

### 10.2 The `for .. in` Range Loop

When you want to iterate over a predetermined numerical sequence, the `for .. in` loop is cleaner and less error-prone:

```ipar
fn main() {
    for i in 1..6 {
        println("Iteration number:", i);
    }
}
```

#### How the Range Works:
The expression `1..6` specifies a half-open range:
- Starts at `1` (inclusive).
- Stops before `6` (exclusive).
- Values assumed by `i`: `1, 2, 3, 4, 5`.

### 10.2.1 Loop Control: `break` and `continue`

Inside any `while` or `for` loop, `continue` jumps immediately to the next iteration (running the `for` step increment first), while `break` exits the enclosing loop immediately:

```ipar
fn main() {
    for i in 1..10 {
        if i % 2 == 0 {
            continue;
        }
        if i > 7 {
            break;
        }
        println(i); // Prints 1, 3, 5, 7
    }
}
```

---

### 10.3 Nested Loops

Loops can be nested inside other loops. This is essential for rendering 2D tables, grids, and patterns:

```ipar
fn main() {
    println("--- Multiplication Grid (1 to 4) ---");
    for row in 1..5 {
        for col in 1..5 {
            print(row * col, "\t");
        }
        println();
    }
}
```

#### Output
```text
--- Multiplication Grid (1 to 4) ---
1	2	3	4	
2	4	6	8	
3	6	9	12	
4	8	12	16	
```

---

### 10.4 Machine-Level Loop Construction

In native ARM64 compilation, a loop consists of three basic blocks:
1. **Loop Header**: Evaluates condition and branches to exit if false (`b.ge exit`).
2. **Loop Body**: Executes statements and updates counter.
3. **Loop Back-Edge**: Unconditionally branches back to the header (`b header`).

```text
       ┌──────────────┐
       │ Pre-header   │
       └──────┬───────┘
              ▼
    ┌──► Loop Header ◄──┐
    │    (cmp & b.cond) │
    │         │         │
    │  Condition True   │
    │         ▼         │
    │    Loop Body      │
    │         │         │
    │    Loop Latch     │
    └────(b Header)     │
              │         │
       Condition False  │
              ▼         │
         Loop Exit ─────┘
```

---

### 10.5 Complete Code Example: Factorial Calculator

```ipar
fn factorial(n: int) -> int {
    let result = 1;
    let i = 1;
    while i <= n {
        result = result * i;
        i = i + 1;
    }
    return result;
}

fn main() {
    println("Factorial Calculations:");
    for x in 1..7 {
        println(x, "! =", factorial(x));
    }
}
```

#### Compilation & Output
```bash
iparc run factorial.ipar
```
```text
Factorial Calculations:
1 ! = 1
2 ! = 2
3 ! = 3
4 ! = 24
5 ! = 120
6 ! = 720
```

---

### 10.6 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| Program freezes / never terminates | Infinite loop due to missing counter increment. | Ensure the loop condition variable is modified inside the body. |
| Off-by-one iteration count | Forgetting that range `a..b` excludes `b`. | If you need `b` included, write `for i in a..(b + 1)`. |

---

### Practical Exercises
1. Write a program using a `while` loop that computes the sum of the first 100 positive integers.
2. Write a program that prints a right-angled triangle of asterisks (`*`) using nested `for` loops.
3. Implement a countdown timer program from 10 down to 1 that prints `"Liftoff!"` at 0.

---

### Chapter Summary
- `while` loops execute repeatedly while a boolean condition remains `true`.
- `for .. in a..b` iterates over half-open integer ranges.
- Loops map to assembly basic blocks connected by conditional and unconditional branch jumps.
- Proper counter updates are vital to prevent infinite loops.

---

### Review Questions
1. How does `for i in 0..10` behave compared to `while i < 10`?
2. How many times will `for i in 5..5` execute?
3. What is an "infinite loop", and how can it be avoided?
4. What assembly instruction jumps unconditionally back to the loop header in ARM64?
5. Can loops be nested inside function calls in IPAR?

# Chapter 11: Functions and Parameters

### Learning Objectives
By the end of this chapter, you will:
- Understand how to declare and invoke functions using `fn`.
- Master typed parameter lists and return type specifications (`-> Type`).
- Learn the difference between `void` procedures and value-returning functions.
- Understand recursion and stack-based function execution.
- Learn how the ARM64 Calling Convention (AAPCS64) passes arguments via registers `X0`–`X7`.

---

### 11.1 Defining Functions

Functions are reusable blocks of code that take inputs, perform computations, and return results. In IPAR, all functions are declared using the `fn` keyword:

```ipar
fn greet(name: string) {
    println("Hello,", name, "!");
}

fn add(a: int, b: int) -> int {
    return a + b;
}
```

**Syntax Anatomy:**
- `fn`: The keyword declaring a function.
- `name`: The identifier used to call the function.
- `(param: Type, ...)`: Comma-separated list of typed parameters.
- `-> ReturnType`: Specifies what type of value the function returns. If omitted, the return type defaults to `void`.
- `{ ... }`: The body of the function.

---

### 11.2 The `main()` Entry Point

Every standalone IPAR executable must define a `main()` function:

```ipar
fn main() {
    println("Program starting...");
    greet("Ayush");
    let sum = add(10, 20);
    println("Sum:", sum);
}
```

When macOS executes your compiled binary, it initializes the C runtime, and enters `_main`.

---

### 11.3 Return Statements and Type Checking

If a function declares a return type, every execution path must return a value matching that type:

```ipar
fn max(a: int, b: int) -> int {
    if a > b {
        return a;
    } else {
        return b;
    }
}
```

If a function returns `void`, you can either omit the `return` statement or write `return;` to exit early:

```ipar
fn check_age(age: int) {
    if age < 0 {
        println("Invalid age!");
        return; // Early exit
    }
    println("Valid age:", age);
}
```

---

### 11.4 Recursion: Functions Calling Themselves

IPAR fully supports recursive functions. A classic example is calculating Fibonacci numbers:

```ipar
fn fib(n: int) -> int {
    if n <= 1 {
        return n;
    }
    return fib(n - 1) + fib(n - 2);
}

fn main() {
    println("Fibonacci(7) =", fib(7)); // 13
}
```

---

### 11.5 The ARM64 Calling Convention (AAPCS64)

Under the hood, how are arguments passed to functions in machine code?
The ARM64 standard defines the **Procedure Call Standard (AAPCS64)**:
1. The first 8 integer/pointer arguments are loaded into registers **`X0` through `X7`**.
2. Floating-point arguments are passed in **`D0` through `D7`**.
3. Return values are returned in **`X0`** (or **`D0`** for floats).
4. The caller's return address is stored in the Link Register **`LR` (`X30`)**.
5. The CPU instruction `bl _function_name` (Branch with Link) jumps to the callee.
6. The `ret` instruction jumps back to the address in `LR`.

```text
Caller (main)                      Callee (add)
X0 = 10                            
X1 = 20                            
bl _add   ──────────────────────►  add x0, x0, x1
                                   ret (jumps back)
X0 contains 30 ◄──────────────────
```

---

### 11.6 Complete Code Example: Math Utility

```ipar
fn power(base: int, exp: int) -> int {
    let result = 1;
    let i = 0;
    while i < exp {
        result = result * base;
        i = i + 1;
    }
    return result;
}

fn main() {
    let b = 2;
    let e = 8;
    println(b, "raised to the power of", e, "is:", power(b, e));
}
```

#### Compilation & Output
```bash
iparc run math_util.ipar
```
```text
2 raised to the power of 8 is: 256
```

---

### 11.7 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E2021]: Function 'add' declared to return 'int' but return expression is 'string'` | Returning a mismatched type. | Ensure returned value matches the signature type. |
| `error [E2020]: Function 'calc' requires 2 arguments, but 1 were provided` | Wrong parameter count during function call. | Supply all required arguments in order. |

---

### Practical Exercises
1. Write a function `is_even(n: int) -> bool` that returns `true` if `n` is divisible by 2.
2. Implement an iterative greatest common divisor function `gcd(a: int, b: int) -> int`.
3. Write a recursive countdown procedure that prints numbers from `n` down to 1.

---

### Chapter Summary
- Functions are declared using `fn name(params) -> ReturnType { ... }`.
- Omitted return types default to `void`.
- Arguments are passed through ARM64 registers `X0`–`X7` according to AAPCS64.
- IPAR supports both iterative and recursive function designs.

---

### Review Questions
1. What keyword is used to declare a function in IPAR?
2. What is the default return type of an IPAR function if `-> Type` is omitted?
3. Which ARM64 register holds the return value for an integer function?
4. What register stores the return address during a function call?
5. What is the standard entry point function of an IPAR executable?

---

# Chapter 12: Scope and Variable Lifetime

### Learning Objectives
By the end of this chapter, you will:
- Understand lexical scoping rules in IPAR.
- Learn how curly braces `{ ... }` delimit variable lifetimes.
- Understand variable shadowing.
- Understand how stack frames allocate and reclaim variable storage automatically.

---

### 12.1 What is Scope?

**Scope** defines the region of source code where a variable or identifier is accessible.
IPAR employs **lexical block scoping**:
- Variables declared inside a block `{ ... }` are visible only within that block and any nested child blocks.
- Once execution exits the enclosing block, the variable goes out of scope and cannot be referenced.

```ipar
fn main() {
    let outer = 100;

    if true {
        let inner = 200;
        println("Inner sees both:", outer, inner);
    }

    println("Outer is:", outer);
    // println(inner); // COMPILE ERROR: 'inner' is out of scope!
}
```

---

### 12.2 Variable Shadowing

Variable shadowing occurs when an inner block declares a variable with the exact same name as a variable in an outer scope:

```ipar
fn main() {
    let x = 10;
    println("Outer x:", x); // Prints 10

    if true {
        let x = 99; // Shadows the outer 'x'
        println("Inner x:", x); // Prints 99
    }

    println("Outer x after block:", x); // Still prints 10!
}
```

When the inner block terminates, the shadow vanishes, and the outer variable becomes visible again.

---

### 12.3 Lifetime and the CPU Call Stack

A variable's **lifetime** is the time duration during execution when memory remains allocated for it.

In IPAR:
1. When a function is called, the CPU decrements the Stack Pointer (`SP`), allocating a fresh **stack frame**.
2. Local variables occupy dedicated 8-byte slots relative to `SP` or Frame Pointer `FP` (`X29`).
3. When the function returns, the stack pointer is restored to its previous value.
4. All local variables in that stack frame are instantly reclaimed with zero memory leaks.

```text
Higher Memory Addresses
┌─────────────────────────────────┐
│ Caller Stack Frame              │
├─────────────────────────────────┤
│ Saved Frame Pointer (FP / X29)  │ ◄── New Stack Frame begins
│ Saved Return Address (LR / X30) │
│ Local Variable: outer           │ [FP - 16]
│ Local Variable: inner           │ [FP - 24]
└─────────────────────────────────┘ ◄── Stack Pointer (SP)
Lower Memory Addresses
```

---

### 12.4 Complete Code Example

```ipar
fn demonstrate_scopes() {
    let level = 1;
    println("Level:", level);

    while level < 3 {
        let message = "Inside Loop";
        println(message, "at iteration", level);
        level = level + 1;
    }
    // 'message' no longer exists here!
}

fn main() {
    demonstrate_scopes();
}
```

#### Compilation & Output
```bash
iparc run scope_demo.ipar
```
```text
Level: 1
Inside Loop at iteration 1
Inside Loop at iteration 2
```

---

### 12.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E0012]: Undefined variable 'inner'` | Accessing a variable outside its declaring block. | Declare the variable in the outer scope if needed across blocks. |
| Accidental shadowing | Using `let` inside a loop when intending to update an outer variable. | Omit `let` when updating existing variables: `x = x + 1;`. |

---

### Practical Exercises
1. Write a program with three levels of nested blocks, declaring variables named `counter` in each. Observe which value prints at each depth.
2. Verify that attempting to access a loop variable after the loop terminates triggers an error during `iparc check`.

---

### Chapter Summary
- Variables exist only within the lexical block `{ ... }` in which they are declared.
- Inner blocks can read outer variables and can shadow them with new declarations.
- Local variables live on the hardware CPU stack and are automatically freed upon function exit.

---

### Review Questions
1. What defines a block in IPAR syntax?
2. What is variable shadowing?
3. Which CPU register is used to maintain local variable stack offsets on ARM64?
4. Can an outer scope access a variable declared inside a `while` loop body?
5. Why are local stack variables immune to memory leaks?

---

# Chapter 13: Arrays, Strings, and Collections

### Learning Objectives
By the end of this chapter, you will:
- Understand how strings are stored and manipulated in IPAR (`len`, indexing, `substring`, conversions).
- Use dynamic arrays (`[T]`) and fixed-size arrays (`[T; N]`) with `push()` and `len()`.
- Understand runtime bounds checking on array and string indexing.

---

### 13.1 Working with Strings in IPAR (Implemented)

In the current IPAR compiler, `string` is a first-class primitive data type.
A string is represented as a 64-bit pointer pointing to a contiguous, null-terminated sequence of UTF-8 characters:

```ipar
fn main() {
    let greeting: string = "Hello, IPAR!";
    let path = "/usr/local/bin";

    println("Greeting: ", greeting);
    println("Location: ", path);
}
```

#### String Memory Architecture:
```text
Mach-O Section __TEXT,__cstring:
Address: 0x100003f00 -> [ 'H', 'e', 'l', 'l', 'o', ',', ' ', 'I', 'P', 'A', 'R', '!', '\0' ]

Register X0: 0x100003f00 (Pointer directly to the character data)
```

Because string literals reside in the read-only text segment, they are fast, require zero heap allocation, and are loaded into registers with a single `adrp` + `add` instruction pair.

---

### 13.2 Character Data (`char`)

Individual characters are represented by the `char` type:

```ipar
fn main() {
    let first_letter: char = 'A';
    println("Character:", first_letter);
}
```

---

### 13.3 Arrays (`[T]` and `[T; N]`)

IPAR supports both dynamically growable arrays (`[T]`) and fixed-size arrays (`[T; N]`):

```ipar
fn main() {
    let fixed: [int; 5] = [10, 20, 30, 40, 50];
    println("First element: " + to_string(fixed[0]) + " Length: " + to_string(len(fixed)));

    let items: [int] = [1, 2];
    push(items, 3);
    items[0] = 99;
    println("Updated: " + to_string(items[0]) + " " + to_string(items[2]));
}
```

String operations in `v0.1.0-alpha` also support `len(s)`, indexing `s[i]` (returning `char`), `substring(s, start, length)`, `to_string(val)`, `parse_int(s)`, concatenation `+`, and comparison operators (`==`, `!=`, `<`, `<=`, `>`, `>=`). Every array and string index checks `0 <= index < len` at runtime.

### 13.4 Iterating Over Arrays

```ipar
fn main() {
    let scores: [int] = [95, 82, 78, 91];
    for i in 0..len(scores) {
        println("Index " + to_string(i) + " Score: " + to_string(scores[i]));
    }
}
```

---

### 13.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E2026]: Cannot infer type of empty array literal '[]'` | Empty literal `[]` has no element type. | Add an explicit type annotation: `let items: [int] = [];`. |
| `error [E2028]: Cannot call 'push' on fixed-size array` | Called `push()` on `[T; N]`. | Declare the array as dynamic `[T]` instead. |
| Unterminated string literal | Forgetting closing quote `"`. | Ensure all string literals have matching opening and closing double quotes. |

---

### Practical Exercises
1. Create a program that reverses an array of integers using indexing.
2. Parse a numeric string with `parse_int`, compute its double, and convert back with `to_string`.

---

### Chapter Summary
- `string` values support concatenation `+`, comparison operators, `len(s)`, indexing `s[i]`, `substring`, `to_string`, and `parse_int`.
- `[T]` is a dynamically growable heap array supporting `push(arr, val)` and `len(arr)`.
- `[T; N]` has fixed length `N` and checks element bounds at runtime.

---

### Review Questions
1. How are string literals stored inside a compiled IPAR binary?
2. What terminator byte indicates the end of a string in memory?
3. How many bytes does an 8-element array of `int` require?
4. What ARM64 instruction mode performs base-plus-offset address calculation?
5. How can you emulate a collection in the current version of IPAR?

---

# Chapter 14: Structs and User-Defined Types

### Learning Objectives
By the end of this chapter, you will:
- Understand composite data structures and user-defined types.
- Study the planned syntax for `struct` definitions in IPAR.
- Understand data alignment, padding, and field offsets in native compilers.
- Learn how complex data models will map to CPU registers and memory.

---

### 14.1 Motivation for Custom Types

Primitive types (`int`, `float`, `bool`) represent individual numbers or flags. Real-world applications, however, need to model structured entities:
- A `Point` has an `x` and a `y` coordinate.
- A `User` has an `id`, `name`, and `is_active` status.

---

### 14.2 Declaring and Using Structs

In IPAR `v0.1.0-alpha`, `struct` definitions group heterogeneous fields under a custom type name:

```ipar
struct Point {
    x: int,
    y: int,
}

struct Student {
    id: int,
    name: string,
    gpa: float,
}

fn translate(p: Point, dx: int, dy: int) {
    p.x = p.x + dx;
    p.y = p.y + dy;
}

fn main() {
    let p = Point { x: 10, y: 20 };
    translate(p, 5, -3);
    println("Point: " + to_string(p.x) + " " + to_string(p.y)); // Prints 15 17
}
```

---

### 14.3 Compiler Representation: Memory Layout & Field Offsets

When a compiler processes a struct, it calculates the **byte offset** for each field:

For `struct Student`:
| Field | Type | Size | Alignment | Offset |
| :--- | :--- | :--- | :--- | :--- |
| `id` | `int` | 8 bytes | 8 bytes | `+0` |
| `name` | `string` | 8 bytes | 8 bytes | `+8` |
| `gpa` | `float` | 8 bytes | 8 bytes | `+16` |

Total struct size: **24 bytes**.

In ARM64 machine code, reading `student.gpa` generates:
```assembly
ldr d0, [x0, #16]    ; Load float from address in X0 offset by 16 bytes
```

---

### 14.4 Modeling Structured Data Today

In the current version of IPAR, developers model composite records by grouping related parameters or using parallel functions:

```ipar
fn print_user(id: int, name: string, active: bool) {
    print("User [ID: ", id, "] Name: ", name);
    if active {
        println(" (Active)");
    } else {
        println(" (Inactive)");
    }
}

fn main() {
    let user1_id = 101;
    let user1_name = "Ayush Ipar";
    let user1_active = true;

    print_user(user1_id, user1_name, user1_active);
}
```

---

### 14.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E2033]: Missing field ...` | Struct literal omits a declared field. | Provide every field declared in the `struct`. |
| `error [E2035]: Struct ... has no field named ...` | Typo in field name. | Match the exact field names declared on the `struct`. |

---

### Practical Exercises
1. Design on paper a `Car` record with 4 fields, calculating the byte offset for each field.
2. Implement a function that takes coordinate values `x1, y1, x2, y2` and returns Manhattan distance: `(x2 - x1) + (y2 - y1)`.

---

### Chapter Summary
- Structs allow bundling multiple related fields into a single named data type.
- Fields in structs are laid out contiguously with strict alignment offsets.
- Struct field access maps directly to base-plus-displacement CPU instructions (`LDR [Xn, #offset]`).

---

### Review Questions
1. What is the byte offset of the third 8-byte field in an aligned struct?
2. Why is memory alignment important on modern RISC processors?
3. How does the CPU load a field at offset 16 from a struct pointer?
4. What is the planned keyword for creating user-defined types in IPAR?
5. How can complex records be modeled in the current IPAR compiler?

---

# Chapter 15: Error Handling and Diagnostics

### Learning Objectives
By the end of this chapter, you will:
- Understand how the IPAR compiler detects, categorizes, and reports errors.
- Read and understand IPAR diagnostic codes (`E0001` through `E2035`, `W0001`).
- Use `panic()`, `assert()`, and `ipar_exit()` for runtime error handling.
- Understand future roadmap support for algebraic `Result<T, E>` types.

---

### 15.1 Categories of Errors

Software engineering involves three main categories of errors:

1. **Compile-Time Syntax Errors**: The source code violates grammar rules (e.g. missing semicolons or unmatched braces).
2. **Compile-Time Semantic Errors**: The grammar is valid, but the program is illogical (e.g. adding a string to an integer, or using an undefined variable).
3. **Runtime Errors**: Errors occurring while the machine code is executing on the CPU (e.g. dividing by zero or running out of memory).

---

### 15.2 The IPAR Error Diagnostics Engine

IPAR was built with a high-fidelity diagnostic engine. When `iparc` detects an issue, it prints:
- Exact file name, line number, and column.
- A unique diagnostic code (e.g. `[E0012]`).
- The offending line of code.
- A visual caret indicator `^` pointing directly to the mistake.

```text
error [E0012]: Undefined variable 'score'
  --> student.ipar:4:13
   |
 4 |     println(score);
   |             ^
```

#### Key Diagnostic Codes:
- `E0001`–`E0009`: Lexer errors (unrecognized character, unclosed string literal).
- `E1001`–`E1007`: Parser errors (expected identifier, missing semicolon, unexpected token).
- `E2010`: Reassignment to constant (`const`).
- `E0012`: Undefined variable or function identifier.
- `E0013`: Type mismatch in binary operator.
- `E2014`: Type mismatch in variable assignment.
- `E2020`: Function call argument count mismatch.
- `E2021`: Function return type mismatch.

---

### 15.3 Runtime Error Handling: `panic()`, `assert()`, and `ipar_exit()`

IPAR `v0.1.0-alpha` provides built-in runtime failure primitives alongside custom OS exit codes:
- `assert(cond: bool, msg: string)`: If `cond` is `false`, prints `msg` and terminates with exit code `1`.
- `panic(msg: string)` / `panic(msg: string, code: int)`: Prints a fatal message to `stderr` and exits immediately with status `1` (or `code`).
- `ipar_exit(code: int)`: Exits immediately with status `code`.

```ipar
fn divide(a: int, b: int) -> int {
    assert(b != 0, "divisor must not be zero");
    return a / b;
}

fn main() {
    println("10 / 2 = " + to_string(divide(10, 2)));
}
```

In your terminal, you can inspect the exit code with `echo $?`:
```bash
$ iparc run exit_demo.ipar
Critical failure. Exiting...
$ echo $?
1
```

---

### 15.4 Planned Feature: The `Result<T, E>` Pattern

> [!NOTE]
> **Status: Planned Feature (Roadmap for v0.3.0)**

For runtime error propagation, IPAR plans a modern, algebraic `Result` type rather than unchecked exceptions:

```ipar
// PLANNED FEATURE PREVIEW:
fn divide(a: int, b: int) -> Result<int, string> {
    if b == 0 {
        return Err("Division by zero");
    }
    return Ok(a / b);
}
```

---

### 15.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error: Could not open input file` | File does not exist or wrong path supplied. | Check file path and current working directory with `ls` or `pwd`. |
| Program aborts with exit code 139 | Segmentation fault at runtime. | Ensure pointers and memory references are valid. |

---

### Practical Exercises
1. Deliberately trigger 3 different compiler errors (`E0012`, `E2010`, `E2014`) and inspect the caret output.
2. Write a script that checks `ipar_exit(42)` and verifies it using `echo $?` in zsh.

---

### Chapter Summary
- The IPAR compiler diagnoses syntax and semantic errors with precise location carets and error codes.
- `ipar_exit(code)` terminates the program with a custom OS exit status.
- Algebraic error handling via `Result` is scheduled for future releases.

---

### Review Questions
1. What does the caret `^` represent in compiler output?
2. What does process exit status `0` indicate in POSIX systems?
3. How do you view the exit code of the last executed command in macOS terminal?
4. What error code indicates an undefined variable?
5. Why are compile-time type errors preferred over runtime crashes?

---

# Chapter 16: Modules and Code Organization

### Learning Objectives
By the end of this chapter, you will:
- Organize IPAR code into reusable `.ipar` module files.
- Import local modules and `stdlib/` files with `import "file.ipar";`.
- Understand how `iparc` detects missing files (`E1009`) and circular imports (`E1008`).

---

### 16.1 Code Organization in Single-File IPAR

In the current version of IPAR, each program is compiled from an independent `.ipar` source file. Recommended organization order within a file:

1. **Constants**: Global program constants defined with `const`.
2. **Helper Functions**: Pure mathematical or domain logic functions.
3. **Application Procedures**: I/O and orchestration procedures.
4. **`fn main()`**: The program entry point at the bottom of the file.

```ipar
// 1. Constants
const MAX_RETRIES = 3;
const APP_NAME = "Database Sync";

// 2. Helper Functions
fn format_status(code: int) -> string {
    if code == 0 { return "SUCCESS"; }
    return "ERROR";
}

// 3. Application Procedures
fn sync_data() -> int {
    println("Syncing records...");
    return 0;
}

// 4. Main Entry Point
fn main() {
    println("Starting:", APP_NAME);
    let result = sync_data();
    println("Result:", format_status(result));
}
```

---

### 16.2 Importing Modules (`import "file.ipar";`)

IPAR `v0.1.0-alpha` supports multi-file compilation via quoted path imports. The compiler searches relative to the importing file first and falls back to `stdlib/`:

```ipar
// File: main.ipar
import "stdlib/math.ipar";
import "helpers/geometry.ipar";

fn main() {
    println("abs(-12) = " + to_string(abs(-12)));
}
```

Duplicate diamond imports are automatically deduplicated, missing imports emit `E1009`, and circular imports emit `E1008`.

---

### 16.3 The Linking Model for Multi-File Projects

In native compilation, modules do not exist at runtime. Instead:
1. Every source file `a.ipar` is compiled into an object file `a.o`.
2. Every source file `b.ipar` is compiled into an object file `b.o`.
3. The system linker (`ld64` on macOS) merges all object files together, resolving symbol references into absolute 64-bit addresses.

```text
[file1.ipar] ──► iparc ──► [file1.o] ──┐
                                       ├──► macOS ld64 ──► [Final Binary]
[file2.ipar] ──► iparc ──► [file2.o] ──┘
```

---

### 16.4 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `duplicate symbol '_helper'` | Defining two functions with the exact same name in the same file. | Rename one of the functions to ensure unique identifiers. |

---

### Practical Exercises
1. Refactor a 50-line program so that helper functions are arranged logically above `main()`.
2. Draw a diagram showing how two object files are linked together by `ld64`.

---

### Chapter Summary
- Current IPAR compiles single `.ipar` files into standalone native executables.
- Code should be structured cleanly: constants first, helper functions second, and `main()` last.
- Multi-file module compilation via `import` is planned for future compiler releases.

---

### Review Questions
1. What is the current recommended structure for organizing an IPAR file?
2. What role does a linker play in multi-file projects?
3. What is an object file (`.o`)?
4. What happens if two functions in the same file share the same name?
5. What keyword is planned for importing external modules in IPAR?

---

# Chapter 17: Standard Library and Runtime

### Learning Objectives
By the end of this chapter, you will:
- Understand what a language runtime is and why native languages need one.
- Inspect `libipar_runtime.a` and understand its C ABI exports.
- Learn how `iparc` links the static runtime into every generated Mach-O executable.
- Understand system bootstrapping from `_main` to OS exit.

---

### 17.1 What is a Language Runtime?

A common misconception is that "native compiled" means a program has zero external helper code.
In reality, even C, C++, Rust, and Swift rely on a lightweight **runtime library**:
- To set up the command-line argument array before `main` runs.
- To interface with OS system calls for printing characters and reading input.
- To handle process termination and clean up file handles.

The IPAR runtime is called **`libipar_runtime.a`**. It is written in C and compiled into a static library.

---

### 17.2 The Runtime API (`runtime.h`)

The runtime exposes clean C-compatible function symbols that the IPAR compiler targets during code generation:

```c
// IPAR Runtime C Interface (libipar_runtime.a)
void ipar_print_int(int64_t val);
void ipar_print_float(double val);
void ipar_print_bool(bool val);
void ipar_print_char(char val);
void ipar_print_str(const char* val);

void ipar_println_int(int64_t val);
void ipar_println_float(double val);
void ipar_println_bool(bool val);
void ipar_println_char(char val);
void ipar_println_str(const char* val);
void ipar_println_empty(void);

const char* ipar_input(void);
void ipar_exit(int32_t code);
```

When you write `println("Hello")` in IPAR, the compiler emits a call instruction to `_ipar_println_str`.

---

### 17.3 Static vs. Dynamic Linking

There are two primary ways to link libraries:

1. **Dynamic Linking (`.dylib` / `.so`)**: The library stays on the disk and is loaded into memory when the program starts. If the library is missing, the program crashes with an error.
2. **Static Linking (`.a`)**: The library's machine code is copied directly into your final executable binary.

IPAR links `libipar_runtime.a` **statically**!
This means your compiled IPAR binaries are fully self-contained. You can copy the generated executable to another Apple Silicon Mac, and it will run immediately without installing any IPAR tools.

---

### 17.4 Inspecting Symbols with `nm`

You can verify the symbols inside `libipar_runtime.a` using the macOS `nm` utility:

```bash
nm /Users/ayushipar/Desktop/PROJECT\ /ipar/runtime/libipar_runtime.a
```

#### Output Excerpt:
```text
0000000000000000 T _ipar_print_int
0000000000000030 T _ipar_print_str
0000000000000060 T _ipar_println_str
0000000000000090 T _ipar_input
00000000000000c0 T _ipar_exit
```

The letter `T` signifies that these are real text/code symbols ready to be linked into any binary.

---

### 17.5 Complete Code Example: Runtime Verification

```ipar
fn main() {
    println("--- Runtime Capabilities Verification ---");
    print("Testing integer: ");
    println(123456789);
    print("Testing float:   ");
    println(3.14159);
    print("Testing boolean: ");
    println(true);
    println("Runtime functioning flawlessly.");
}
```

---

### 17.6 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `ld: library 'ipar_runtime' not found` | The static runtime was not built or path is invalid. | Run `make` in the repository root to rebuild `libipar_runtime.a`. |
| `Undefined symbol: _ipar_println_str` | The linker was called without linking `libipar_runtime.a`. | Use `iparc build file.ipar` which automatically links the runtime. |

---

### Practical Exercises
1. Run `otool -L` on a compiled IPAR executable to see which system dynamic libraries it references (such as `libSystem.B.dylib`).
2. Run `size` on the generated executable to see the byte sizes of the `__TEXT` (code) and `__DATA` sections.

---

### Chapter Summary
- Native executables use lightweight runtimes to interact with operating system services.
- IPAR's runtime is packaged as a static library: `libipar_runtime.a`.
- Static linking copies required runtime machine code directly into the final executable.
- The runtime provides the actual implementation of I/O, terminal input, and process exit.

---

### Review Questions
1. What file format does `libipar_runtime.a` use?
2. What is the difference between static and dynamic linking?
3. Which C runtime function does `_ipar_println_str` utilize under the hood?
4. What macOS command inspects symbol tables inside object files and libraries?
5. Does a standalone IPAR binary need the `iparc` compiler installed on another machine to run?

# Part II: Compiler Architecture & Native Machine Code

---

# Chapter 18: How Compilers Work

### Learning Objectives
By the end of this chapter, you will:
- Understand the complete architecture of a modern native optimizing compiler.
- Learn the classical division between Frontend, Middle-End, and Backend.
- Trace an IPAR program from plain text characters down to CPU microcode execution.
- Understand the role of Abstract Syntax Trees (AST) and Intermediate Representation (IR).

---

### 18.1 The Great Compiler Pipeline

A compiler is a specialized software program that translates computer code written in one programming language (the source language) into another language (the target language, typically machine code or assembly).

The IPAR compiler pipeline operates across five distinct phases:

```text
 ┌─────────────────────────────────────────────────────────────┐
 │                       FRONTEND                              │
 │                                                             │
 │   IPAR Source Code (*.ipar)                                 │
 │               │                                             │
 │               ▼                                             │
 │          [1. Lexer] ──► Token Stream                        │
 │               │                                             │
 │               ▼                                             │
 │          [2. Parser] ──► Abstract Syntax Tree (AST)         │
 └───────────────┼─────────────────────────────────────────────┘
                 │
 ┌───────────────┼─────────────────────────────────────────────┐
 │               ▼       MIDDLE-END                            │
 │     [3. Semantic Analyzer] ──► Type-Checked AST + Symbols   │
 │               │                                             │
 │               ▼                                             │
 │       [4. IR Generator] ──► Linear 3-Address Code (IR)      │
 └───────────────┼─────────────────────────────────────────────┘
                 │
 ┌───────────────┼─────────────────────────────────────────────┐
 │               ▼        BACKEND                              │
 │     [5. ARM64 Codegen] ──► AArch64 Assembly Instructions    │
 │               │                                             │
 │               ▼                                             │
 │   [6. Machine Code Encoder] ──► 32-bit Binary Words (Bytes) │
 │               │                                             │
 │               ▼                                             │
 │    [7. Mach-O Object Writer] ──► Mach-O Object File (*.o)   │
 │               │                                             │
 │               ▼                                             │
 │     [8. System Linker (ld64)] + libipar_runtime.a           │
 │               │                                             │
 │               ▼                                             │
 │       Native Executable (Mach-O 64-bit arm64)               │
 └─────────────────────────────────────────────────────────────┘
```

---

### 18.2 Frontend vs. Middle-End vs. Backend

Splitting a compiler into modular phases is a foundational software design principle:

1. **Frontend (Language-Specific)**:
   - Understands IPAR syntax, keywords, and grammar.
   - Converts arbitrary text into a structured tree of objects (AST).
   - Reports syntax errors to the developer.

2. **Middle-End (Semantic & Target-Independent)**:
   - Validates program logic (types, scopes, variable definitions).
   - Translates the hierarchical AST into a flat, sequential **Intermediate Representation (IR)**.
   - In advanced compilers, this is where target-independent optimizations (dead code elimination, constant folding) happen.

3. **Backend (Hardware-Specific)**:
   - Translates IR instructions into physical CPU instructions (ARM64).
   - Manages CPU register allocation and stack frames.
   - Encodes instructions into binary machine bytes and produces executable files.

---

### 18.3 Complete Code Example: Tracing Compilation with `iparc`

Let's inspect what happens to a tiny program across each phase:

```ipar
fn main() {
    let x = 10 + 5;
    println(x);
}
```

You can view the intermediate outputs produced by the IPAR compiler:
```bash
# View the Tokens
iparc tokens sample.ipar

# View the AST
iparc ast sample.ipar

# View the IR
iparc ir sample.ipar

# View the ARM64 Assembly
iparc asm sample.ipar
```

---

### 18.4 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| Compiler crashes during compilation | Malformed input causing unhandled edge cases. | Update compiler to the latest stable build with robust error recovery. |

---

### Practical Exercises
1. Run `iparc tokens` on a sample program and count the total number of tokens generated.
2. Run `iparc ir` and observe how the high-level `let x = 10 + 5` is decomposed into elementary IR operations.

---

### Chapter Summary
- Compilers translate high-level code to native machine code in disciplined stages.
- The Frontend parses tokens into an AST.
- The Middle-End checks semantics and produces IR.
- The Backend translates IR into machine code, writes object files, and links the final executable.

---

### Review Questions
1. What are the three primary divisions of a modern compiler architecture?
2. What data structure does the parser produce?
3. Why is an Intermediate Representation (IR) valuable in compiler construction?
4. What is the difference between an assembly instruction and a machine-code byte?
5. Which tool combines object files into a runnable binary?

---

# Chapter 19: Lexer Implementation

### Learning Objectives
By the end of this chapter, you will:
- Understand lexical analysis (scanning) and tokenization.
- Study the internal architecture of `compiler/src/lexer/Lexer.cpp`.
- Understand tokens, lexemes, and source locations (lines and columns).
- Learn how strings, comments, numbers, and identifiers are extracted.

---

### 19.1 What is a Lexer?

A **lexer** (lexical analyzer or tokenizer) is the very first stage of a compiler. It reads the source code character by character and groups related characters into meaningful units called **tokens**.

```text
Source Text:   let count = 42;
Characters:    'l','e','t',' ','c','o','u','n','t',' ','=',' ','4','2',';'
               └─────────┘     └───────────────┘     │     └───┘   │
Tokens:         TOKEN_LET       TOKEN_IDENT("count") EQUAL NUM(42) SEMICOLON
```

---

### 19.2 The Token Data Structure (`Token.h`)

Every token in the IPAR compiler carries three essential pieces of information:
1. **Type**: An enumeration identifying what kind of token it is (`TokenType::LET`, `TokenType::PLUS`, etc.).
2. **Lexeme**: The exact text string matched from the source code (`"let"`, `"count"`, `"42"`).
3. **Source Location**: The line and column number where the token appears, used for precise compiler diagnostic messages.

```cpp
// From compiler/include/lexer/Token.h
enum class TokenType {
    // Keywords
    FN, LET, CONST, IF, ELSE, WHILE, FOR, IN, RETURN, TRUE, FALSE,
    // Types
    TYPE_INT, TYPE_FLOAT, TYPE_BOOL, TYPE_STRING, TYPE_CHAR, TYPE_VOID,
    // Literals & Identifiers
    IDENTIFIER, INT_LITERAL, FLOAT_LITERAL, STRING_LITERAL, CHAR_LITERAL,
    // Operators & Punctuation
    PLUS, MINUS, STAR, SLASH, PERCENT, EQUAL, EQUAL_EQUAL, BANG, BANG_EQUAL,
    LESS, LESS_EQUAL, GREATER, GREATER_EQUAL, AND_AND, OR_OR, DOT_DOT,
    LPAREN, RPAREN, LBRACE, RBRACE, COMMA, SEMICOLON, COLON, ARROW,
    // End of File
    END_OF_FILE
};
```

---

### 19.3 Scanning Mechanics: Lookahead & State Machine

In `Lexer.cpp`, the lexer maintains:
- `size_t m_cursor`: Current index in the source buffer.
- `size_t m_line`: Current line number.
- `size_t m_column`: Current column number.

The scanner inspects the current character using `peek()` and consumes it using `advance()`:

```cpp
char Lexer::peek() const {
    if (m_cursor >= m_source.size()) return '\0';
    return m_source[m_cursor];
}

char Lexer::peekNext() const {
    if (m_cursor + 1 >= m_source.size()) return '\0';
    return m_source[m_cursor + 1];
}

char Lexer::advance() {
    char c = m_source[m_cursor++];
    m_column++;
    if (c == '\n') {
        m_line++;
        m_column = 1;
    }
    return c;
}
```

#### Handling Multi-Character Operators:
When encountering `=`, the lexer checks if the next character is also `=`:
- If `peekNext() == '='`: Consume both and emit `TokenType::EQUAL_EQUAL` (`==`).
- Else: Consume one and emit `TokenType::EQUAL` (`=`).

Similarly, `..` is scanned by checking if the next character after a dot is another dot.

---

### 19.4 Complete Code Example: Inspecting Token Stream

Create a file `tokens_test.ipar`:
```ipar
fn main() {
    let total: int = 100;
}
```

Run:
```bash
iparc tokens tokens_test.ipar
```

#### Output
```text
Token[FN, "fn", Line 1, Col 1]
Token[IDENTIFIER, "main", Line 1, Col 4]
Token[LPAREN, "(", Line 1, Col 8]
Token[RPAREN, ")", Line 1, Col 9]
Token[LBRACE, "{", Line 1, Col 11]
Token[LET, "let", Line 2, Col 5]
Token[IDENTIFIER, "total", Line 2, Col 9]
Token[COLON, ":", Line 2, Col 14]
Token[TYPE_INT, "int", Line 2, Col 16]
Token[EQUAL, "=", Line 2, Col 20]
Token[INT_LITERAL, "100", Line 2, Col 22]
Token[SEMICOLON, ";", Line 2, Col 25]
Token[RBRACE, "}", Line 3, Col 1]
Token[END_OF_FILE, "", Line 3, Col 2]
```

---

### 19.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E0001]: Unexpected character '@'` | Source file contains an unsupported character. | Remove non-standard characters from source code. |
| `error [E0003]: Unterminated string literal` | Missing closing quote `"` before end of line. | Add closing quotation mark. |

---

### Practical Exercises
1. Trace by hand what tokens the lexer generates for `for i in 0..10 {`.
2. Add support for single-line comments `//` and verify that comments produce zero tokens.

---

### Chapter Summary
- The lexer converts a sequence of characters into a stream of strongly-typed `Token` objects.
- Each token retains its source line and column coordinates for diagnostics.
- Multi-character tokens (`==`, `!=`, `<=`, `..`, `->`) are resolved using one-character lookahead (`peekNext()`).

---

### Review Questions
1. What is the difference between a character and a token?
2. What are the three members of the `Token` struct in IPAR?
3. How does the lexer distinguish between `=` and `==`?
4. What happens to whitespace characters during lexical analysis?
5. What token signals the end of the input stream?

---

# Chapter 20: Parser and AST Implementation

### Learning Objectives
By the end of this chapter, you will:
- Understand context-free grammars and syntactic analysis.
- Study the Recursive Descent Parsing technique implemented in `Parser.cpp`.
- Understand Abstract Syntax Tree (AST) node representations (`AST.h`).
- Learn how operator precedence is handled using Pratt/precedence climbing.

---

### 20.1 What is a Parser?

While the lexer validates individual words, the **parser** validates the grammar of the program. It takes the flat token stream and constructs a hierarchical tree called the **Abstract Syntax Tree (AST)**.

```text
Tokens:  let x = 10 + 5;
                  │
                  ▼
              [VarDeclStmt]
             /      │      \
    name: "x"   type: int   value:
                              [BinaryExpr: +]
                              /            \
                     [Literal: 10]     [Literal: 5]
```

---

### 20.2 The AST Node Hierarchy (`AST.h`)

All AST nodes inherit from a base `ASTNode` class:

```cpp
// From compiler/include/ast/AST.h
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void accept(ASTVisitor& visitor) = 0;
};

// Statements
class VarDeclStmtNode : public StmtNode {
public:
    std::string name;
    Type type;
    std::unique_ptr<ExprNode> initializer;
    bool isConst;
};

// Expressions
class BinaryExprNode : public ExprNode {
public:
    TokenType op;
    std::unique_ptr<ExprNode> lhs;
    std::unique_ptr<ExprNode> rhs;
};
```

---

### 20.3 Recursive Descent Parsing

The IPAR parser is a hand-written **Recursive Descent Parser**:
- Each grammar production rule corresponds directly to a C++ method.
- For example, `parseFunction()` parses functions, `parseStatement()` parses statements, and `parseExpression()` parses expressions.

```cpp
std::unique_ptr<FunctionDeclNode> Parser::parseFunction() {
    consume(TokenType::FN, "Expected 'fn'");
    std::string name = consume(TokenType::IDENTIFIER, "Expected function name").lexeme;
    consume(TokenType::LPAREN, "Expected '('");
    auto params = parseParameters();
    consume(TokenType::RPAREN, "Expected ')'");
    
    Type returnType = Type::Void;
    if (match(TokenType::ARROW)) {
        returnType = parseType();
    }
    
    auto body = parseBlock();
    return std::make_unique<FunctionDeclNode>(name, params, returnType, std::move(body));
}
```

---

### 20.4 Parsing Expressions: Precedence Climbing

To ensure `10 + 2 * 3` is evaluated as `10 + (2 * 3)` rather than `(10 + 2) * 3`, the parser implements **precedence climbing**:
- Multiplicative operators (`*`, `/`, `%`) have precedence 7.
- Additive operators (`+`, `-`) have precedence 6.
- Comparison operators (`<`, `>`) have precedence 4.

The expression parser only consumes operators whose precedence is greater than or equal to the current binding power.

---

### 20.5 Complete Code Example: Viewing the AST

Run:
```bash
iparc ast examples/add.ipar
```

#### Output Excerpt:
```text
ProgramNode
  FunctionDeclNode: add (params: a: int, b: int) -> int
    BlockStmtNode
      ReturnStmtNode
        BinaryExprNode: PLUS
          VariableExprNode: a
          VariableExprNode: b
  FunctionDeclNode: main (params: ) -> void
    BlockStmtNode
      VarDeclStmtNode: result: int
        CallExprNode: add(args: 10, 20)
      CallExprNode: println(args: "Result is:", result)
```

---

### 20.6 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E1002]: Expected '{' before function body` | Omitting opening brace. | Enclose function bodies in `{ ... }`. |
| `error [E1004]: Expected ';' after statement` | Missing semicolon. | Terminate statements with semicolons. |

---

### Practical Exercises
1. Draw the AST tree by hand for `let area = width * height + margin;`.
2. Trace the sequence of `Parser` methods invoked while parsing a `while` loop.

---

### Chapter Summary
- The parser verifies language grammar and constructs an Abstract Syntax Tree (AST).
- IPAR uses recursive descent parsing where each grammar rule maps to a parser method.
- Precedence climbing guarantees correct mathematical operator binding.

---

### Review Questions
1. What does AST stand for?
2. What is recursive descent parsing?
3. How does the parser ensure multiplication occurs before addition?
4. What happens when the parser encounters a token that does not match the grammar?
5. Why is an AST easier to work with than raw text strings?

---

# Chapter 21: Semantic Analysis and Type Checking

### Learning Objectives
By the end of this chapter, you will:
- Understand semantic analysis and type checking.
- Learn how the Symbol Table manages identifiers across nested lexical scopes.
- Study semantic verification passes in `compiler/src/semantic/SemanticAnalyzer.cpp`.
- Understand type compatibility enforcement and constant immutability checks.

---

### 21.1 The Role of Semantic Analysis

A program can be syntactically perfect while being semantically meaningless:
```ipar
fn main() {
    let x = 10;
    let s = "hello";
    let bad = x + s; // Valid grammar! But semantically illegal!
}
```

The **Semantic Analyzer** walks the AST and enforces semantic rules:
1. **Scope Checking**: Are all used variables declared? Are identifiers duplicated in the same scope?
2. **Type Checking**: Do operand types match operator requirements?
3. **Const Checking**: Is code trying to mutate a `const` symbol?
4. **Function Signatures**: Do call argument types and counts match the declared parameters?
5. **Return Types**: Do return values match the function's declared return type?

---

### 21.2 The Symbol Table and Scope Stack (`SymbolTable.h`)

The Symbol Table acts as the compiler's dictionary. To handle nested blocks, IPAR uses a **stack of scope maps**:

```cpp
struct Symbol {
    std::string name;
    Type type;
    bool isConst;
    int stackOffset;
};

class SymbolTable {
    std::vector<std::unordered_map<std::string, Symbol>> m_scopes;
public:
    void enterScope() { m_scopes.emplace_back(); }
    void exitScope()  { m_scopes.pop_back(); }

    bool declare(const Symbol& sym) {
        auto& current = m_scopes.back();
        if (current.find(sym.name) != current.end()) {
            return false; // Redeclaration error!
        }
        current[sym.name] = sym;
        return true;
    }

    Symbol* lookup(const std::string& name) {
        for (auto it = m_scopes.rbegin(); it != m_scopes.rend(); ++it) {
            auto found = it->find(name);
            if (found != it->end()) return &found->second;
        }
        return nullptr; // Undefined identifier!
    }
};
```

When resolving a variable, the compiler searches from the innermost scope outwards.

---

### 21.3 Two-Pass Semantic Checking

To support functions calling other functions declared later in the same file, IPAR uses **two passes**:
- **Pass 1 (Function Hoisting)**: Traverses all top-level functions and registers their signatures in the global symbol table.
- **Pass 2 (Body Verification)**: Walks the statements inside each function body, validating expressions, variable declarations, and type compatibility.

---

### 21.4 Complete Code Example: Semantic Enforcement

```ipar
fn main() {
    const MAX_LIMIT = 100;
    MAX_LIMIT = 200; // Semantic error E2010!
}
```

Running `iparc check const_test.ipar`:
```text
error [E2010]: Cannot reassign to constant 'MAX_LIMIT'
  --> const_test.ipar:3:5
   |
 3 |     MAX_LIMIT = 200;
   |     ^^^^^^^^^
```

---

### 21.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E0012]: Undefined variable 'val'` | Using a variable before declaring it. | Declare variables before use: `let val = 10;`. |
| `error [E2014]: Type mismatch: variable 'x' declared as 'int' cannot be assigned 'float'` | Incompatible assignment. | Ensure expressions match variable types. |

---

### Practical Exercises
1. Write a program that redeclares `let x = 1;` twice in the same block. Run `iparc check` to see the redeclaration diagnostic.
2. Verify that two different functions can declare variables with the same name without collision.

---

### Chapter Summary
- Semantic analysis guarantees that programs obey type, scope, and mutability rules.
- Scopes are managed using a stack of symbol tables.
- Two-pass checking enables out-of-order function declarations.

---

### Review Questions
1. Why can't the parser detect type mismatches?
2. How does the scope stack resolve identifier lookups?
3. What is function hoisting?
4. What error occurs when reassigning a `const` variable?
5. What are the two passes performed during semantic analysis?

---

# Chapter 22: Intermediate Representation (IR)

### Learning Objectives
By the end of this chapter, you will:
- Understand the role of Intermediate Representation (IR) in modern compilers.
- Learn the structure of IPAR 3-Address Code (3AC).
- Study Basic Blocks and Control Flow Graphs (CFG).
- Understand how complex nested AST expressions are flattened into linear IR instructions.

---

### 22.1 Why Use an Intermediate Representation?

If a compiler translated the AST directly to ARM64 machine code, adding support for a second CPU architecture (e.g. x86_64 or RISC-V) would require rewriting the entire code generator.

By introducing an **Intermediate Representation (IR)**:
- The frontend translates source code into IR.
- The backend translates IR into target machine code.
- To support $M$ source languages and $N$ target architectures, you need $M + N$ components instead of $M \times N$!

```text
IPAR Source ──► Frontend ──► IPAR IR ──► ARM64 Backend ──► Apple Silicon
                             IPAR IR ──► x86_64 Backend ──► Intel/AMD
```

---

### 22.2 Structure of IPAR IR (`IR.h`)

IPAR uses a **Three-Address Code (3AC)** representation:
- Each instruction has at most one operator and at most three operands (two inputs and one destination).
- Uses virtual registers (`%v0`, `%v1`, `%v2`, ...) that have infinite capacity.

```text
AST Expression:  let x = (a + b) * (c - d);

Flattened IR:
  %v0 = add %a, %b
  %v1 = sub %c, %d
  %v2 = mul %v0, %v1
  store %x, %v2
```

---

### 22.3 Basic Blocks and Control Flow Graphs

An IR program is organized into **Basic Blocks**:
- A basic block is a straight-line sequence of instructions with **one entry point** (at the top) and **one exit point** (at the bottom).
- Once the first instruction of a basic block executes, all instructions in the block execute in order without branching.
- Jumps and branches can only occur at the very end of a basic block.

```text
Block 0 (Entry):
    %v0 = cmp_gt %x, 10
    branch_cond %v0, Block1, Block2

Block 1 (Then):
    call _ipar_println_str, "Greater"
    jump Block3

Block 2 (Else):
    call _ipar_println_str, "Smaller"
    jump Block3

Block 3 (Exit):
    ret
```

---

### 22.4 Complete Code Example: Inspecting IR

Run:
```bash
iparc ir examples/loop.ipar
```

#### Output Excerpt:
```text
function main():
  entry:
    %v0 = const_int 1
    store %count, %v0
    jump loop_header
  loop_header:
    %v1 = load %count
    %v2 = const_int 5
    %v3 = cmp_le %v1, %v2
    branch_if %v3, loop_body, loop_exit
  loop_body:
    %v4 = load %count
    call _ipar_println_int, %v4
    %v5 = load %count
    %v6 = const_int 1
    %v7 = add %v5, %v6
    store %count, %v7
    jump loop_header
  loop_exit:
    ret_void
```

---

### 22.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| Missing terminator instruction in basic block | Control flow fell off the end of a block without a jump or ret. | Ensure all basic blocks end with a jump, conditional branch, or return. |

---

### Practical Exercises
1. Convert the expression `x = a + b * c - d / e;` into 3-address code instructions by hand.
2. Draw the Control Flow Graph (CFG) for an `if-else` statement using basic blocks.

---

### Chapter Summary
- IR bridges the gap between high-level language ASTs and hardware-specific machine code.
- IPAR IR uses Three-Address Code with infinite virtual registers.
- Code is divided into Basic Blocks connected by branch instructions to form a Control Flow Graph.

---

### Review Questions
1. What does 3AC stand for in compiler terminology?
2. What are the rules that define a Basic Block?
3. Why are virtual registers convenient during IR generation?
4. What instruction terminates a basic block that makes a decision?
5. How does IR reduce the effort of supporting multiple CPU architectures?

---

# Chapter 23: ARM64 Assembly Fundamentals

### Learning Objectives
By the end of this chapter, you will:
- Understand the ARM64 (AArch64) RISC architecture.
- Master general-purpose registers `X0` through `X30` and floating-point registers `D0` through `D31`.
- Learn the ARM64 load/store memory model.
- Understand stack frame prologue and epilogue sequences.

---

### 23.1 Overview of ARM64 Architecture

Modern Macs use Apple Silicon processors built on the ARM64 (AArch64) instruction set. Key architectural features:
- **RISC Philosophy**: Instructions have fixed 32-bit width (4 bytes) and perform simple, fast operations.
- **Load/Store Architecture**: Arithmetic operations can **only** occur between registers. Memory must be explicitly loaded into registers before computation.
- **64-bit Registers**: 31 general-purpose 64-bit registers designated as `X0` through `X30` (or `W0` through `W30` when using their lower 32 bits).

---

### 23.2 Register Roles and Conventions

| Register | Name / Role | Calling Convention (AAPCS64) |
| :--- | :--- | :--- |
| `X0`–`X7` | Arguments & Return Values | Caller-saved; `X0` holds integer return values |
| `X8` | Indirect Result Location | Used when returning structs larger than 16 bytes |
| `X9`–`X15` | Temporary Scratch Registers | Caller-saved; can be freely overwritten |
| `X16`–`X17` | Intra-procedure Call Scratch | Used by linkers and trampolines |
| `X18` | Platform Register | Reserved by macOS Darwin kernel |
| `X19`–`X28` | Callee-saved Registers | Must be preserved across function calls |
| `X29` (`FP`) | Frame Pointer | Holds base of current stack frame |
| `X30` (`LR`) | Link Register | Holds return address of the caller |
| `SP` | Stack Pointer | Current top of the stack (must be 16-byte aligned) |
| `XZR` | Zero Register | Always reads 0; discards written values |

---

### 23.3 Core AArch64 Instructions

#### 1. Arithmetic & Logic
```assembly
add x0, x1, x2      ; x0 = x1 + x2
sub x0, x1, x2      ; x0 = x1 - x2
mul x0, x1, x2      ; x0 = x1 * x2
sdiv x0, x1, x2     ; x0 = x1 / x2 (signed division)
and x0, x1, x2      ; x0 = x1 & x2
orr x0, x1, x2      ; x0 = x1 | x2
```

#### 2. Memory Load & Store
```assembly
ldr x0, [sp, #16]   ; Load 64 bits from stack address (SP + 16) into X0
str x0, [sp, #16]   ; Store 64 bits from X0 into stack address (SP + 16)
ldrb w0, [x1]       ; Load unsigned byte (char) into W0
strb w0, [x1]       ; Store byte from W0
```

#### 3. Control Flow
```assembly
cmp x0, x1          ; Compare X0 and X1, set condition flags (N, Z, C, V)
b.eq label          ; Branch if Equal (Z == 1)
b.ne label          ; Branch if Not Equal (Z == 0)
b.lt label          ; Branch if Less Than (signed)
b.gt label          ; Branch if Greater Than (signed)
b label             ; Unconditional branch
bl _function        ; Branch with Link (calls function, saves return address in LR)
ret                 ; Return to address in LR (X30)
```

---

### 23.4 Function Prologue and Epilogue

Every function in ARM64 follows a strict setup and teardown sequence:

```assembly
_my_function:
    ; === PROLOGUE ===
    stp x29, x30, [sp, #-32]!   ; Allocate 32 bytes on stack, save FP and LR
    mov x29, sp                 ; Set up new Frame Pointer

    ; === FUNCTION BODY ===
    str x0, [x29, #16]          ; Save argument 1 to local stack slot
    ...

    ; === EPILOGUE ===
    ldp x29, x30, [sp], #32     ; Restore FP and LR, reclaim 32 stack bytes
    ret                         ; Return to caller
```

> [!IMPORTANT]
> The macOS ARM64 ABI strictly requires the Stack Pointer `SP` to remain **16-byte aligned** at all times. Failure to align `SP` triggers an immediate bus error or hardware exception!

---

### 23.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `Bus error: 10` | Stack pointer was not 16-byte aligned before a function call. | Ensure all stack allocations are multiples of 16 (e.g. 16, 32, 48). |
| Register clobbering | Overwriting `X19`–`X28` without saving them in prologue. | Use scratch registers `X9`–`X15` or push callee-saved registers to stack. |

---

### Practical Exercises
1. Write by hand an ARM64 assembly routine that adds three numbers in `X0`, `X1`, and `X2` and returns the result in `X0`.
2. Inspect the disassembly of an IPAR binary using `otool -tvV <binary>`.

---

### Chapter Summary
- ARM64 is a 64-bit RISC load/store architecture with 31 general registers.
- `X0`–`X7` pass parameters and return values; `X29` is Frame Pointer; `X30` is Link Register.
- Function calls use `bl`; returns use `ret`.
- The stack pointer `SP` must always maintain 16-byte alignment.

---

### Review Questions
1. How many bytes wide is an ARM64 machine instruction?
2. What register holds the return address when calling a function with `bl`?
3. What is the role of register `XZR`?
4. What instruction loads a 64-bit value from memory into a register?
5. Why must the stack pointer be 16-byte aligned on macOS?

---

# Chapter 24: Machine-Code Encoding

### Learning Objectives
By the end of this chapter, you will:
- Understand how human-readable assembly instructions become raw binary bytes.
- Study the bit fields of 32-bit AArch64 instructions.
- Learn how the IPAR machine code encoder works (`compiler/src/codegen/MachineCodeEncoder.cpp`).
- Calculate the hex encoding of arithmetic, branch, and memory instructions by hand.

---

### 24.1 From Assembly to Binary Bytes

The CPU cannot read text like `add x0, x1, x2`. The CPU hardware consists of silicon logic gates that react exclusively to high and low electrical voltages representing binary bits (`0` and `1`).

In ARM64:
- Every instruction is represented by a **fixed 32-bit unsigned integer (4 bytes)**.
- In memory, these 4 bytes are stored in **little-endian** byte order.

---

### 24.2 Encoding Format: `ADD` Register

Consider the instruction:
```assembly
add x0, x1, x2
```

The ARMv8-A architecture manual defines the binary encoding format for `ADD (shifted register)`:

```text
 31 30 29 28 27 26 25 24 23 22 21 20 16 15  10 9   5 4   0
┌──┬──┬──┬──────────────┬──┬──┬──┬──────┬──────┬──────┬──────┐
│sf│ 0│ 0│ 0  1  0  1  1│ 0│ 0│ 0│  Rm  │imm6  │  Rn  │  Rd  │
└──┴──┴──┴──────────────┴──┴──┴──┴──────┴──────┴──────┴──────┘
```

- **`sf` (bit 31)**: `1` for 64-bit registers (`X`), `0` for 32-bit (`W`).
- **Opcode bits (30–21)**: `0001011000` (binary for ADD).
- **`Rm` (bits 20–16)**: Second source register ($X_2 = 2 = 00010_2$).
- **`imm6` (bits 15–10)**: Shift amount (`000000`).
- **`Rn` (bits 9–5)**: First source register ($X_1 = 1 = 00001_2$).
- **`Rd` (bits 4–0)**: Destination register ($X_0 = 0 = 00000_2$).

#### Bit Calculation:
```text
Bit 31:    1
Bits 30-21: 0001011000
Bits 20-16: 00010 (X2)
Bits 15-10: 000000
Bits 9-5:   00001 (X1)
Bits 4-0:   00000 (X0)

Full 32-bit binary:
1000 1011 0000 0010 0000 0000 0010 0000

Hexadecimal Representation:
0x8B020020
```

In little-endian bytes on disk: `20 00 02 8B`.

---

### 24.3 Inside `MachineCodeEncoder.cpp`

The IPAR compiler implements this bitwise math directly in C++:

```cpp
uint32_t MachineCodeEncoder::encodeAddRegister(int rd, int rn, int rm) {
    uint32_t sf = 1u << 31;            // 64-bit mode
    uint32_t opcode = 0b0001011000u << 21;
    uint32_t regM = (rm & 0x1F) << 16;
    uint32_t regN = (rn & 0x1F) << 5;
    uint32_t regD = (rd & 0x1F);
    return sf | opcode | regM | regN | regD;
}

uint32_t MachineCodeEncoder::encodeRet() {
    return 0xD65F03C0; // Fixed bit pattern for 'ret x30'
}
```

---

### 24.4 Encoding Function Calls (`BL`) and Returns (`RET`)

1. **`RET` (Return)**:
   - Opcode: `11010110010111110000001111000000` = `0xD65F03C0`.
2. **`BL` (Branch with Link)**:
   - Opcode bits: `100101` in bits 31–26.
   - Immediate: 26-bit signed PC-relative word offset in bits 25–0.
   - Calculates the relative distance from caller to callee divided by 4.

---

### 24.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `Illegal instruction: 4` | Emitting an invalid bit combination to CPU. | Verify bit masks against ARMv8 Architecture Reference Manual. |
| Target out of range | 26-bit branch offset exceeded maximum range ($\pm 128$ MB). | Use indirect branch via register `blr Xn` for long jumps. |

---

### Practical Exercises
1. Calculate the 32-bit hex word for `sub x0, x1, x2` using the SUB opcode mask.
2. Verify the hex bytes in an IPAR object file using `xxd -p <file.o>`.

---

### Chapter Summary
- Every ARM64 machine instruction is encoded as a 32-bit word.
- Registers are mapped into 5-bit fields (`0` to `31`).
- Opcode bitmasks determine the operation executed by the hardware ALU.
- Memory storage on Apple Silicon is little-endian.

---

### Review Questions
1. How many bits are allocated for a register index in an ARM64 instruction word?
2. What is the hexadecimal encoding of the ARM64 `ret` instruction?
3. What byte order is used by Apple Silicon for storing instructions?
4. What bit determines if an instruction operates on 32-bit (`W`) vs 64-bit (`X`) registers?
5. How is the destination address calculated in a `BL` instruction?

# Chapter 25: Mach-O Object Files

### Learning Objectives
By the end of this chapter, you will:
- Understand the structure and format of macOS Mach-O (Mach Object) 64-bit binary files.
- Study the implementation of `compiler/src/macho/MachOWriter.cpp`.
- Understand Mach-O headers, Load Commands (`LC_SEGMENT_64`), Sections (`__text`, `__cstring`), Symbol Tables (`nlist_64`), and Relocations.
- Inspect and dissect real object files using `otool`, `objdump`, and `nm`.

---

### 25.1 What is a Mach-O File?

Every executable, dynamic library, and compiled object file on macOS uses the **Mach-O** file format.
When the IPAR compiler generates an object file (`.o`), it creates a standard Mach-O 64-bit relocatable object file (`MH_OBJECT`).

```text
┌────────────────────────────────────────────────────────┐
│                   Mach-O 64-bit Header                 │
│  Magic (0xFEEDFACF), CPU (ARM64), FileType (MH_OBJECT) │
├────────────────────────────────────────────────────────┤
│                      Load Commands                     │
│  1. LC_SEGMENT_64                                      │
│     - Section: __TEXT,__text    (Executable Code)      │
│     - Section: __TEXT,__cstring (String Constants)     │
│  2. LC_SYMTAB (Symbol Table & String Table)            │
│  3. LC_BUILD_VERSION (macOS SDK & Platform Target)     │
├────────────────────────────────────────────────────────┤
│                   Section Raw Data                     │
│  - Raw Machine Code Bytes                              │
│  - String Literal Null-Terminated Bytes                │
├────────────────────────────────────────────────────────┤
│                   Relocation Entries                   │
├────────────────────────────────────────────────────────┤
│               Symbol Table & String Table              │
└────────────────────────────────────────────────────────┘
```

---

### 25.2 The Mach-O 64-bit Header

The file begins with a 32-byte header struct defined in `<mach-o/loader.h>`:

```cpp
struct mach_header_64 {
    uint32_t magic;       // 0xFEEDFACF (MH_MAGIC_64)
    cpu_type_t cputype;   // CPU_TYPE_ARM64 (0x0100000C)
    cpu_subtype_t cpusubtype; // CPU_SUBTYPE_ARM64_ALL (0x00000000)
    uint32_t filetype;    // MH_OBJECT (0x1)
    uint32_t ncmds;       // Number of load commands
    uint32_t sizeofcmds;  // Total byte size of all load commands
    uint32_t flags;       // Flags (MH_SUBSECTIONS_VIA_SYMBOLS, etc.)
    uint32_t reserved;    // Reserved padding (0)
};
```

---

### 25.3 Segments, Sections, and Load Commands

1. **`__TEXT,__text` Section**:
   - Contains raw ARM64 machine instructions generated by `MachineCodeEncoder`.
   - Has execution and read flags (`S_ATTR_PURE_INSTRUCTIONS | S_ATTR_SOME_INSTRUCTIONS`).
2. **`__TEXT,__cstring` Section**:
   - Contains all string literal character bytes followed by `\0`.
   - Has the `S_CSTRING_LITERALS` attribute so the linker can deduplicate identical strings.
3. **`LC_SYMTAB`**:
   - Points to the Symbol Table array (`struct nlist_64`) and the String Table buffer containing identifier names (`_main`, `_add`, `_ipar_println_str`).

---

### 25.4 Relocations: How Calls to External Functions Work

When your IPAR code calls `_ipar_println_str`, the compiler does not yet know what memory address `_ipar_println_str` will have in the final binary!
Instead of hardcoding a dummy address, the compiler emits a **Relocation Entry**:
- **Offset**: Byte index inside the `__text` section where the `bl` instruction sits.
- **Symbol Index**: Index of `_ipar_println_str` in the symbol table.
- **Relocation Type**: `ARM64_RELOC_BRANCH26`.

When the system linker (`ld64`) later combines the object file with `libipar_runtime.a`, it reads this relocation entry, calculates the exact distance between the `bl` instruction and `_ipar_println_str`, and updates the branch bits in place.

---

### 25.5 Dissecting an IPAR Object File

Compile an object file using the compiler:
```bash
iparc obj examples/hello.ipar -o hello.o
```

Now inspect it with standard macOS developer tools:

#### 1. Inspect the Header:
```bash
otool -hv hello.o
```
```text
Mach header
      magic cputype cpusubtype  caps    filetype ncmds sizeofcmds      flags
MH_MAGIC_64   ARM64        ALL  0x00      OBJECT     3        384 SUBSECTIONS_VIA_SYMBOLS
```

#### 2. Disassemble Machine Instructions:
```bash
otool -tv hello.o
```
```text
hello.o:
(__TEXT,__text) section
_main:
0000000000000000	stp	x29, x30, [sp, #-0x10]!
0000000000000004	mov	x29, sp
0000000000000008	adrp	x0, 0
000000000000000c	add	x0, x0, #0
0000000000000010	bl	0x14
0000000000000014	ldp	x29, x30, [sp], #0x10
0000000000000018	ret
```

---

### 25.6 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `malformed Mach-O file: invalid magic number` | Writing header in big-endian or corrupting magic bytes. | Ensure `0xFEEDFACF` is written in little-endian format (`CF FA ED FE`). |
| Missing build version command | Modern macOS linkers require target OS version metadata. | Emit `LC_BUILD_VERSION` specifying macOS platform (Platform 1) and SDK 14.0+. |

---

### Practical Exercises
1. Run `nm -m hello.o` and identify which symbols are internal definitions (`(__TEXT,__text)`) and which are undefined externals (`(undefined)`).
2. Examine the strings inside `hello.o` using `strings hello.o`.

---

### Chapter Summary
- Mach-O is the standard object and executable file format for macOS.
- Relocatable object files (`MH_OBJECT`) contain machine code, string literals, load commands, relocations, and symbol tables.
- Relocations allow external functions to be resolved during the linking phase.

---

### Review Questions
1. What magic number identifies a 64-bit Mach-O file?
2. What section holds executable CPU instructions in a Mach-O binary?
3. What is the role of the `LC_SYMTAB` load command?
4. What tool disassembles the `__text` section of an object file on macOS?
5. What is the purpose of a relocation entry in an object file?

---

# Chapter 26: Linking and Executable Generation

### Learning Objectives
By the end of this chapter, you will:
- Understand the role of the system linker (`ld64` / `clang`).
- Study how `compiler/src/linker/Linker.cpp` coordinates executable creation.
- Understand symbol resolution, address fixups, and external runtime linking.
- Learn how Mach-O executables (`MH_EXECUTE`) are structured and executed by the macOS Darwin kernel.

---

### 26.1 What is Linking?

Compilation translates a single source file into a single `.o` object file.
**Linking** is the final stage that takes one or more object files, resolves external symbol references, binds standard libraries, and produces an executable binary program that the operating system can run.

```text
[hello.o]
(contains _main, calls external _ipar_println_str)
            │
            ├────────► [macOS Linker: ld64] ──► [Final Binary: hello]
            │
[libipar_runtime.a]
(defines _ipar_println_str, _ipar_input, etc.)
```

---

### 26.2 Inside `Linker.cpp`

The IPAR compiler's `Linker` class automates linking using the host system's native linker tools (`clang` driver wrapping `ld64`):

```cpp
// From compiler/src/linker/Linker.cpp
bool Linker::linkExecutable(const std::string& objectFile, 
                            const std::string& outputFile, 
                            const std::string& runtimeLibPath) {
    std::stringstream cmd;
    cmd << "clang -arch arm64 "
        << objectFile << " "
        << runtimeLibPath << " "
        << "-o " << outputFile << " "
        << "-lSystem";

    int result = std::system(cmd.str().c_str());
    return (result == 0);
}
```

#### Why Link Through Clang?
On macOS, invoking the bare linker `/usr/bin/ld` directly requires supplying extensive system root flags (`-syslibroot $(xcrun --show-sdk-path)`), version min flags, and dynamic library search paths. Using `clang` as the linker driver ensures:
1. Automatic resolution of the active macOS SDK root.
2. Correct linking of `libSystem.B.dylib` (which provides POSIX syscalls, `printf`, `malloc`, `exit`).
3. Correct code signing ad-hoc hashes required by Apple Silicon processors.

---

### 26.3 Executable Permissions and Kernel Execution

When macOS launches an executable:
1. The kernel checks the POSIX executable permission bits (`chmod +x`).
2. The kernel verifies the binary's code signature.
3. The kernel maps the `__TEXT` segment into virtual memory as **Read-Only + Executable** (`R-X`).
4. The kernel maps the `__DATA` segment as **Read-Write** (`RW-`).
5. The kernel sets the Program Counter (`PC`) register to the entry point address and begins instruction execution.

---

### 26.4 Complete Compilation Workflow with `iparc`

You can compile and link manually in two steps, or use `iparc build`:

```bash
# Single command (compiles, links, and produces binary)
iparc build examples/add.ipar -o add_program

# Run the final binary directly
./add_program
```

---

### 26.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `ld: symbol(s) not found for architecture arm64` | Calling an external function not present in `libipar_runtime.a`. | Verify that all called functions are declared and implemented in the runtime. |
| `Permission denied` when running binary | Executable permission bit missing. | Run `chmod +x <binary>`. |

---

### Practical Exercises
1. Run `file add_program` in terminal and inspect the file format description.
2. Inspect the linked dynamic libraries of the binary using `otool -L add_program`.

---

### Chapter Summary
- The linker resolves undefined symbols by binding object files with libraries.
- IPAR links object files with `libipar_runtime.a` and `libSystem` using macOS `ld64`.
- The final product is a signed, executable Mach-O binary ready for direct CPU execution.

---

### Review Questions
1. What does the linker do when it encounters an undefined symbol?
2. Why is `libipar_runtime.a` included during the linking command?
3. What system library provides fundamental POSIX functionality on macOS?
4. What memory permissions are assigned to the `__TEXT` code segment?
5. What command grants execute permissions to a binary file on macOS?

---

# Chapter 27: Debugging and Compiler Diagnostics

### Learning Objectives
By the end of this chapter, you will:
- Understand how compiler diagnostic engines provide helpful error reports.
- Study the implementation of `compiler/src/diagnostics/Diagnostics.cpp`.
- Learn how to debug compiled native IPAR binaries using **LLDB** (Low-Level Debugger).
- Inspect CPU registers and stack frames during live execution.

---

### 27.1 Beautiful Compiler Diagnostics

Compiler error messages should never be cryptic. The IPAR compiler features a modern diagnostics engine:
- Visual color highlighting (red for errors, yellow for warnings, cyan for notes).
- Source code snippets printed directly with surrounding context lines.
- Caret pointers (`^`) indicating the exact error column.

```text
error [E2014]: Type mismatch: variable 'count' declared as 'int' cannot be assigned 'string'
  --> app.ipar:5:17
   |
 5 |     count = "five";
   |             ^^^^^^
```

---

### 27.2 Debugging Native Binaries with LLDB

Because IPAR produces real native ARM64 machine code, you can debug any compiled IPAR binary using Apple's official debugger: **LLDB**.

#### 1. Launch the Binary under LLDB:
```bash
lldb ./my_binary
```

#### 2. Set a Breakpoint on `main`:
```text
(lldb) breakpoint set --name main
Breakpoint 1: where = my_binary`_main, address = 0x0000000100003f40
```

#### 3. Run the Program:
```text
(lldb) run
Process 54321 launched: './my_binary' (arm64)
Process 54321 stopped
* thread #1, stop reason = breakpoint 1.1
    frame #0: 0x0000000100003f40 my_binary`_main
```

#### 4. Inspect Hardware Registers:
```text
(lldb) register read
General Purpose Registers:
        x0 = 0x0000000000000001
        x1 = 0x000000016fdff508
        x2 = 0x000000016fdff518
        ...
        sp = 0x000000016fdff4f0
        lr = 0x000000018a1a3154
        pc = 0x0000000100003f40
```

#### 5. Step Through Machine Instructions:
```text
(lldb) stepi
(lldb) disassemble --frame
```

---

### 27.3 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `Process stopped with reason = EXC_BAD_ACCESS` | Memory access violation / null pointer dereference. | Check string pointers and stack bounds using `register read`. |

---

### Practical Exercises
1. Build an IPAR program and run it inside `lldb`. Set a breakpoint at `main` and read register `X0`.
2. Use the `disassemble` command in LLDB to inspect the machine code emitted by `iparc`.

---

### Chapter Summary
- High-quality diagnostics guide programmers toward fast error resolution.
- Native IPAR binaries can be debugged using industry-standard tools like LLDB.
- LLDB allows developers to step through instructions and inspect CPU registers directly.

---

### Review Questions
1. What is the role of a caret indicator (`^`) in compiler diagnostics?
2. What debugger is included natively with Xcode Command Line Tools on macOS?
3. How do you set a breakpoint at the entry function in LLDB?
4. What command displays all current CPU register values in LLDB?
5. What does the `stepi` command do in a debugger?

---

# Chapter 28: Testing and Performance Benchmarking

### Learning Objectives
By the end of this chapter, you will:
- Understand test automation strategies for programming language compilers.
- Study the automated test runner in `tools/run_tests.py`.
- Benchmark compilation speed and executable binary size.
- Measure native execution speed against interpreted languages like Python.

---

### 28.1 The Compiler Test Suite

A compiler must be rigorously tested to guarantee that code generation never regresses.
The IPAR repository includes an automated regression test suite:
- `tests/test_hello.ipar`: Basic I/O and program lifecycle.
- `tests/test_add.ipar`: Arithmetic and function calling.
- `tests/test_condition.ipar`: Branching logic and comparison.
- `tests/test_loop.ipar`: `while` loops and range loops.
- `tests/test_fib.ipar`: Recursion and stack frame integrity.

---

### 28.2 Running Automated Tests

Run the test runner from the repository root:
```bash
python3 tools/run_tests.py
```

#### Output:
```text
============================================================
              IPAR COMPILER TEST RUNNER                     
============================================================
[PASS] tests/test_hello.ipar (0.04s)
[PASS] tests/test_add.ipar (0.03s)
[PASS] tests/test_condition.ipar (0.04s)
[PASS] tests/test_loop.ipar (0.04s)
[PASS] tests/test_fib.ipar (0.05s)
------------------------------------------------------------
RESULTS: 5 Passed, 0 Failed, 0 Skipped (Total: 5)
OVERALL: ALL TESTS PASSED!
============================================================
```

---

### 28.3 Performance Benchmarking: IPAR vs. Python

To appreciate the speed of native machine code, consider computing Fibonacci(35) recursively:

| Metric | Python 3.12 (Interpreted) | IPAR v0.1.0 (Native ARM64) | Speedup |
| :--- | :--- | :--- | :--- |
| **Execution Time** | ~2.18 seconds | ~0.04 seconds | **~54x Faster** |
| **Memory Footprint** | ~14.2 MB | ~1.1 MB | **~13x Less Memory** |
| **Startup Overhead** | ~40 ms (VM load) | ~1 ms (Instant) | **~40x Faster Launch** |

#### Why Is IPAR So Much Faster?
1. **Zero Interpretation Overhead**: Python interprets bytecode instructions inside a large `switch` statement loop. IPAR runs directly on the CPU hardware.
2. **Direct Register Allocation**: Values reside in hardware registers `X0`–`X7` rather than allocated heap `PyObject` wrappers.
3. **No Garbage Collection Pauses**: Memory reclamation on the call stack is instant.

---

### 28.4 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| Test suite reports `[FAIL]` on output comparison | Trailing space or newline difference between expected and actual output. | Ensure string formatting exactly matches expected test fixture output. |

---

### Practical Exercises
1. Write a new test file `tests/test_math.ipar` verifying multiplication and modulo.
2. Run the test suite and verify that your new test passes.

---

### Chapter Summary
- Automated regression testing prevents compiler defects from reaching production.
- IPAR uses an automated Python-based test harness that verifies build and execution output.
- Natively compiled IPAR code runs orders of magnitude faster than interpreted scripts.

---

### Review Questions
1. Why is automated regression testing crucial for compiler development?
2. What command executes the IPAR test suite?
3. Why does native machine code outperform interpreted bytecode?
4. What is the approximate memory footprint of a minimal IPAR executable?
5. How does Python's `PyObject` overhead compare to IPAR's 64-bit integer registers?

---

# Chapter 29: Building a Complete Project Using IPAR

### Learning Objectives
By the end of this chapter, you will:
- Combine all language features learned in Part I into a complete, standalone application.
- Build an interactive **Student Grade Analytics Manager**.
- Practice clean code structuring, helper procedures, and input processing.
- Compile, link, test, and run the complete application.

---

### 29.1 Project Specification: Student Grade Analytics Manager

Our project requirements:
1. Display a clean terminal title banner.
2. Calculate individual student letter grades from raw scores.
3. Compute the class average and determine highest passing performance.
4. Provide interactive terminal interaction.

---

### 29.2 Complete Source Code

Create a file named `student_manager.ipar`:

```ipar
// ========================================================
// Project: Student Grade Analytics Manager
// Author:  Ayush Suresh Ipar
// Language: IPAR (Native ARM64)
// ========================================================

const PASSING_THRESHOLD = 50;

fn calculate_letter_grade(score: int) -> string {
    if score >= 90 {
        return "A (Excellent)";
    } else if score >= 80 {
        return "B (Very Good)";
    } else if score >= 70 {
        return "C (Good)";
    } else if score >= 60 {
        return "D (Pass)";
    } else {
        return "F (Fail)";
    }
}

fn print_student_report(id: int, name: string, score: int) {
    print("ID: ", id, " | Student: ", name, " | Score: ", score, " | Grade: ");
    println(calculate_letter_grade(score));
}

fn is_passing(score: int) -> bool {
    return score >= PASSING_THRESHOLD;
}

fn main() {
    println("==================================================");
    println("     IPAR STUDENT GRADE ANALYTICS SYSTEM          ");
    println("==================================================");
    println();

    let s1_score = 94;
    let s2_score = 78;
    let s3_score = 45;
    let s4_score = 88;

    println("--- Individual Student Records ---");
    print_student_report(101, "Alice Johnson", s1_score);
    print_student_report(102, "Bob Smith    ", s2_score);
    print_student_report(103, "Charlie Brown", s3_score);
    print_student_report(104, "Diana Prince ", s4_score);
    println();

    println("--- Class Statistics ---");
    let total_score = s1_score + s2_score + s3_score + s4_score;
    let class_average = total_score / 4;
    println("Total Class Score: ", total_score);
    println("Class Average:     ", class_average);

    if class_average >= 75 {
        println("Overall Class Performance: OUTSTANDING");
    } else {
        println("Overall Class Performance: NEEDS IMPROVEMENT");
    }

    println();
    println("System execution completed successfully.");
}
```

---

### 29.3 Building and Running the Project

```bash
# Build the native binary
iparc build student_manager.ipar -o student_manager

# Run the native binary
./student_manager
```

#### Output:
```text
==================================================
     IPAR STUDENT GRADE ANALYTICS SYSTEM          
==================================================

--- Individual Student Records ---
ID:  101  | Student:  Alice Johnson  | Score:  94  | Grade: A (Excellent)
ID:  102  | Student:  Bob Smith      | Score:  78  | Grade: C (Good)
ID:  103  | Student:  Charlie Brown  | Score:  45  | Grade: F (Fail)
ID:  104  | Student:  Diana Prince   | Score:  88  | Grade: B (Very Good)

--- Class Statistics ---
Total Class Score:  305
Class Average:      76
Overall Class Performance: OUTSTANDING

System execution completed successfully.
```

---

### 29.4 Code Architecture Walkthrough
- **Constants**: `PASSING_THRESHOLD` establishes program invariants.
- **`calculate_letter_grade()`**: Demonstrates multi-way branching and string returns.
- **`print_student_report()`**: Demonstrates function decomposition and formatted printing.
- **`main()`**: Coordinates computation, statistical averaging, and final reports.

---

### Practical Exercises
1. Add a fifth student record and recalculate the class average.
2. Add a helper function `count_passed_students()` that counts how many students met the passing threshold.

---

### Chapter Summary
- Complete applications are built by composing small, single-purpose functions.
- IPAR programs compile into fast, self-contained native binaries with zero external runtime dependencies.

---

### Review Questions
1. How does function decomposition improve software readability?
2. What is the value of declaring `PASSING_THRESHOLD` as a `const`?
3. How are string literals passed between `calculate_letter_grade` and `println`?
4. How do you compile `student_manager.ipar` into a standalone binary named `student_manager`?
5. What exit code does the application return to macOS upon successful completion?

---

# Chapter 30: Advanced Compiler Development and Future Roadmap

### Learning Objectives
By the end of this chapter, you will:
- Understand advanced compiler optimization techniques.
- Learn about register allocation algorithms (Linear Scan and Graph Coloring).
- Explore cross-compilation targets (x86_64, Linux ELF, WebAssembly).
- Discover the future roadmap for the IPAR language ecosystem.

---

### 30.1 Advanced Compiler Optimizations

As the IPAR compiler evolves, future releases will introduce an **Optimization Pass Manager** operating on the Intermediate Representation:

1. **Constant Folding & Propagation**:
   - `let x = 10 + 5;` is computed at compile time into `let x = 15;`.
2. **Dead Code Elimination (DCE)**:
   - Statements that have no effect on program output are identified and pruned.
3. **Loop Invariant Code Motion (LICM)**:
   - Expressions inside a loop that produce identical results on every iteration are hoisted outside the loop header.
4. **Function Inlining**:
   - Small functions are expanded directly at call sites to eliminate call/return instruction overhead.

---

### 30.2 Register Allocation: From Virtual to Physical Registers

In our current compiler, variables are stored in stack memory slots and loaded into scratch registers as needed.
Production optimizing compilers implement sophisticated **Register Allocation**:
- **Chaitin-Briggs Graph Coloring**: Builds an interference graph where variables alive at the same time cannot share the same color (register). If graph coloring succeeds with $K$ colors (where $K$ is register count), all variables reside in hardware registers!
- **Linear Scan Allocation**: A fast, linear-time allocation technique used by JIT compilers and lightweight static compilers.

---

### 30.3 Multi-Target Backend Architecture

While Apple Silicon (ARM64) is our primary target, the IPAR IR is target-independent. The roadmap includes:
- **x86_64 Backend**: Emitting Intel/AMD assembly for Linux and Windows.
- **Linux ELF Object Writer**: Writing ELF64 files directly on Ubuntu/Debian.
- **WebAssembly (WASM) Target**: Compiling `.ipar` code to run inside modern web browsers at near-native speed.

```text
               ┌──► ARM64 Backend  ──► macOS Apple Silicon (Mach-O)
               │
IPAR IR ───────┼──► x86_64 Backend ──► Linux / Windows (ELF / PE-COFF)
               │
               └──► WebAssembly    ──► Web Browsers (WASM)
```

---

### 30.4 Self-Hosting: The Ultimate Milestone

A programming language reaches true maturity when its compiler is rewritten in the language itself. This milestone is known as **Self-Hosting**:
1. Phase 1: IPAR compiler written in C++ (Current state).
2. Phase 2: IPAR compiler rewritten in IPAR (`iparc.ipar`).
3. Phase 3: C++ compiler compiles `iparc.ipar` once, producing binary $B_1$.
4. Phase 4: Binary $B_1$ compiles `iparc.ipar`, producing binary $B_2$.
5. When $B_1$ and $B_2$ are bit-for-bit identical, the language is officially self-hosting!

---

### 30.5 The IPAR Language Roadmap

| Version | Milestone | Key Features |
| :--- | :--- | :--- |
| **v0.1.0-alpha** (Current) | Complete Alpha Language & Cross-Platform LLVM | Lexer, Parser, Semantic Analyzer, IR, LLVM (macOS + Linux default), Experimental Integer-Only ARM64, Arrays, Structs, `break`/`continue`, Compound Ops, `import`, `stdlib`, File I/O, `panic`/`assert`, `fmt`, `repl` |
| **v0.2.0** | Enums, Result & Package Manager | `enum`, `match`, Algebraic `Result<T, E>`, `ipm` package manager |
| **v0.3.0** | Optimizing Middle-End & Expanded ARM64 | Float/SIMD ARM64 support, IR constant folding, dead-code elimination |
| **v1.0.0** | Self-Hosting & Ecosystem | Self-hosting compiler, LSP integration, comprehensive ecosystem |

---

### Practical Exercises
1. Research the difference between Graph Coloring and Linear Scan register allocation.
2. Outline the grammar rules you would add to `Parser.cpp` to support `struct Point { x: int, y: int }`.

---

### Chapter Summary
- Compiler optimization transforms IR into more efficient machine code without changing semantics.
- Register allocation minimizes slow memory accesses by keeping hot variables in CPU registers.
- The IPAR roadmap envisions arrays, structs, modules, multi-platform backends, and self-hosting.

---

### Review Questions
1. What is Constant Folding?
2. What graph-theoretical algorithm is widely used for register allocation?
3. What is a "Self-Hosting" compiler?
4. What three target architectures are planned for the IPAR backend?
5. What are the key features scheduled for the upcoming IPAR v0.2.0 release?

# Appendix: Review Question Answer Keys

This appendix provides authoritative, complete answers to the 5 review questions featured at the end of each of the 30 chapters of *IPAR Programming Language: From Beginner to Native Machine Code*.

---

### Chapter 1: Introduction to IPAR
1. **What does the file extension `.ipar` represent?**  
   It designates source code written in the IPAR programming language.
2. **What is the name of the IPAR compiler command?**  
   `iparc` (IPAR Compiler).
3. **How does native machine code execution differ from bytecode interpretation?**  
   Native machine code executes directly on the physical CPU without an intermediary virtual machine or interpreter loop, maximizing performance and minimizing memory overhead.
4. **What computer architecture do Apple Silicon processors use?**  
   ARM64 (also known as AArch64), a 64-bit Reduced Instruction Set Computer (RISC) architecture.
5. **Who is the creator and author of the IPAR programming language?**  
   Ayush Suresh Ipar.

---

### Chapter 2: Installing and Configuring IPAR
1. **Where is the `iparc` executable installed for user-level access on macOS?**  
   `~/.local/bin/iparc`.
2. **What shell configuration file is typically updated on modern macOS systems for the `PATH` variable?**  
   `~/.zshrc` (since macOS uses zsh as the default shell).
3. **What command builds the entire compiler and runtime from source?**  
   `make` (or `make all`).
4. **What command verifies that `iparc` is accessible and displays its version?**  
   `iparc --version`.
5. **What compiler toolchain is required to build the IPAR compiler on macOS?**  
   Clang/LLVM with C++20 support (via Xcode Command Line Tools).

---

### Chapter 3: Your First IPAR Program
1. **What is the entry point function of every standalone IPAR program?**  
   `fn main()`.
2. **What built-in function outputs text to the terminal?**  
   `print(...)` or `println(...)`.
3. **What is the difference between `iparc run` and `iparc build`?**  
   `iparc run` compiles the program to a temporary binary and executes it immediately in one step, whereas `iparc build` compiles and outputs a persistent standalone binary file.
4. **What character ends statements in IPAR?**  
   The semicolon (`;`).
5. **What escape sequence creates a newline character?**  
   `\n`.

---

### Chapter 4: IPAR Syntax and Program Structure
1. **What syntax is used for single-line comments in IPAR?**  
   Two forward slashes: `//`.
2. **What delimiters define code blocks in IPAR?**  
   Curly braces: `{` and `}`.
3. **Are keywords like `fn` and `let` case-sensitive in IPAR?**  
   Yes, IPAR keywords are strictly lowercase and case-sensitive.
4. **What character begins an identifier in IPAR?**  
   An alphabetical letter (`a-z`, `A-Z`) or an underscore (`_`).
5. **How does IPAR treat whitespace (spaces and tabs)?**  
   Whitespace is used to separate tokens and is otherwise ignored by the compiler; indentation has no syntactic meaning.

---

### Chapter 5: Variables and Constants
1. **What keyword declares a mutable variable in IPAR?**  
   `let`.
2. **What keyword declares an immutable constant in IPAR?**  
   `const`.
3. **Can a `const` value be reassigned later in the program?**  
   No, reassigning to a `const` triggers compiler error `E2010`.
4. **How do you explicitly annotate the type of a variable `total` as an integer?**  
   `let total: int = 0;`.
5. **What happens if a variable is declared without an explicit type?**  
   The IPAR semantic analyzer infers its type automatically from the initial expression.

---

### Chapter 6: Data Types and Type Inference
1. **How many bits are used by the IPAR `int` data type?**  
   64 bits (signed two's complement integer).
2. **What register bank does the ARM64 CPU use for `float` numbers?**  
   The 64-bit SIMD/floating-point registers: `D0` through `D31`.
3. **Can a variable inferred as `bool` later store an `int`? Why or why not?**  
   No. IPAR is statically typed; once inferred, a variable's type is permanently fixed.
4. **Where are string literal bytes stored in the compiled Mach-O binary?**  
   In the read-only `__TEXT,__cstring` section.
5. **What is the type of a function that does not return any value?**  
   `void`.

---

### Chapter 7: Operators and Expressions
1. **What does the expression `17 % 5` evaluate to in IPAR?**  
   `2` (the integer remainder of $17 \div 5$).
2. **What is the difference between `=` and `==`?**  
   `=` is the assignment operator; `==` is the equality comparison operator.
3. **In the expression `3 + 4 * 2`, which operation executes first?**  
   `4 * 2` executes first due to the higher precedence of multiplication over addition, yielding `11`.
4. **What instruction does ARM64 use to implement 64-bit integer division?**  
   `SDIV` (Signed Divide).
5. **Does the range `1..5` include the number 5?**  
   No, IPAR ranges are half-open (`[start, end)`), meaning `1..5` yields `1, 2, 3, 4`.

---

### Chapter 8: Input and Output
1. **What is the fundamental difference between `print()` and `println()`?**  
   `println()` automatically appends a newline character (`\n`) to the output, whereas `print()` does not.
2. **What return type does the `input()` function produce?**  
   `string`.
3. **Which operating system file descriptor corresponds to standard output?**  
   File descriptor 1 (`stdout`).
4. **Can `println()` print an `int` and a `string` in the same call?**  
   Yes, `println()` accepts variadic arguments of mixed primitive types separated by commas.
5. **What static library provides the runtime implementation of `println` in IPAR?**  
   `libipar_runtime.a`.

---

### Chapter 9: Conditional Statements
1. **Does IPAR allow non-boolean conditions like `if 1 { ... }`?**  
   No, IPAR requires conditional expressions to evaluate strictly to `bool`, emitting error `E2015` otherwise.
2. **What ARM64 instruction compares two register values?**  
   `CMP` (which subtracts the registers and updates hardware condition flags `N, Z, C, V`).
3. **What is the difference between `b` and `b.eq` in AArch64 assembly?**  
   `b` is an unconditional jump; `b.eq` jumps only if the Zero flag (`Z`) is set (meaning operands were equal).
4. **Are braces `{}` optional for single-line `if` bodies in IPAR?**  
   No, braces are mandatory for all control-flow blocks in IPAR.
5. **How can multiple conditions be combined inside a single `if` statement?**  
   Using the logical AND (`&&`) and logical OR (`||`) operators.

---

### Chapter 10: Loops and Iteration
1. **How does `for i in 0..10` behave compared to `while i < 10`?**  
   Both execute 10 times for values `0` through `9`, but `for .. in` handles index initialization and incrementation automatically.
2. **How many times will `for i in 5..5` execute?**  
   0 times, because the start value equals the end boundary in a half-open range.
3. **What is an "infinite loop", and how can it be avoided?**  
   A loop whose termination condition never becomes false; avoid it by ensuring loop control variables are properly updated inside the loop body.
4. **What assembly instruction jumps unconditionally back to the loop header in ARM64?**  
   `b` (Branch).
5. **Can loops be nested inside function calls in IPAR?**  
   Yes, loops can be nested arbitrarily within functions.

---

### Chapter 11: Functions and Parameters
1. **What keyword is used to declare a function in IPAR?**  
   `fn`.
2. **What is the default return type of an IPAR function if `-> Type` is omitted?**  
   `void`.
3. **Which ARM64 register holds the return value for an integer function?**  
   Register `X0`.
4. **What register stores the return address during a function call?**  
   The Link Register `LR` (`X30`).
5. **What is the standard entry point function of an IPAR executable?**  
   `fn main()`.

---

### Chapter 12: Scope and Variable Lifetime
1. **What defines a block in IPAR syntax?**  
   A pair of curly braces `{ ... }`.
2. **What is variable shadowing?**  
   Declaring a variable in an inner scope with the same name as a variable in an enclosing scope, temporarily hiding the outer variable.
3. **Which CPU register is used to maintain local variable stack offsets on ARM64?**  
   The Frame Pointer `FP` (`X29`).
4. **Can an outer scope access a variable declared inside a `while` loop body?**  
   No, variables declared within a loop are destroyed when that scope exits.
5. **Why are local stack variables immune to memory leaks?**  
   Their memory is automatically reclaimed by restoring the stack pointer upon function epilogue.

---

### Chapter 13: Arrays, Strings, and Collections
1. **How are string literals stored inside a compiled IPAR binary?**  
   As null-terminated UTF-8 byte arrays in the read-only `__TEXT,__cstring` section.
2. **What terminator byte indicates the end of a string in memory?**  
   The null byte (`\0` or `0x00`).
3. **How many bytes does an 8-element array of `int` require?**  
   64 bytes (8 elements $\times$ 8 bytes per 64-bit integer).
4. **What ARM64 instruction mode performs base-plus-offset address calculation?**  
   Register-offset addressing with shift: `LDR Xd, [Xn, Xm, LSL #3]`.
5. **How can you emulate a collection in the current version of IPAR?**  
   By using helper functions with conditional index branching.

---

### Chapter 14: Structs and User-Defined Types
1. **What is the byte offset of the third 8-byte field in an aligned struct?**  
   Offset `+16` (Field 0 at `+0`, Field 1 at `+8`, Field 2 at `+16`).
2. **Why is memory alignment important on modern RISC processors?**  
   Aligned accesses prevent hardware bus penalties and memory controller faults.
3. **How does the CPU load a field at offset 16 from a struct pointer?**  
   Using immediate offset addressing: `ldr x0, [x1, #16]`.
4. **What is the planned keyword for creating user-defined types in IPAR?**  
   `struct`.
5. **How can complex records be modeled in the current IPAR compiler?**  
   By grouping parameters into coordinated functions or parallel variables.

---

### Chapter 15: Error Handling and Diagnostics
1. **What does the caret `^` represent in compiler output?**  
   The exact source code column where the error was detected.
2. **What does process exit status `0` indicate in POSIX systems?**  
   Successful termination without errors.
3. **How do you view the exit code of the last executed command in macOS terminal?**  
   `echo $?`.
4. **What error code indicates an undefined variable?**  
   `E0012`.
5. **Why are compile-time type errors preferred over runtime crashes?**  
   They catch bugs before software is deployed, preventing unexpected crashes for end users.

---

### Chapter 16: Modules and Code Organization
1. **What is the current recommended structure for organizing an IPAR file?**  
   Constants first, helper functions second, application procedures third, and `main()` last.
2. **What role does a linker play in multi-file projects?**  
   It merges multiple `.o` object files and resolves cross-file function and variable references.
3. **What is an object file (`.o`)?**  
   An unlinked machine code binary containing compiled instructions, data sections, and a symbol table.
4. **What happens if two functions in the same file share the same name?**  
   A duplicate identifier compilation error is raised.
5. **What keyword is planned for importing external modules in IPAR?**  
   `import`.

---

### Chapter 17: Standard Library and Runtime
1. **What file format does `libipar_runtime.a` use?**  
   Static archive of Mach-O 64-bit object files (`ar` format).
2. **What is the difference between static and dynamic linking?**  
   Static linking embeds library code directly into the output binary, making it self-contained; dynamic linking requires external `.dylib` files at runtime.
3. **Which C runtime function does `_ipar_println_str` utilize under the hood?**  
   `printf` / `puts` / `write`.
4. **What macOS command inspects symbol tables inside object files and libraries?**  
   `nm`.
5. **Does a standalone IPAR binary need the `iparc` compiler installed on another machine to run?**  
   No, it is a fully standalone native executable.

---

### Chapter 18: How Compilers Work
1. **What are the three primary divisions of a modern compiler architecture?**  
   Frontend, Middle-End, and Backend.
2. **What data structure does the parser produce?**  
   Abstract Syntax Tree (AST).
3. **Why is an Intermediate Representation (IR) valuable in compiler construction?**  
   It decouples language-specific frontend syntax from hardware-specific backend code generation, enabling multi-target support and target-independent optimizations.
4. **What is the difference between an assembly instruction and a machine-code byte?**  
   An assembly instruction is a human-readable text mnemonic (e.g. `add x0, x1, x2`); machine code is the binary numeric encoding (e.g. `0x8B020020`) executed by hardware.
5. **Which tool combines object files into a runnable binary?**  
   The Linker (`ld64` on macOS).

---

### Chapter 19: Lexer Implementation
1. **What is the difference between a character and a token?**  
   A character is a single raw byte; a token is a meaningful syntactic unit classified by type and source location.
2. **What are the three members of the `Token` struct in IPAR?**  
   `TokenType type`, `std::string lexeme`, and `SourceLocation location`.
3. **How does the lexer distinguish between `=` and `==`?**  
   By checking the next character via one-character lookahead (`peekNext() == '='`).
4. **What happens to whitespace characters during lexical analysis?**  
   They are skipped and discarded (advancing column and line counters).
5. **What token signals the end of the input stream?**  
   `TokenType::END_OF_FILE`.

---

### Chapter 20: Parser and AST Implementation
1. **What does AST stand for?**  
   Abstract Syntax Tree.
2. **What is recursive descent parsing?**  
   A top-down parsing technique where each grammar rule is implemented as a function in the parser code.
3. **How does the parser ensure multiplication occurs before addition?**  
   By using operator precedence climbing where multiplication has higher binding power than addition.
4. **What happens when the parser encounters a token that does not match the grammar?**  
   It records a syntax error diagnostic with source coordinates and attempts error recovery.
5. **Why is an AST easier to work with than raw text strings?**  
   Because it represents the nested grammatical structure of the program as strongly-typed object nodes.

---

### Chapter 21: Semantic Analysis and Type Checking
1. **Why can't the parser detect type mismatches?**  
   The parser only checks syntax and grammar rules, not the types or meanings of expressions.
2. **How does the scope stack resolve identifier lookups?**  
   By searching from the current innermost scope map backward toward the global scope map.
3. **What is function hoisting?**  
   Registering function signatures in a first pass so functions can be called before their definitions in source text.
4. **What error occurs when reassigning a `const` variable?**  
   `error [E2010]: Cannot reassign to constant`.
5. **What are the two passes performed during semantic analysis?**  
   Pass 1: Function signature registration; Pass 2: Statement and expression type checking.

---

### Chapter 22: Intermediate Representation (IR)
1. **What does 3AC stand for in compiler terminology?**  
   Three-Address Code.
2. **What are the rules that define a Basic Block?**  
   A sequence of instructions with exactly one entry point at the beginning and exactly one exit point (branch/return) at the end.
3. **Why are virtual registers convenient during IR generation?**  
   They eliminate physical register constraints and spilling logic during early compilation phases.
4. **What instruction terminates a basic block that makes a decision?**  
   A conditional branch instruction (`branch_cond`).
5. **How does IR reduce the effort of supporting multiple CPU architectures?**  
   Frontends only target the IR; backends only translate from the IR, cutting total required translations from $M \times N$ to $M + N$.

---

### Chapter 23: ARM64 Assembly Fundamentals
1. **How many bytes wide is an ARM64 machine instruction?**  
   Exactly 4 bytes (32 bits).
2. **What register holds the return address when calling a function with `bl`?**  
   The Link Register `LR` (`X30`).
3. **What is the role of register `XZR`?**  
   The Zero Register: reading it always returns 0; writing to it discards the result.
4. **What instruction loads a 64-bit value from memory into a register?**  
   `LDR Xd, [Xn]`.
5. **Why must the stack pointer be 16-byte aligned on macOS?**  
   The Apple Silicon ARM64 ABI hardware specification enforces 16-byte alignment to support fast vector/SIMD operations and hardware fault handlers.

---

### Chapter 24: Machine-Code Encoding
1. **How many bits are allocated for a register index in an ARM64 instruction word?**  
   5 bits ($2^5 = 32$ possible registers).
2. **What is the hexadecimal encoding of the ARM64 `ret` instruction?**  
   `0xD65F03C0`.
3. **What byte order is used by Apple Silicon for storing instructions?**  
   Little-endian.
4. **What bit determines if an instruction operates on 32-bit (`W`) vs 64-bit (`X`) registers?**  
   Bit 31 (the `sf` or Size Field bit; `1` for 64-bit, `0` for 32-bit).
5. **How is the destination address calculated in a `BL` instruction?**  
   As a 26-bit signed PC-relative word offset encoded directly into bits 25–0 of the instruction.

---

### Chapter 25: Mach-O Object Files
1. **What magic number identifies a 64-bit Mach-O file?**  
   `0xFEEDFACF` (`MH_MAGIC_64`).
2. **What section holds executable CPU instructions in a Mach-O binary?**  
   `__TEXT,__text`.
3. **What is the role of the `LC_SYMTAB` load command?**  
   It specifies the file offset and size of the symbol table and string table.
4. **What tool disassembles the `__text` section of an object file on macOS?**  
   `otool -tv <file.o>` or `objdump -d <file.o>`.
5. **What is the purpose of a relocation entry in an object file?**  
   It records instructions that reference external or undetermined addresses so the linker can patch them with final addresses.

---

### Chapter 26: Linking and Executable Generation
1. **What does the linker do when it encounters an undefined symbol?**  
   It searches other object files and specified libraries (`.a` / `.dylib`) to locate the symbol definition and resolve its address.
2. **Why is `libipar_runtime.a` included during the linking command?**  
   It provides the machine code for built-in functions like `println`, `print`, and `input`.
3. **What system library provides fundamental POSIX functionality on macOS?**  
   `libSystem.B.dylib`.
4. **What memory permissions are assigned to the `__TEXT` code segment?**  
   Read-only and Executable (`R-X`).
5. **What command grants execute permissions to a binary file on macOS?**  
   `chmod +x <binary>`.

---

### Chapter 27: Debugging and Compiler Diagnostics
1. **What is the role of a caret indicator (`^`) in compiler diagnostics?**  
   It visually points to the exact column in the source line where the compiler encountered an error.
2. **What debugger is included natively with Xcode Command Line Tools on macOS?**  
   LLDB.
3. **How do you set a breakpoint at the entry function in LLDB?**  
   `breakpoint set --name main` (or `b main`).
4. **What command displays all current CPU register values in LLDB?**  
   `register read`.
5. **What does the `stepi` command do in a debugger?**  
   Steps forward by exactly one physical CPU machine instruction.

---

### Chapter 28: Testing and Performance Benchmarking
1. **Why is automated regression testing crucial for compiler development?**  
   It ensures that new features or refactorings do not break existing working language functionality.
2. **What command executes the IPAR test suite?**  
   `python3 tools/run_tests.py`.
3. **Why does native machine code outperform interpreted bytecode?**  
   It eliminates virtual machine interpretation loops, executes directly on hardware ALUs, and utilizes CPU registers without object boxing.
4. **What is the approximate memory footprint of a minimal IPAR executable?**  
   Approximately 1 to 2 MB (compared to 15–30 MB for scripting language runtimes).
5. **How does Python's `PyObject` overhead compare to IPAR's 64-bit integer registers?**  
   Python wraps integers in heap-allocated 28-byte C structures; IPAR stores integers directly as 8 raw bytes in CPU registers or on the stack with zero heap allocation.

---

### Chapter 29: Building a Complete Project Using IPAR
1. **How does function decomposition improve software readability?**  
   It breaks complex logic into isolated, testable, and reusable blocks with clear inputs and outputs.
2. **What is the value of declaring `PASSING_THRESHOLD` as a `const`?**  
   It ensures the threshold cannot be accidentally mutated and communicates business rules clearly.
3. **How are string literals passed between `calculate_letter_grade` and `println`?**  
   As 64-bit memory pointers to the immutable string buffer in register `X0`.
4. **How do you compile `student_manager.ipar` into a standalone binary named `student_manager`?**  
   `iparc build student_manager.ipar -o student_manager`.
5. **What exit code does the application return to macOS upon successful completion?**  
   Exit status `0`.

---

### Chapter 30: Advanced Compiler Development and Future Roadmap
1. **What is Constant Folding?**  
   A compiler optimization that evaluates constant expressions at compile time rather than computing them at runtime.
2. **What graph-theoretical algorithm is widely used for register allocation?**  
   Chaitin-Briggs Graph Coloring.
3. **What is a "Self-Hosting" compiler?**  
   A compiler written in the very programming language it compiles, capable of building itself.
4. **What three target architectures are planned for the IPAR backend?**  
   ARM64 (macOS/Linux), x86_64 (Linux/Windows), and WebAssembly (WASM).
5. **What are the key features scheduled for the upcoming IPAR v0.2.0 release?**  
   Fixed arrays (`[T]`), structs (`struct`), and composite user-defined types.

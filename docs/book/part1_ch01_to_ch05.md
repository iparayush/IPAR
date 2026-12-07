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

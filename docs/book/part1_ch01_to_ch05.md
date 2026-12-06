# Part I: The IPAR Programming Language

---

# Chapter 1: Introduction to IPAR

### Learning Objectives
By the end of this chapter, you will:
- Understand what the IPAR programming language is and why it was created.
- Comprehend the critical difference between interpreted, transpiled, and natively compiled languages.
- Discover the high-level roadmap of how IPAR translates human-written code into CPU instructions.
- Learn why Apple Silicon (ARM64) was selected as the first native compilation target.

---

### 1.1 What is IPAR?

**IPAR** is a modern, statically typed, natively compiled systems programming language designed from the ground up by Ayush Suresh Ipar. 

In today’s computing world, languages often lean towards one of two extremes:
1. **High-level scripting languages** (Python, JavaScript): Easy to read, but slow because they rely on interpreters or just-in-time (JIT) virtual machines that add heavy memory and CPU overhead.
2. **Traditional systems languages** (C, C++): Blazing fast, but burdened by decades of legacy syntax, confusing header files, unsafe defaults, and complex tooling.

IPAR was designed to provide the best of both worlds:
- A clean, concise syntax that reads like modern high-level code.
- Direct compilation to native machine instructions for maximum hardware performance.
- Absolute transparency into how the compiler operates under the hood.

---

### 1.2 Interpreted vs. Transpiled vs. Native Compiled

To appreciate IPAR, it is vital to understand how computers run programs:

```text
Interpreted Language (e.g. Python):
Source Code ──► Interpreter Virtual Machine ──► Slow Emulated Execution

Transpiled Language:
Source Code ──► Generates C / JS ──► Secondary Compiler ──► Executable

Native Compiled Language (IPAR):
IPAR Code (*.ipar) ──► IPAR Compiler (iparc) ──► Machine Code Binary (Mach-O) ──► Direct CPU Execution
```

When you compile an IPAR program with `iparc`, the compiler does not call Python, does not generate C code behind your back, and does not run a bytecode virtual machine. It encodes real **AArch64 machine instructions** directly into a macOS **Mach-O** binary. The CPU runs your program directly on the bare metal.

---

### 1.3 Why Target Apple Silicon ARM64?

Modern Apple Silicon processors (M1, M2, M3, M4) use the **ARM64 (AArch64)** architecture. ARM64 is a modern **RISC (Reduced Instruction Set Computer)** architecture characterized by:
- Fixed 32-bit instruction lengths (every instruction is exactly 4 bytes).
- 31 general-purpose 64-bit registers (`X0` through `X30`).
- Extreme energy efficiency and industry-leading IPC (instructions per clock).

By targeting ARM64 first, IPAR aligns with the state of the art in modern computing hardware.

---

### 1.4 Code Example

Here is a preview of what IPAR source code looks like:

```ipar
fn main() {
    print("Welcome to IPAR!\n");
}
```

---

### 1.5 Common Errors & Solutions

| Pitfall | Cause | Solution |
| :--- | :--- | :--- |
| Expecting Python-style indentation | IPAR uses braces `{}` for code blocks, not indentation. | Always wrap function bodies and blocks inside `{ ... }`. |
| Omitting the `main()` function | IPAR standalone executables require a `main` entry point. | Ensure your program defines `fn main() { ... }`. |

---

### Practical Exercises
1. Write on a piece of paper the 3 major differences between an interpreted script and a native binary.
2. Check your Mac’s architecture in the terminal by typing `uname -m`. Confirm that it returns `arm64`.

---

### Chapter Summary
- IPAR is a native compiled programming language created by Ayush Suresh Ipar.
- IPAR source files end with the `.ipar` extension and are compiled using the `iparc` command-line compiler.
- Native compilation means the compiler generates machine instructions directly for the physical CPU.
- The initial target platform is macOS Apple Silicon (ARM64).

---

### Review Questions
1. What does the file extension `.ipar` represent?
2. What is the name of the IPAR compiler command?
3. How does native machine code execution differ from bytecode interpretation?
4. What computer architecture do Apple Silicon processors use?
5. What is the required entry point function in an IPAR program?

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

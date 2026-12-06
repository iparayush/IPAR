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
- Understand how strings are stored and manipulated in IPAR.
- Learn the difference between string literals, pointer addresses, and character data.
- Explore the **Planned Feature** specification for fixed arrays and slices (`[T]`).
- Learn how collection memory is laid out in native machine code.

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

### 13.3 Planned Feature: Arrays and Slices (`[T]`)

> [!NOTE]
> **Status: Planned Feature (Roadmap for v0.2.0)**  
> The following syntax is part of the approved IPAR language design specification and is currently being added to the compiler pipeline.

In upcoming releases of IPAR, fixed-size arrays and dynamically sized slices will be declared using bracket syntax:

```ipar
// PLANNED FEATURE PREVIEW:
fn main() {
    let numbers: [int; 5] = [10, 20, 30, 40, 50];
    println("First element:", numbers[0]);

    for val in numbers {
        println("Item:", val);
    }
}
```

#### Memory Layout of Arrays:
An array of 5 `int` values occupies a contiguous 40-byte block in memory (5 elements $\times$ 8 bytes):

```text
Base Address (SP + 0):   [ Element 0: 10 ] (8 bytes)
Base Address (SP + 8):   [ Element 1: 20 ] (8 bytes)
Base Address (SP + 16):  [ Element 2: 30 ] (8 bytes)
Base Address (SP + 24):  [ Element 3: 40 ] (8 bytes)
Base Address (SP + 32):  [ Element 4: 50 ] (8 bytes)
```

Accessing `numbers[i]` translates into base-plus-offset addressing:  
`LDR X0, [X1, X2, LSL #3]` (Load from address $X_1 + (X_2 \times 8)$).

---

### 13.4 Practical Workaround in Current IPAR

Until arrays are finalized in the compiler, multi-element processing can be cleanly modeled using functions and iteration:

```ipar
fn get_student_score(id: int) -> int {
    if id == 1 { return 95; }
    if id == 2 { return 82; }
    if id == 3 { return 78; }
    return 0;
}

fn main() {
    for student_id in 1..4 {
        println("Student", student_id, "Score:", get_student_score(student_id));
    }
}
```

---

### 13.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E1005]: Unexpected token '['` | Attempting to use unreleased array syntax in current compiler. | Use functions or variables while arrays are marked as Planned. |
| Unterminated string literal | Forgetting closing quote `"`. | Ensure all string literals have matching opening and closing double quotes. |

---

### Practical Exercises
1. Create a program that prints a multi-line formatted string using newline escape characters `\n`.
2. Model a lookup table of country codes to telephone prefixes using an IPAR function.

---

### Chapter Summary
- `string` is a 64-bit pointer pointing to null-terminated UTF-8 byte buffers.
- String literals reside in the read-only `__TEXT,__cstring` section of Mach-O binaries.
- Arrays (`[T]`) are a planned feature with contiguous memory layout and $O(1)$ indexing.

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

### 14.2 Planned Feature: Struct Declaration

> [!NOTE]
> **Status: Planned Feature (Roadmap for v0.2.0)**  
> Structs are specified in `LANGUAGE_SPEC.md` and scheduled for compiler inclusion.

The planned IPAR struct syntax is clean and familiar:

```ipar
// PLANNED FEATURE PREVIEW:
struct Point {
    x: int,
    y: int,
}

struct Student {
    id: int,
    name: string,
    gpa: float,
}

fn main() {
    let p = Point { x: 10, y: 20 };
    println("Point x:", p.x);
    println("Point y:", p.y);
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
| `error [E1001]: Unexpected keyword 'struct'` | Attempting to compile `struct` before release of v0.2.0. | Use separate typed variables or helper functions. |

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
- Read and understand IPAR error codes (`E0001` through `E2021`).
- Understand how process exit codes communicate success or failure to the operating system.
- Explore the **Planned Feature** specification for language-level error handling.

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

### 15.3 Process Exit Codes: `ipar_exit()`

At the operating system level, an executable returns an integer exit code to the shell:
- `0`: Success / normal termination.
- Non-zero (`1`–`255`): An error occurred.

IPAR provides `ipar_exit(code: int)` to exit immediately with a specific status:

```ipar
fn main() {
    let status = 1;
    if status != 0 {
        println("Critical failure. Exiting...");
        ipar_exit(1);
    }
    println("This line will never run.");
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
- Understand single-file compilation in the current IPAR compiler.
- Learn best practices for structuring code inside `.ipar` source files.
- Understand the **Planned Feature** specification for multi-file `import` modules.
- Learn how the linker unites multiple Mach-O object files.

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

### 16.2 Planned Feature: The Module System (`import`)

> [!NOTE]
> **Status: Planned Feature (Roadmap for v0.3.0)**

As programs grow into thousands of lines, multi-file module systems become necessary. IPAR plans module imports using the `import` keyword:

```ipar
// PLANNED FEATURE PREVIEW:
// File: math/geometry.ipar
fn area(width: int, height: int) -> int {
    return width * height;
}

// File: main.ipar
import math.geometry;

fn main() {
    let a = geometry.area(10, 20);
    println("Area:", a);
}
```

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

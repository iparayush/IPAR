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

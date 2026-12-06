# Complete IPAR Example Programs

All examples below are located in `examples/` and verified on macOS and Linux using `./bin/iparc run`.

---

## 1. Hello World

```ipar
fn main() {
    print("Hello, IPAR!\n");
}
```

**Build & Run:**
```bash
iparc run hello.ipar
```
**Output:**
```text
Hello, IPAR!
```

---

## 2. Arithmetic Calculator

```ipar
fn add(a: int, b: int) -> int {
    return a + b;
}

fn subtract(a: int, b: int) -> int {
    return a - b;
}

fn multiply(a: int, b: int) -> int {
    return a * b;
}

fn divide(a: int, b: int) -> int {
    return a / b;
}

fn main() {
    let x = 20;
    let y = 4;

    print("x + y = ");
    println(add(x, y));

    print("x - y = ");
    println(subtract(x, y));

    print("x * y = ");
    println(multiply(x, y));

    print("x / y = ");
    println(divide(x, y));
}
```

**Output:**
```text
x + y = 24
x - y = 16
x * y = 80
x / y = 5
```

---

## 3. Number Comparison & Grade Classifier

```ipar
fn classify_score(score: int) {
    if score >= 90 {
        println("Grade: A (Distinction)");
    } else if score >= 80 {
        println("Grade: B (First Class)");
    } else if score >= 60 {
        println("Grade: C (Second Class)");
    } else if score >= 40 {
        println("Grade: D (Pass)");
    } else {
        println("Grade: F (Fail)");
    }
}

fn main() {
    println("Evaluating student marks:");
    classify_score(95);
    classify_score(82);
    classify_score(65);
    classify_score(38);
}
```

**Output:**
```text
Evaluating student marks:
Grade: A (Distinction)
Grade: B (First Class)
Grade: C (Second Class)
Grade: F (Fail)
```

---

## 4. Multiplication Table Generator

```ipar
fn print_table(num: int, limit: int) {
    print("Multiplication Table for ");
    println(num);

    for i in 1..limit + 1 {
        print(num);
        print(" x ");
        print(i);
        print(" = ");
        println(num * i);
    }
}

fn main() {
    print_table(7, 5);
}
```

**Output:**
```text
Multiplication Table for 7
7 x 1 = 7
7 x 2 = 14
7 x 3 = 21
7 x 4 = 28
7 x 5 = 35
```

---

## 5. Factorial & Fibonacci (Recursion)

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

**Output:**
```text
factorial(6) = 720
fibonacci(8) = 21
```

---

## 6. Interactive User Prompt Utility

```ipar
fn main() {
    print("Please enter your name: ");
    let name = input();

    print("Hello, ");
    print(name);
    println("! Welcome to the IPAR programming language.");
}
```

**Execution:**
```bash
$ iparc run greet.ipar
Please enter your name: Ayush
Hello, Ayush! Welcome to the IPAR programming language.
```

---

## Index of Runnable Examples (`examples/`)

Run any example with `./bin/iparc run examples/<name>.ipar`:

| File | Feature Demonstrated |
| :--- | :--- |
| `examples/hello.ipar` | Basic `"Hello, IPAR!"` output |
| `examples/add.ipar` | Integer addition function and `println` |
| `examples/condition.ipar` | `if` / `else` branching |
| `examples/loop.ipar` | `while` and `for .. in` range iteration |
| `examples/math.ipar` | Recursive `factorial` and `fibonacci` |
| `examples/fizzbuzz.ipar` | Modulo arithmetic and `else if` chains (`1..20`) |
| `examples/primes.ipar` | Prime finder using `while`, `continue`, and `+=` |
| `examples/sorting.ipar` | Bubble sort mutating a dynamic `[int]` array |
| `examples/struct_demo.ipar` | Nested `struct` (`Rect`/`Point`), literals, and field mutation |
| `examples/array_demo.ipar` | Dynamic `[int]` with `push`/`len` and fixed `[int; 4]` arrays |
| `examples/string_demo.ipar` | Concatenation, indexing, `substring`, `to_string`, `parse_int`, `stdlib/string.ipar` |
| `examples/file_io.ipar` | `write_text`, `exists`, and `read_text` via `stdlib/io.ipar` |
| `examples/imports_demo.ipar` | Relative helper import (`helpers/banner.ipar`) + `stdlib/math.ipar` |
| `examples/break_continue.ipar` | Loop flow control with `break` and `continue` |
| `examples/compound_ops.ipar` | `+=`, `-=`, `*=`, `/=`, `%=`, postfix `++`, and prefix `++` |
| `examples/panic_assert.ipar` | `assert()`, `panic()`, and `stdlib/array.ipar` (`sum_ints`) |

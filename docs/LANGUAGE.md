# IPAR Language Specification

This document details the syntax, types, semantics, and grammar of the **IPAR** language.

---

## 1. Program Structure

An IPAR program consists of top-level function declarations (`fn`) and global variable declarations (`let`, `const`).

The execution entry point is the `main` function:

```ipar
fn main() {
    print("Welcome to IPAR");
}
```

---

## 2. Core Types

| Type | Description | Example |
| :--- | :--- | :--- |
| `int` | 64-bit signed integer | `42`, `-100` |
| `float` | 64-bit floating point number | `3.14159`, `0.5` |
| `bool` | Boolean truth value | `true`, `false` |
| `string` | UTF-8 null-terminated string pointer | `"Hello, world"` |
| `char` | 8-bit character | `'a'`, `'\n'` |
| `void` | Absence of value | Return type of void functions |

---

## 3. Variables & Constants

Variables are declared with `let` and constants with `const`:

```ipar
// Type inference
let x = 10;
let name = "Ayush";

// Explicit type annotations
let age: int = 20;
let active: bool = true;
let score: float = 98.5;

// Constants (cannot be reassigned)
const MAX_BUFFER = 1024;
```

---

## 4. Functions

Functions declare typed parameters and an optional return type using `->`. If omitted, the return type defaults to `void`.

```ipar
fn add(a: int, b: int) -> int {
    return a + b;
}

fn greet(person: string) {
    print("Hello, ");
    println(person);
}
```

---

## 5. Control Flow

### If / Else Conditions

```ipar
if score >= 90 {
    println("Grade: A");
} else if score >= 80 {
    println("Grade: B");
} else {
    println("Grade: C");
}
```

### While Loops

```ipar
let count = 0;
while count < 5 {
    count = count + 1;
}
```

### For Loops (Range Iteration)

```ipar
for i in 0..10 {
    print(i);
    print(" ");
}
```

---

## 6. Operators

- **Arithmetic**: `+`, `-`, `*`, `/`, `%`
- **Comparison**: `==`, `!=`, `<`, `<=`, `>`, `>=`
- **Logical**: `&&`, `||`, `!`
- **Range**: `..`
- **Assignment**: `=`

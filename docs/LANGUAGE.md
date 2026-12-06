# IPAR Language Guide

This guide introduces IPAR `v0.1.0-alpha` syntax, types, control flow, data structures, and modules.

---

## 1. Program Structure

An IPAR file can contain `import` statements, `struct` declarations, top-level globals (`let` / `const`), and functions (`fn`). Standalone executables begin execution at `fn main()`:

```ipar
import "stdlib/math.ipar";

const APP_VERSION: string = "0.1.0-alpha";

fn main() {
    println("IPAR " + APP_VERSION);
    println("abs(-7) = " + to_string(abs(-7)));
}
```

---

## 2. Core Types

| Type | Description | Example |
| :--- | :--- | :--- |
| `int` | 64-bit signed integer | `42`, `-100` |
| `float` | 64-bit IEEE-754 float | `3.14159`, `0.5` |
| `bool` | Boolean value | `true`, `false` |
| `string` | Null-terminated UTF-8 string | `"Hello, world"` |
| `char` | 8-bit character | `'a'`, `'\n'` |
| `void` | Empty return type | `fn log() { ... }` |
| `[T]` | Dynamic array of `T` | `let a: [int] = [1, 2];` |
| `[T; N]` | Fixed-size array of length `N` | `let b: [int; 3] = [1, 2, 3];` |
| `StructName` | User-defined `struct` | `Point { x: 1, y: 2 }` |

---

## 3. Variables, Constants, and Globals

```ipar
let global_counter: int = 0;
const MAX_ITEMS = 100;

fn main() {
    let name = "Ayush";          // Inferred as string
    let active: bool = true;
    global_counter += 1;
    global_counter++;
}
```

---

## 4. Functions

```ipar
fn add(a: int, b: int) -> int {
    return a + b;
}

fn greet(person: string) {
    println("Hello, " + person);
}
```

---

## 5. Control Flow

```ipar
// Conditionals
if score >= 90 {
    println("Grade: A");
} else if score >= 80 {
    println("Grade: B");
} else {
    println("Grade: C");
}

// While loops with continue & break
let i = 0;
while i < 10 {
    i++;
    if i % 2 == 0 {
        continue;
    }
    if i > 7 {
        break;
    }
    println(i);
}

// Half-open integer range for-loops (0 through 9)
for j in 0..10 {
    print(j);
    print(" ");
}
println();
```

---

## 6. Arrays, Structs, and Strings

```ipar
struct Point {
    x: int,
    y: int,
}

fn move_right(p: Point, dx: int) {
    p.x = p.x + dx;
}

fn main() {
    let nums: [int] = [10, 20, 30];
    push(nums, 40);
    nums[0] = 5;
    println("len: " + to_string(len(nums)) + ", last: " + to_string(nums[3]));

    let p = Point { x: 2, y: 5 };
    move_right(p, 8);
    println("Point: " + to_string(p.x) + ", " + to_string(p.y));

    let msg = "Hello, " + "IPAR!";
    println(substring(msg, 0, 5) + " " + to_string(len(msg)) + " " + to_string(msg[7]));
}
```

---

## 7. Operators

- **Arithmetic**: `+`, `-`, `*`, `/`, `%` (binary `+` also concatenates strings)
- **Assignment & Update**: `=`, `+=`, `-=`, `*=`, `/=`, `%=`, `++`, `--`
- **Comparison**: `==`, `!=`, `<`, `<=`, `>`, `>=` (supports `int`, `float`, `string`; `==`/`!=` also support `bool` and `char`)
- **Logical**: `&&`, `||` (short-circuiting), `!`
- **Range & Member**: `..`, `.`

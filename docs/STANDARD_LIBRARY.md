# IPAR Standard Library & Runtime

The IPAR language standard library is implemented as a lightweight, high-performance static runtime library (`runtime/libipar_runtime.a`) written in C.

---

## Output Functions

### `print(...)`
Prints values directly to standard output without adding a trailing newline.

Overloads:
- `print(val: string)`: Outputs string.
- `print(val: int)`: Outputs integer formatted as decimal.
- `print(val: bool)`: Outputs `true` or `false`.
- `print(val: float)`: Outputs floating-point number.
- `print(val: char)`: Outputs single ASCII character.

### `println(...)`
Prints values with an automatic trailing newline (`\n`).

Overloads:
- `println()`: Outputs a newline.
- `println(val: string)`
- `println(val: int)`
- `println(val: bool)`
- `println(val: float)`
- `println(val: char)`

---

## Input Functions

### `input() -> string`
Reads a full line from standard input (`stdin`) and returns it as a string with the newline stripped.

Example:
```ipar
fn main() {
    print("Enter your name: ");
    let name = input();
    print("Welcome, ");
    println(name);
}
```

---

## Utility Functions

### `ipar_exit(code: int)`
Terminates the current process with the given integer exit status code.

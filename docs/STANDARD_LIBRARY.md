# IPAR Standard Library & Runtime

IPAR ships with two layers of standard functionality:
1. **Runtime Builtins (`runtime/libipar_runtime.a`)** — C runtime functions built directly into every executable.
2. **Standard Library Modules (`stdlib/*.ipar`)** — Written in IPAR and imported with `import "<module>.ipar";`.

---

## Runtime Builtins

### Output & Formatting
- `print(val)` — Prints a value (`string`, `int`, `float`, `bool`, `char`) without a newline.
- `println()` / `println(val)` — Prints an optional value followed by `\n`.
- `Show(val)` — Convenience builtin equivalent to `println(val)`.

### Input & Process Control
- `input() -> string` — Reads a line of arbitrary length from `stdin` (heap-allocated, trailing `\n`/`\r` stripped).
- `ipar_exit(code: int)` — Terminates immediately with process exit code `code`.
- `panic(msg: string)` / `panic(msg: string, code: int)` — Prints diagnostic error message to `stderr` and exits with code `1` (or `code`).
- `assert(cond: bool, msg: string)` — Triggers `panic` if `cond` is `false`.

### Strings & Conversions
- `len(s: string) -> int` — Returns byte length of `s`.
- `s[i]` -> `char` — Returns character at index `i` (bounds-checked at runtime).
- `substring(s: string, start: int, length: int) -> string` — Returns slice starting at `start` up to `length` bytes.
- `to_string(val) -> string` — Converts `int`, `float`, `bool`, `char`, or `string` to `string`.
- `parse_int(s: string) -> int` — Parses decimal integer string (returns `0` on invalid input).

### Arrays
- `len(arr: [T] | [T; N]) -> int` — Returns current element count.
- `push(arr: [T], val: T)` — Appends `val` to a dynamic array (disallowed on fixed `[T; N]` arrays).

### File I/O
- `read_file(path: string) -> string` — Reads entire file contents (panics or returns error string via runtime diagnostics on open failure; check with `file_exists` first).
- `write_file(path: string, content: string) -> bool` — Writes `content` to `path`, returning `true` on success.
- `file_exists(path: string) -> bool` — Returns `true` if `path` can be opened for reading.

---

## Standard Library Modules (`stdlib/`)

Import using `import "stdlib/<module>.ipar";` (or `import "<module>.ipar";` when no local file of the same name shadows it); `iparc` checks `stdlib/` next to the binary or installed prefix (`~/.local/share/ipar/stdlib/`):

### `stdlib/math.ipar`
- `abs(x: int) -> int`, `fabs(x: float) -> float`
- `min(a: int, b: int) -> int`, `max(a: int, b: int) -> int`
- `fmin(a: float, b: float) -> float`, `fmax(a: float, b: float) -> float`
- `pow(base: int, exp: int) -> int`, `fpow(base: float, exp: int) -> float`
- `sqrt(x: float) -> float`

### `stdlib/string.ipar`
- `starts_with(s: string, prefix: string) -> bool`
- `ends_with(s: string, suffix: string) -> bool`
- `index_of(s: string, target: string) -> int` (`-1` if not found)
- `contains(s: string, target: string) -> bool`
- `repeat_str(s: string, count: int) -> string`

### `stdlib/array.ipar`
- `sum_ints(arr: [int]) -> int`
- `min_int(arr: [int]) -> int`, `max_int(arr: [int]) -> int`
- `contains_int(arr: [int], target: int) -> bool`
- `reverse_ints(arr: [int]) -> [int]`

### `stdlib/io.ipar`
- `read_text(path: string) -> string`
- `write_text(path: string, content: string) -> bool`
- `exists(path: string) -> bool`

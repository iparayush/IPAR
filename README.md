# IPAR Programming Language

![Version: v0.1.0-alpha](https://img.shields.io/badge/version-v0.1.0--alpha-orange)
[![CI](https://github.com/iparayush/IPAR/actions/workflows/ci.yml/badge.svg)](https://github.com/iparayush/IPAR/actions/workflows/ci.yml)
![License: MIT](https://img.shields.io/badge/license-MIT-blue)

**IPAR** is a statically typed, ahead-of-time compiled programming language written in C++20 with a lightweight static C runtime (`libipar_runtime.a`). It compiles `.ipar` programs cleanly to native macOS and Linux executables via **LLVM IR** (default) or experimental Apple Silicon **ARM64** assembly—with no interpreter or VM overhead.

---

## Highlights (`v0.1.0-alpha`)

- **Native Compilation:** Ahead-of-time native binaries on macOS & Linux via LLVM IR + `clang`, plus an experimental integer-only AArch64 assembly backend.
- **Types & Globals:** `int`, `float`, `bool`, `char`, `string`, `void`, local type inference, and top-level `let`/`const` globals.
- **Control Flow & Operators:** `if` / `else if` / `else`, `while`, half-open `for i in start..end`, `break` / `continue`, short-circuit `&&` / `||`, compound assignment (`+=`, `-=`, `*=`, `/=`, `%=`), `++` / `--`, and non-void return-path checks (`E2022`).
- **Arrays, Structs & Strings:** Dynamic (`[T]`) and fixed (`[T; N]`) arrays with runtime bounds checking (`len`, `push`), user-defined `struct` types with dot access/mutation, and heap-allocated strings (`+`, comparisons, `len`, `s[i]`, `substring`, `to_string`, `parse_int`).
- **Modules & Standard Library:** Multi-file `import "file.ipar";` with cycle detection (`E1008`/`E1009`), fail-fast `panic()` / `assert()`, file I/O (`read_file`, `write_file`, `file_exists`), and `stdlib/{math,string,array,io}.ipar`.
- **Developer Tooling:** Built-in `iparc fmt` source formatter, `iparc repl` interactive evaluator, TTY-aware Rust-style diagnostics (`--color=auto|always|never`), and VS Code syntax highlighting (`editors/vscode/`).

---

## Compiler Pipeline

```text
IPAR Source (*.ipar + imports)
        │
        ▼
  Lexer -> Parser (AST) -> SemanticAnalyzer -> IPAR IR (hoisted allocas, CFG)
                                                    │
                    ┌───────────────────────────────┴───────────────────────────────┐
                    ▼                                                               ▼
          LLVM IR Backend (Default)                                     ARM64 Backend (Experimental)
          Host target / macOS & Linux                                   Integer-only AArch64 assembly
                    └───────────────────────► clang (-O0..-O3) + libipar_runtime.a ◄───────────────┘
                                                            │
                                                            ▼
                                                    Native Executable
```

---

## Installation

### Prerequisites

`iparc` invokes `clang` to assemble object code and link binaries:
- **macOS:** Xcode Command Line Tools (`xcode-select --install`) for `clang`, `clang++`, `make`, and `python3`
- **Ubuntu / Debian:** `sudo apt-get install -y clang make cmake python3`

### Option 1: Build & Install from Source

```bash
git clone https://github.com/iparayush/IPAR.git
cd IPAR
make
make install
```

`make install` installs to `~/.local`:
- `~/.local/bin/iparc`
- `~/.local/lib/libipar_runtime.a`
- `~/.local/include/ipar/ipar_runtime.h`
- `~/.local/share/ipar/stdlib/`

<details>
<summary>Building with CMake</summary>

```bash
cmake -S . -B build -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_C_COMPILER=clang
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

</details>

### Option 2: npm Wrapper (Node >= 16, requires published GitHub Release tarballs)

```bash
npx ipar-lang run examples/hello.ipar
# or install globally
npm install -g ipar-lang
iparc --version
```

---

## Language Tour (Verified Examples)

### Hello World ([`examples/hello.ipar`](examples/hello.ipar))

```ipar
fn main() {
    print("Hello, IPAR!");
}
```

```bash
./bin/iparc run examples/hello.ipar
```

### Dynamic & Fixed Arrays ([`examples/array_demo.ipar`](examples/array_demo.ipar))

```ipar
fn main() {
    // Dynamic array
    let fib: [int] = [1, 1];
    for i in 2..8 {
        push(fib, fib[i - 1] + fib[i - 2]);
    }
    println("Dynamic fib count: " + to_string(len(fib)) + ", last: " + to_string(fib[len(fib) - 1]));

    // Fixed-size array
    let fixed: [int; 4] = [10, 20, 30, 40];
    fixed[2] = 99;
    let sum = 0;
    for i in 0..len(fixed) {
        sum += fixed[i];
    }
    println("Fixed array sum: " + to_string(sum));
}
```

### Structs & Field Mutation ([`examples/struct_demo.ipar`](examples/struct_demo.ipar))

```ipar
struct Point {
    x: int,
    y: int,
}

struct Rect {
    origin: Point,
    width: int,
    height: int,
}

fn area(r: Rect) -> int {
    return r.width * r.height;
}

fn translate(p: Point, dx: int, dy: int) {
    p.x = p.x + dx;
    p.y = p.y + dy;
}

fn main() {
    let r = Rect {
        origin: Point { x: 2, y: 3 },
        width: 10,
        height: 4,
    };
    println("Area: " + to_string(area(r)));
    translate(r.origin, 5, -1);
    println("Moved origin: " + to_string(r.origin.x) + ", " + to_string(r.origin.y));
}
```

### Imports & Standard Library ([`examples/imports_demo.ipar`](examples/imports_demo.ipar))

```ipar
import "stdlib/math.ipar";
import "helpers/banner.ipar";

fn main() {
    print_banner("Imports & Stdlib Demo");
    println("abs(-42) = " + to_string(abs(-42)));
    println("max(18, 99) = " + to_string(max(18, 99)));
    println("pow(2, 10) = " + to_string(pow(2, 10)));
    println("sqrt(81.0) = " + to_string(sqrt(81.0)));
}
```

Explore all 16 runnable programs in [`examples/`](examples/) and [`EXAMPLES.md`](EXAMPLES.md).

---

## CLI Reference

| Command | Description |
| :--- | :--- |
| `iparc build <file.ipar> [-o output]` | Compile and link a standalone native executable |
| `iparc run <file.ipar>` | Compile to a temporary executable and run immediately |
| `iparc check <file.ipar>` | Lex, parse, and type-check without emitting binaries |
| `iparc emit-ir <file.ipar>` | Print target-independent IPAR IR |
| `iparc emit-llvm <file.ipar>` | Print LLVM IR (`.ll`) |
| `iparc emit-asm <file.ipar>` | Print ARM64 assembly (`.s`) |
| `iparc emit-obj <file.ipar>` | Emit a relocatable object file (`.o`) |
| `iparc fmt [-w] [-o out] <file.ipar>` | Format IPAR source code |
| `iparc repl` | Start the interactive IPAR REPL |
| `iparc doctor` | Check host `clang`, `clang++`, and runtime status |
| `iparc version` / `help` | Print version (`0.1.0-alpha`) or usage summary |

### Common Flags

| Flag | Effect |
| :--- | :--- |
| `--backend <llvm\|arm64>` | Choose codegen backend (`llvm` default; `arm64` is experimental, integer-only) |
| `--target <triple>` | Override host target triple passed to `clang` |
| `-O0` / `-O1` / `-O2` / `-O3` | Pass optimization level to `clang` |
| `--debug` / `--release` | Debug symbols (`-O0 -g`) or release optimization (`-O2`) |
| `--color=<auto\|always\|never>` | Control ANSI color output in diagnostics |
| `--verbose` | Print invoked `clang` compile and link commands |

---

## Backends

- **`--backend llvm` (Default):** Lowers IPAR IR to host-triple LLVM IR and compiles/links via `clang`. Supports all `v0.1.0-alpha` types and features across macOS and Linux.
- **`--backend arm64` (Experimental, Integer-Only):** Generates Apple Silicon AArch64 assembly text (`AAPCS64`). Floating-point (`float`) and >8-parameter functions are explicitly rejected cleanly in favor of `--backend llvm`.

---

## Testing & Packaging

```bash
make test                   # Run native C++ unit, diagnostic, fuzz, and E2E suite
python3 tools/run_tests.py  # Run Python CLI and native execution integration suite
./scripts/release.sh        # Build dist/ipar-0.1.0-alpha-<os>-<arch>.tar.gz + sha256
```

---

## Documentation

- [Language Guide](docs/LANGUAGE.md) & [Formal Specification](LANGUAGE_SPEC.md)
- [Standard Library & Runtime](docs/STANDARD_LIBRARY.md)
- [Diagnostic Error Index (`E0001`–`E2035`)](docs/ERRORS.md)
- [Compiler Internals](docs/COMPILER.md) & [Architecture Guide](docs/ARCHITECTURE.md)
- [Example Programs](EXAMPLES.md) & [Package Manager Design (`ipm`)](docs/PACKAGE_MANAGER.md)
- [Changelog](CHANGELOG.md) & [v0.1.0-alpha Progress Report](PROGRESS_REPORT.md)

---

## Contributing & License

See [CONTRIBUTING.md](CONTRIBUTING.md) to build from source and submit pull requests.  
Released under the [MIT License](LICENSE).

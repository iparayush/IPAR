# Changelog

All notable changes to the IPAR programming language and `iparc` compiler are documented in this file.

## [0.1.0-alpha] - Unreleased

### Added
- **Compiler & Runtime Core:**
  - Native C++20 compiler pipeline (`Lexer` -> `Parser` -> `AST` -> `SemanticAnalyzer` -> `IPAR IR` -> `LLVMIRCodeGen` / `ARM64CodeGen` -> `clang` link).
  - Static C runtime library (`runtime/libipar_runtime.a`) with heap-allocated strings (`ipar_str_concat`, `ipar_str_eq`, `ipar_str_cmp`, `ipar_str_len`, `ipar_str_char_at`, `ipar_substring`, `ipar_int_to_str`, `ipar_float_to_str`, `ipar_bool_to_str`, `ipar_char_to_str`, `ipar_parse_int`), dynamic arrays (`ipar_array_new`, `ipar_array_len`, `ipar_array_push`, `ipar_array_get`, `ipar_array_set`), structs (`ipar_struct_alloc`), file I/O (`ipar_read_file`, `ipar_write_file`, `ipar_file_exists`), panic/assert (`ipar_panic`, `ipar_assert`), and dynamic `input()` reading.
  - Top-level global `let` variables and `const` declarations across IR, LLVM, and ARM64 backends.
- **Language Features:**
  - Loop control flow statements: `break` and `continue` in `while` and `for` loops (`E2024`, `E2025`).
  - Compound assignment (`+=`, `-=`, `*=`, `/=`, `%=`) and increment/decrement (`++`, `--`).
  - Dynamic (`[T]`) and fixed-size (`[T; N]`) arrays with literals (`[1, 2, 3]`), indexing (`a[i]`), element mutation (`a[i] = x`), `len(a)`, `push(a, x)`, and runtime bounds checks (`E2026`–`E2029`).
  - User-defined `struct` types (`struct Point { x: int, y: int }`), literal initialization, field access (`.`), and field mutation (`E2030`–`E2035`).
  - Extended string operations: `+`, `==`, `!=`, `<`, `<=`, `>`, `>=`, `len(s)`, `s[i]` (`char`), `substring(s, start, len)`, `to_string(...)`, and `parse_int(s)`.
  - Fail-fast error handling builtins: `panic(msg)`, `panic(msg, code)`, and `assert(cond, msg)`.
  - Multi-file `import "path.ipar";` resolution (relative paths + `stdlib/` lookup, diamond deduplication, cycle detection `E1008`, missing file error `E1009`).
  - Written-in-IPAR standard library in `stdlib/`: `math.ipar`, `string.ipar`, `array.ipar`, `io.ipar`.
- **Tooling, CI & Tests:**
  - CLI commands: `build`, `run`, `check`, `emit-ir`, `emit-llvm`, `emit-asm`, `emit-obj`, `fmt` (`iparc fmt`), `repl` (`iparc repl`), `doctor`, `version`, `help`.
  - CLI flags: `-O0`, `-O1`, `-O2`, `-O3`, `--backend <llvm|arm64>`, `--target <triple>`, `--color=<auto|always|never>`, `--debug`, `--release`, `-o`, `--verbose`.
  - Rewritten VS Code extension grammar and language configuration (`editors/vscode/`) without unimplemented LSP claims.
  - Package manager (`ipm` / `ipar.toml`) design document (`docs/PACKAGE_MANAGER.md`).
  - Comprehensive test suite: 24 native C++ unit/E2E/diagnostic/fuzz tests (`tests/cpp/test_main.cpp`), 24 Python CLI tests (`tools/run_tests.py`), edge-case suites in `tests/lexer/`, `tests/parser/`, `tests/codegen/`, full coverage of `E0001`–`E2035` & `W0001`, 250-input parser/lexer/semantic fuzzing, and `.github/workflows/ci.yml` on `macos-latest` and `ubuntu-latest`.
  - Release packaging script (`scripts/release.sh`) and Homebrew formula draft (`packaging/homebrew/ipar.rb`).

### Changed
- **Cross-Platform LLVM Default Backend:** `LLVMIRCodeGen` uses the host target triple by default instead of a hardcoded Apple triple, enabling native compilation on both macOS and Linux.
- **Compiler Bug Fixes & Hardening:**
  - Hoisted all `Alloca` IR instructions to function entry blocks.
  - Implemented true short-circuit control flow for `&&` and `||`.
  - Added non-void return-path analysis (`E2022`) and registered `ipar_exit`.
  - Cast characters to `unsigned char` before `<cctype>` calls in `Lexer.cpp`.
  - Hardened `Parser` bounds, error recovery, and non-null `ForStmt` ranges.
  - Replaced shell `popen`/`system` command strings with `execvp`-based `Process` helpers.
  - Added strict validation for unknown CLI flags in `Driver::parseArgs()`.
  - Added TTY/`NO_COLOR` detection, source-line caching, and accurate highlight widths in `DiagnosticEngine`.
  - Marked `--backend arm64` explicitly as **experimental, integer-only** and rejected unsupported `float` / `>8`-argument IR cleanly.
- **Repository & Version Cleanup:**
  - Removed legacy Python prototypes, `.DS_Store`, `._*` AppleDouble files, `docs/legacy/`, and outdated legacy-syntax skill examples/references.
  - Moved unused `MachOEmitter` and `ARM64Encoder` prototypes to `experimental/`.
  - Unified version string to `0.1.0-alpha` across `Driver.cpp`, `LANGUAGE_SPEC.md`, documentation, and the book (`CMakeLists.txt` uses numeric `0.1.0` + `IPAR_VERSION_STRING = "0.1.0-alpha"`).

### Ambiguity Decisions & Deferred Scope
- **Global variables:** Implemented top-level `let` and `const` declarations rather than rejecting them.
- **`substring` signature:** Defined `substring(s: string, start: int, length: int) -> string` taking start index and length.
- **Error handling (`v0.1.0-alpha`):** Implemented `panic` and `assert`; full algebraic `Result<T, E>`, `enum`, `match`, and optional LSP support are deferred beyond `v0.1.0-alpha`.

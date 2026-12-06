# Changelog

All notable changes to the IPAR programming language and `iparc` compiler are documented in this file.

## [0.1.0-alpha] - Unreleased

### Added
- Native C++20 compiler pipeline (`Lexer` -> `Parser` -> `AST` -> `SemanticAnalyzer` -> `IPAR IR` -> `LLVMIRCodeGen` / `ARM64CodeGen` -> `clang` link).
- Static C runtime library (`runtime/libipar_runtime.a`) providing `print`, `println`, `Show`, `input`, and `ipar_exit`.
- CLI commands: `build`, `run`, `check`, `emit-ir`, `emit-llvm`, `emit-asm`, `emit-obj`, `doctor`, `version`, `help`.
- Native C++ test suite (`tests/cpp/test_main.cpp`) and Python CLI test runner (`tools/run_tests.py`).
- `experimental/` directory holding unreferenced `MachOEmitter` and `ARM64Encoder` prototypes.

### Changed
- Cleaned repository of legacy Python prototypes, `.DS_Store`, `._*` AppleDouble files, `docs/legacy/`, and outdated legacy-syntax skill examples/references.
- Unified project version string to `0.1.0-alpha` across `Driver.cpp`, `LANGUAGE_SPEC.md`, and the book (CMake `project(VERSION 0.1.0)` uses numeric semver with `IPAR_VERSION_STRING = "0.1.0-alpha"` since CMake `project(VERSION ...)` forbids pre-release suffixes).

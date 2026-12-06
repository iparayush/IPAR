# Contributing to IPAR

We welcome contributions to the IPAR programming language and `iparc` compiler.

## Prerequisites

- **OS:** macOS (Apple Silicon / Intel) or Linux (x86_64 / aarch64)
- **Toolchain:** C++20-capable `clang++`, `clang`, `ar`, and `make` (or `cmake` >= 3.20)
- **Testing:** `python3` (for CLI integration tests)

## Development Workflow

1. **Build compiler and runtime:**
   ```bash
   make
   ```

2. **Run both test suites:**
   ```bash
   make test
   python3 tools/run_tests.py
   ```

3. **Add tests with every change:**
   - Positive integration tests go in `tests/integration/`.
   - Negative diagnostic tests go in `tests/semantic/`.
   - Unit, diagnostic coverage, and fuzz tests live in `tests/cpp/test_main.cpp`.

4. **Code style:**
   - Write clean, modular C++20 without compiler warnings (`-Wall -Wextra`).
   - Keep stages cleanly separated across `compiler/src/{diagnostics,lexer,ast,parser,semantic,ir,codegen,object,linker,driver}`.
   - Both `make test` and `python3 tools/run_tests.py` must pass before committing.

# Contributing to IPAR

We welcome contributions to the IPAR programming language and compiler.

## Prerequisites

- macOS (Apple Silicon ARM64)
- Apple Clang compiler supporting C++20 (`clang++ -std=c++20`)
- Make (`/usr/bin/make`)
- Python 3 for running test suite

## Development Workflow

1. **Clone and build**:
   ```bash
   ./build.sh
   ```

2. **Run tests**:
   ```bash
   make test
   # or
   python3 tools/run_tests.py
   ```

3. **Code style**:
   - Write clean, modular C++20.
   - Every compiler stage lives in its own dedicated directory (`lexer`, `parser`, `ast`, `semantic`, `ir`, `codegen`, `object`, `linker`, `driver`).
   - All tests must pass before submitting contributions.

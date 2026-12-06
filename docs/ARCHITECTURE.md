# IPAR Architecture Guide

## Overview

The IPAR compiler separates frontend analysis, target-independent IR generation, and backend code emission cleanly so multiple platforms share one semantic model and runtime library.

```text
┌────────────────────┐
│ IPAR Source +      │  driver/ (import resolution, CLI, repl, fmt)
│ Imported Modules   │
└─────────┬──────────┘
          │
          ▼
┌────────────────────┐
│ Frontend           │  lexer/, parser/, ast/, semantic/
└─────────┬──────────┘
          │
          ▼
┌────────────────────┐
│ Target-Indep IR    │  ir/ (hoisted allocas, short-circuit CFGs, typed ops)
└─────────┬──────────┘
          │
     ┌────┴───────────────────────────────────┐
     ▼                                        ▼
┌───────────────────────────┐      ┌──────────────────────────────────┐
│ LLVM IR Backend (Default) │      │ ARM64 Backend (Experimental)     │
│ macOS + Linux host triple │      │ Integer-only AArch64 asm text    │
└─────────┬─────────────────┘      └──────────┬───────────────────────┘
          │                                   │
          └──────────────► clang (-O0..-O3) + libipar_runtime.a ◄─────┘
                                              │
                                              ▼
                                      Native Executable
```

---

## Memory & Execution Model

- **Local Stack Slots**: `IRGenerator` hoists all `Alloca` instructions into each function's entry block (`alloca`) so loop iterations never grow stack frames unboundedly.
- **Global Storage**: Top-level `let` and `const` declarations emit `IRGlobal` definitions (`LLVM` globals with runtime initialization when needed, or ARM64 data symbols).
- **Strings**: String literals live in read-only data; dynamically concatenated or converted strings and `input()` results are heap-allocated in `runtime/src/runtime.c`.
- **Arrays & Structs**: Runtime heap allocations back dynamic `[T]` arrays (`len` / `capacity` / `data`), bounds-checked element accessors, and `struct` records passed by 64-bit handle pointers (`void*`).
- **Safety Checks**: Array/string indexing (`a[i]`, `s[i]`), `assert()`, and `panic()` validate invariants at runtime and abort cleanly on violation.

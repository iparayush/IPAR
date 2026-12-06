# IPAR Architecture Guide

## Overview

The IPAR compiler is engineered with a strict separation between frontend, intermediate representation (IR), and backend code generation.

```text
┌─────────────────┐
│ IPAR Source     │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│ Frontend        │  Lexer, Parser, AST, Semantic Analyzer
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│ Target-Indep IR │  IRModule, IRFunction, IRBasicBlock, IRInstruction
└────────┬────────┘
         │
    ┌────┴────────────────────────┬──────────────────────┐
    ▼                             ▼                      ▼
┌───────────────────┐     ┌──────────────┐     ┌──────────────────┐
│ ARM64 / AArch64   │     │ x86_64       │     │ RISC-V / WASM    │
│ (Active Backend)  │     │ (Future)     │     │ (Future)         │
└────────┬──────────┘     └──────────────┘     └──────────────────┘
         │
         ▼
┌───────────────────┐
│ Machine Encoding  │  32-bit AArch64 instruction encoder
└────────┬──────────┘
         │
         ▼
┌───────────────────┐
│ Mach-O Object     │  Mach-O 64-bit Relocatable Object File
└────────┬──────────┘
         │
         ▼
┌───────────────────┐
│ Standalone Binary │  Native Mach-O executable
└───────────────────┘
```

---

## Memory Model

- **Stack**: All local variables and intermediate virtual registers are assigned fixed stack frame offsets relative to Frame Pointer (FP / X29).
- **Function Frames**:
  - `sp` is strictly maintained with 16-byte alignment as required by macOS ARM64 ABI.
  - Registers `fp` (X29) and `lr` (X30) are pushed in the prologue and restored in the epilogue.
- **Data Section**: String literals are placed into the `__TEXT,__cstring` section as null-terminated C-strings.
- **Pointers**: References to string constants are loaded using 2-instruction PC-relative page addressing (`adrp` + `add`).
- **Heap / Dynamic Memory**: Managed by the standard runtime library (`runtime/src/runtime.c`).

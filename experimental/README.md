# Experimental Modules

This directory holds experimental/prototype components that are not currently wired into the `iparc` compiler pipeline:

- `ARM64Encoder.h` / `ARM64Encoder.cpp`: Direct 32-bit AArch64 machine word encoder prototype.
- `MachOEmitter.h` / `MachOEmitter.cpp`: Direct 64-bit Mach-O relocatable object file writer prototype.

Currently, `iparc` emits `.ll` (LLVM IR, default) or `.s` (ARM64 assembly) and invokes `clang` via `AssemblerDriver` and `Linker`.

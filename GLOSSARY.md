# Glossary of Programming & Compiler Engineering Terms

This glossary defines key programming and compiler construction terminology used throughout the IPAR book and documentation.

---

### A
- **AAPCS64 (ARM Architecture Procedure Call Standard 64-bit)**: The standard convention defining how functions receive arguments, return values, and preserve registers on 64-bit ARM architectures.
- **Abstract Syntax Tree (AST)**: A tree representation of source code structure where interior nodes represent operators/statements and leaf nodes represent operands/literals.
- **Address Generation (ADRP/ADD)**: A 2-instruction ARM64 pattern used on macOS to compute PC-relative addresses of symbols located in memory pages.
- **Alloca**: An intermediate representation instruction that reserves a slot on the function call stack.

### B
- **Basic Block**: A linear sequence of instructions with a single entry point at the beginning and a single exit point at the end, containing no internal branches.
- **Branch (B / B.cond)**: A machine instruction that alters the CPU instruction pointer to jump to a different code location.
- **Bytecode**: An intermediate, platform-neutral instruction set designed for execution by a software virtual machine rather than direct CPU hardware.

### C
- **Calling Convention**: The agreed protocol governing how functions pass parameters (e.g. registers X0-X7 in ARM64) and return values.
- **Caret Diagnostic**: A compiler error display technique that prints source code context with `^` arrows pointing directly to the offending column.
- **Constant Folding**: A compiler optimization that evaluates constant expressions at compile time rather than runtime (e.g. `10 + 20` -> `30`).

### D
- **Diagnostics Engine**: The compiler subsystem responsible for reporting errors, warnings, and hints to developers with precise line and column context.
- **Dynamic Linking**: Resolving external library references at application launch time rather than at compile time.

### E
- **Epilogue**: The standardized sequence of machine instructions at the end of a function that restores callee-saved registers, tears down the stack frame, and executes `ret`.
- **Expression**: A syntactic construct that evaluates to a single value and has an associated type.

### F
- **Frame Pointer (FP / X29)**: The ARM64 CPU register that maintains a stable reference point to the current function's activation record on the stack.

### I
- **Intermediate Representation (IR)**: A target-independent data structure used by compilers between source code parsing and machine code generation.
- **Instruction Selection**: The compiler code generation phase that maps abstract IR operations to concrete CPU instructions.

### L
- **Lexer (Tokenizer)**: The compiler stage that transforms raw source code characters into discrete, categorized tokens.
- **Link Register (LR / X30)**: The ARM64 CPU register that stores the return address when calling a subroutine with `bl`.
- **Linker**: The tool that combines relocatable object files and libraries into a single final executable binary.

### M
- **Mach-O (Mach Object)**: The binary file format used by macOS, iOS, and Darwin operating systems for object files, dynamic libraries, and executables.
- **Machine Code**: Low-level binary instructions executed directly by physical CPU hardware.

### P
- **Parser**: The compiler component that analyzes the token stream according to formal grammar rules to build an AST.
- **Peephole Optimization**: A local optimization pass that examines a sliding window of machine instructions to replace inefficient sequences with faster alternatives.
- **Prologue**: The initial sequence of machine instructions in a function that saves the caller's frame pointer, saves the return address, and allocates local stack space.

### R
- **Recursive Descent**: A top-down parsing technique where a set of mutually recursive functions mirrors the grammar rules of the programming language.
- **Relocation**: A record in an object file directing the linker to patch an instruction address once final memory layouts are determined.

### S
- **Semantic Analysis**: The compiler phase that verifies whether an AST conforms to language semantics, including type safety, scope validity, and symbol resolution.
- **Stack Pointer (SP)**: The register pointing to the top (lowest address in ARM64) of the currently active function stack frame.
- **Symbol Table**: A map associating identifier names with their metadata (type, memory location, mutability, scope level).

### T
- **Type Inference**: The compiler's ability to deduce the data type of an expression or variable automatically without explicit annotations.
- **Two's Complement**: The standard mathematical encoding used by modern CPUs to represent signed integers.

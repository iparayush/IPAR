# IPAR Programming Language Agent Skill

An expert AI coding agent skill for **IPAR**—a modern, statically typed, native compiled systems programming language created by **Ayush Suresh Ipar** for Apple Silicon (macOS ARM64).

This skill equips Antigravity and AI coding agents with the exact compiler commands (`iparc`), syntax, type system, runtime functions, and examples to write, build, test, and debug IPAR code with zero hallucination.

---

## Directory Structure

```text
ipar-skill/
├── SKILL.md            # Primary agent skill instructions and guidelines
├── README.md           # Skill overview and reference documentation
└── examples/           # Verified, runnable native IPAR code examples
    ├── hello.ipar      # Hello World
    ├── math.ipar       # Arithmetic and math
    ├── condition.ipar  # Branching logic (if/else if/else)
    ├── loop.ipar       # While and range for loops
    ├── recursion.ipar  # Recursive functions (factorial, fibonacci)
    └── input.ipar      # Interactive user input
```

---

## Quick Reference

- **File extension**: `.ipar`
- **Compiler**: `iparc`
- **Compile & Run**: `iparc run hello.ipar`
- **Compile to Binary**: `iparc build hello.ipar -o hello`
- **Syntax Check**: `iparc check hello.ipar`
- **Entry point**: `fn main() { ... }`

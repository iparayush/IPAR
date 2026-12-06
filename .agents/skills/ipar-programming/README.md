# IPAR Programming Language Agent Skill

An expert AI coding agent skill for **IPAR**—a modern, clean, beginner-friendly scripting language and object-oriented development ecosystem.

This skill equips Antigravity and AI coding agents with the exact syntax, runtime semantics, standard library functions, debugging techniques, and project architecture needed to write, test, and debug IPAR software with zero hallucination.

---

## Skill Architecture

```text
ipar-skill/
│
├── SKILL.md                          # Antigravity master skill definition & engineering rules
├── README.md                         # Skill overview, quickstart & usage guide
│
├── references/                       # Authoritative language specifications
│   ├── syntax.md                     # Comprehensive syntax and statement grammar
│   ├── keywords.md                   # Full keyword catalog and casing rules
│   ├── types.md                      # Data types, literals, conversion, and introspection
│   ├── operators.md                  # Arithmetic, comparison, logical, and operator overloading
│   ├── functions.md                  # Function declarations, parameters, returns, and closures
│   ├── classes.md                    # Object-oriented programming, inheritance, MRO, and interfaces
│   ├── modules.md                    # Module imports, namespacing, and package management
│   ├── errors.md                     # Error hierarchy, common pitfalls, and debugging guides
│   └── standard-library.md           # Built-in function reference (strings, lists, math, sorting, etc.)
│
├── examples/                         # Verified, runnable IPAR code examples
│   ├── hello-world.ipar              # Classic Hello World demonstration
│   ├── variables.ipar                # Variable assignments, mutation, and constants
│   ├── functions.ipar                # Function definitions, parameters, recursion, higher-order
│   ├── conditions.ipar               # If, ElseIf, Else branching logic
│   ├── loops.ipar                    # While, For-in, and single-line Loop constructs
│   ├── arrays.ipar                   # List manipulation, methods, indexing, and iteration
│   ├── classes.ipar                  # Classes, constructors, inheritance, interfaces, operator overloading
│   ├── modules.ipar                  # Multi-file imports and module aliasing
│   ├── error-handling.ipar           # Try, Catch, Finally, and Throw exception handling
│   ├── project-example.ipar          # Full end-to-end application demonstration
│   └── helper.ipar                   # Supporting module for module import tests
│
└── templates/
    └── project-template/             # Starter scaffold for new IPAR projects
        ├── ipm.json                  # IPM package manifest
        ├── main.ipar                 # Application entry point
        ├── utils.ipar                # Modular helper library
        └── README.md                 # Project documentation
```

---

## Key Language Characteristics

- **Modern & Clean**: Line-oriented statements, no trailing semicolons `;` or periods `.`.
- **Structured Blocks**: Blocks end with a unified `End` keyword (`If`...`End`, `While`...`End`, `Function`...`End`, `Class`...`End`).
- **Standard Expressions**: Uses conventional `=` for assignment, `==` for comparison, and `+`, `-`, `*`, `/`, `%` for arithmetic.
- **Rich Built-in Ecosystem**: Native string, list, and map utilities, JSON encoding/decoding, file I/O, system environment access, and 21 built-in sorting algorithms.
- **Full Object-Oriented Architecture**:
  - Multiple inheritance with C3 Method Resolution Order (MRO).
  - Explicit interfaces and abstract classes.
  - Public, Protected, and Private access modifiers.
  - Operator overloading (`Operator +(other)`).
  - Dynamic type checking (`Is`) and checked casting (`As`).
- **Package Manager (`ipm`)**: Dedicated tool to initialize projects, download dependencies, and execute packages.

---

## Quickstart

### Running an IPAR script
```bash
# Using the installed CLI
ipar main.ipar

# Or using the local Python runner
python3 ipar.py main.ipar
```

### Launching the REPL
```bash
ipar
```

### Formatting Code
```bash
# Print formatted code
ipar format main.ipar

# Format in-place
ipar format main.ipar --in-place
```

### Initializing a Project with IPM
```bash
ipm init
ipm install math
ipm run
```

---

## Using this Skill with Antigravity

This skill is designed to guide Antigravity whenever an IPAR file (`*.ipar`), `ipm.json`, or IPAR task is encountered. The agent will:
1. Adhere strictly to the documented syntax in `references/`.
2. Refrain from guessing or hallucinating unsupported constructs.
3. Validate code by running the local interpreter (`python3 ipar.py`).
4. Follow idiomatic IPAR naming conventions and formatting standards.

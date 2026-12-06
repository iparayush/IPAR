# Part II: Compiler Architecture & Native Machine Code

---

# Chapter 18: How Compilers Work

### Learning Objectives
By the end of this chapter, you will:
- Understand the complete architecture of a modern native optimizing compiler.
- Learn the classical division between Frontend, Middle-End, and Backend.
- Trace an IPAR program from plain text characters down to CPU microcode execution.
- Understand the role of Abstract Syntax Trees (AST) and Intermediate Representation (IR).

---

### 18.1 The Great Compiler Pipeline

A compiler is a specialized software program that translates computer code written in one programming language (the source language) into another language (the target language, typically machine code or assembly).

The IPAR compiler pipeline operates across five distinct phases:

```text
 ┌─────────────────────────────────────────────────────────────┐
 │                       FRONTEND                              │
 │                                                             │
 │   IPAR Source Code (*.ipar)                                 │
 │               │                                             │
 │               ▼                                             │
 │          [1. Lexer] ──► Token Stream                        │
 │               │                                             │
 │               ▼                                             │
 │          [2. Parser] ──► Abstract Syntax Tree (AST)         │
 └───────────────┼─────────────────────────────────────────────┘
                 │
 ┌───────────────┼─────────────────────────────────────────────┐
 │               ▼       MIDDLE-END                            │
 │     [3. Semantic Analyzer] ──► Type-Checked AST + Symbols   │
 │               │                                             │
 │               ▼                                             │
 │       [4. IR Generator] ──► Linear 3-Address Code (IR)      │
 └───────────────┼─────────────────────────────────────────────┘
                 │
 ┌───────────────┼─────────────────────────────────────────────┐
 │               ▼        BACKEND                              │
 │     [5. ARM64 Codegen] ──► AArch64 Assembly Instructions    │
 │               │                                             │
 │               ▼                                             │
 │   [6. Machine Code Encoder] ──► 32-bit Binary Words (Bytes) │
 │               │                                             │
 │               ▼                                             │
 │    [7. Mach-O Object Writer] ──► Mach-O Object File (*.o)   │
 │               │                                             │
 │               ▼                                             │
 │     [8. System Linker (ld64)] + libipar_runtime.a           │
 │               │                                             │
 │               ▼                                             │
 │       Native Executable (Mach-O 64-bit arm64)               │
 └─────────────────────────────────────────────────────────────┘
```

---

### 18.2 Frontend vs. Middle-End vs. Backend

Splitting a compiler into modular phases is a foundational software design principle:

1. **Frontend (Language-Specific)**:
   - Understands IPAR syntax, keywords, and grammar.
   - Converts arbitrary text into a structured tree of objects (AST).
   - Reports syntax errors to the developer.

2. **Middle-End (Semantic & Target-Independent)**:
   - Validates program logic (types, scopes, variable definitions).
   - Translates the hierarchical AST into a flat, sequential **Intermediate Representation (IR)**.
   - In advanced compilers, this is where target-independent optimizations (dead code elimination, constant folding) happen.

3. **Backend (Hardware-Specific)**:
   - Translates IR instructions into physical CPU instructions (ARM64).
   - Manages CPU register allocation and stack frames.
   - Encodes instructions into binary machine bytes and produces executable files.

---

### 18.3 Complete Code Example: Tracing Compilation with `iparc`

Let's inspect what happens to a tiny program across each phase:

```ipar
fn main() {
    let x = 10 + 5;
    println(x);
}
```

You can view the intermediate outputs produced by the IPAR compiler:
```bash
# View the Tokens
iparc tokens sample.ipar

# View the AST
iparc ast sample.ipar

# View the IR
iparc ir sample.ipar

# View the ARM64 Assembly
iparc asm sample.ipar
```

---

### 18.4 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| Compiler crashes during compilation | Malformed input causing unhandled edge cases. | Update compiler to the latest stable build with robust error recovery. |

---

### Practical Exercises
1. Run `iparc tokens` on a sample program and count the total number of tokens generated.
2. Run `iparc ir` and observe how the high-level `let x = 10 + 5` is decomposed into elementary IR operations.

---

### Chapter Summary
- Compilers translate high-level code to native machine code in disciplined stages.
- The Frontend parses tokens into an AST.
- The Middle-End checks semantics and produces IR.
- The Backend translates IR into machine code, writes object files, and links the final executable.

---

### Review Questions
1. What are the three primary divisions of a modern compiler architecture?
2. What data structure does the parser produce?
3. Why is an Intermediate Representation (IR) valuable in compiler construction?
4. What is the difference between an assembly instruction and a machine-code byte?
5. Which tool combines object files into a runnable binary?

---

# Chapter 19: Lexer Implementation

### Learning Objectives
By the end of this chapter, you will:
- Understand lexical analysis (scanning) and tokenization.
- Study the internal architecture of `compiler/src/lexer/Lexer.cpp`.
- Understand tokens, lexemes, and source locations (lines and columns).
- Learn how strings, comments, numbers, and identifiers are extracted.

---

### 19.1 What is a Lexer?

A **lexer** (lexical analyzer or tokenizer) is the very first stage of a compiler. It reads the source code character by character and groups related characters into meaningful units called **tokens**.

```text
Source Text:   let count = 42;
Characters:    'l','e','t',' ','c','o','u','n','t',' ','=',' ','4','2',';'
               └─────────┘     └───────────────┘     │     └───┘   │
Tokens:         TOKEN_LET       TOKEN_IDENT("count") EQUAL NUM(42) SEMICOLON
```

---

### 19.2 The Token Data Structure (`Token.h`)

Every token in the IPAR compiler carries three essential pieces of information:
1. **Type**: An enumeration identifying what kind of token it is (`TokenType::LET`, `TokenType::PLUS`, etc.).
2. **Lexeme**: The exact text string matched from the source code (`"let"`, `"count"`, `"42"`).
3. **Source Location**: The line and column number where the token appears, used for precise compiler diagnostic messages.

```cpp
// From compiler/include/lexer/Token.h
enum class TokenType {
    // Keywords
    FN, LET, CONST, IF, ELSE, WHILE, FOR, IN, RETURN, TRUE, FALSE,
    // Types
    TYPE_INT, TYPE_FLOAT, TYPE_BOOL, TYPE_STRING, TYPE_CHAR, TYPE_VOID,
    // Literals & Identifiers
    IDENTIFIER, INT_LITERAL, FLOAT_LITERAL, STRING_LITERAL, CHAR_LITERAL,
    // Operators & Punctuation
    PLUS, MINUS, STAR, SLASH, PERCENT, EQUAL, EQUAL_EQUAL, BANG, BANG_EQUAL,
    LESS, LESS_EQUAL, GREATER, GREATER_EQUAL, AND_AND, OR_OR, DOT_DOT,
    LPAREN, RPAREN, LBRACE, RBRACE, COMMA, SEMICOLON, COLON, ARROW,
    // End of File
    END_OF_FILE
};
```

---

### 19.3 Scanning Mechanics: Lookahead & State Machine

In `Lexer.cpp`, the lexer maintains:
- `size_t m_cursor`: Current index in the source buffer.
- `size_t m_line`: Current line number.
- `size_t m_column`: Current column number.

The scanner inspects the current character using `peek()` and consumes it using `advance()`:

```cpp
char Lexer::peek() const {
    if (m_cursor >= m_source.size()) return '\0';
    return m_source[m_cursor];
}

char Lexer::peekNext() const {
    if (m_cursor + 1 >= m_source.size()) return '\0';
    return m_source[m_cursor + 1];
}

char Lexer::advance() {
    char c = m_source[m_cursor++];
    m_column++;
    if (c == '\n') {
        m_line++;
        m_column = 1;
    }
    return c;
}
```

#### Handling Multi-Character Operators:
When encountering `=`, the lexer checks if the next character is also `=`:
- If `peekNext() == '='`: Consume both and emit `TokenType::EQUAL_EQUAL` (`==`).
- Else: Consume one and emit `TokenType::EQUAL` (`=`).

Similarly, `..` is scanned by checking if the next character after a dot is another dot.

---

### 19.4 Complete Code Example: Inspecting Token Stream

Create a file `tokens_test.ipar`:
```ipar
fn main() {
    let total: int = 100;
}
```

Run:
```bash
iparc tokens tokens_test.ipar
```

#### Output
```text
Token[FN, "fn", Line 1, Col 1]
Token[IDENTIFIER, "main", Line 1, Col 4]
Token[LPAREN, "(", Line 1, Col 8]
Token[RPAREN, ")", Line 1, Col 9]
Token[LBRACE, "{", Line 1, Col 11]
Token[LET, "let", Line 2, Col 5]
Token[IDENTIFIER, "total", Line 2, Col 9]
Token[COLON, ":", Line 2, Col 14]
Token[TYPE_INT, "int", Line 2, Col 16]
Token[EQUAL, "=", Line 2, Col 20]
Token[INT_LITERAL, "100", Line 2, Col 22]
Token[SEMICOLON, ";", Line 2, Col 25]
Token[RBRACE, "}", Line 3, Col 1]
Token[END_OF_FILE, "", Line 3, Col 2]
```

---

### 19.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E0001]: Unexpected character '@'` | Source file contains an unsupported character. | Remove non-standard characters from source code. |
| `error [E0003]: Unterminated string literal` | Missing closing quote `"` before end of line. | Add closing quotation mark. |

---

### Practical Exercises
1. Trace by hand what tokens the lexer generates for `for i in 0..10 {`.
2. Add support for single-line comments `//` and verify that comments produce zero tokens.

---

### Chapter Summary
- The lexer converts a sequence of characters into a stream of strongly-typed `Token` objects.
- Each token retains its source line and column coordinates for diagnostics.
- Multi-character tokens (`==`, `!=`, `<=`, `..`, `->`) are resolved using one-character lookahead (`peekNext()`).

---

### Review Questions
1. What is the difference between a character and a token?
2. What are the three members of the `Token` struct in IPAR?
3. How does the lexer distinguish between `=` and `==`?
4. What happens to whitespace characters during lexical analysis?
5. What token signals the end of the input stream?

---

# Chapter 20: Parser and AST Implementation

### Learning Objectives
By the end of this chapter, you will:
- Understand context-free grammars and syntactic analysis.
- Study the Recursive Descent Parsing technique implemented in `Parser.cpp`.
- Understand Abstract Syntax Tree (AST) node representations (`AST.h`).
- Learn how operator precedence is handled using Pratt/precedence climbing.

---

### 20.1 What is a Parser?

While the lexer validates individual words, the **parser** validates the grammar of the program. It takes the flat token stream and constructs a hierarchical tree called the **Abstract Syntax Tree (AST)**.

```text
Tokens:  let x = 10 + 5;
                  │
                  ▼
              [VarDeclStmt]
             /      │      \
    name: "x"   type: int   value:
                              [BinaryExpr: +]
                              /            \
                     [Literal: 10]     [Literal: 5]
```

---

### 20.2 The AST Node Hierarchy (`AST.h`)

All AST nodes inherit from a base `ASTNode` class:

```cpp
// From compiler/include/ast/AST.h
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void accept(ASTVisitor& visitor) = 0;
};

// Statements
class VarDeclStmtNode : public StmtNode {
public:
    std::string name;
    Type type;
    std::unique_ptr<ExprNode> initializer;
    bool isConst;
};

// Expressions
class BinaryExprNode : public ExprNode {
public:
    TokenType op;
    std::unique_ptr<ExprNode> lhs;
    std::unique_ptr<ExprNode> rhs;
};
```

---

### 20.3 Recursive Descent Parsing

The IPAR parser is a hand-written **Recursive Descent Parser**:
- Each grammar production rule corresponds directly to a C++ method.
- For example, `parseFunction()` parses functions, `parseStatement()` parses statements, and `parseExpression()` parses expressions.

```cpp
std::unique_ptr<FunctionDeclNode> Parser::parseFunction() {
    consume(TokenType::FN, "Expected 'fn'");
    std::string name = consume(TokenType::IDENTIFIER, "Expected function name").lexeme;
    consume(TokenType::LPAREN, "Expected '('");
    auto params = parseParameters();
    consume(TokenType::RPAREN, "Expected ')'");
    
    Type returnType = Type::Void;
    if (match(TokenType::ARROW)) {
        returnType = parseType();
    }
    
    auto body = parseBlock();
    return std::make_unique<FunctionDeclNode>(name, params, returnType, std::move(body));
}
```

---

### 20.4 Parsing Expressions: Precedence Climbing

To ensure `10 + 2 * 3` is evaluated as `10 + (2 * 3)` rather than `(10 + 2) * 3`, the parser implements **precedence climbing**:
- Multiplicative operators (`*`, `/`, `%`) have precedence 7.
- Additive operators (`+`, `-`) have precedence 6.
- Comparison operators (`<`, `>`) have precedence 4.

The expression parser only consumes operators whose precedence is greater than or equal to the current binding power.

---

### 20.5 Complete Code Example: Viewing the AST

Run:
```bash
iparc ast examples/add.ipar
```

#### Output Excerpt:
```text
ProgramNode
  FunctionDeclNode: add (params: a: int, b: int) -> int
    BlockStmtNode
      ReturnStmtNode
        BinaryExprNode: PLUS
          VariableExprNode: a
          VariableExprNode: b
  FunctionDeclNode: main (params: ) -> void
    BlockStmtNode
      VarDeclStmtNode: result: int
        CallExprNode: add(args: 10, 20)
      CallExprNode: println(args: "Result is:", result)
```

---

### 20.6 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E1002]: Expected '{' before function body` | Omitting opening brace. | Enclose function bodies in `{ ... }`. |
| `error [E1004]: Expected ';' after statement` | Missing semicolon. | Terminate statements with semicolons. |

---

### Practical Exercises
1. Draw the AST tree by hand for `let area = width * height + margin;`.
2. Trace the sequence of `Parser` methods invoked while parsing a `while` loop.

---

### Chapter Summary
- The parser verifies language grammar and constructs an Abstract Syntax Tree (AST).
- IPAR uses recursive descent parsing where each grammar rule maps to a parser method.
- Precedence climbing guarantees correct mathematical operator binding.

---

### Review Questions
1. What does AST stand for?
2. What is recursive descent parsing?
3. How does the parser ensure multiplication occurs before addition?
4. What happens when the parser encounters a token that does not match the grammar?
5. Why is an AST easier to work with than raw text strings?

---

# Chapter 21: Semantic Analysis and Type Checking

### Learning Objectives
By the end of this chapter, you will:
- Understand semantic analysis and type checking.
- Learn how the Symbol Table manages identifiers across nested lexical scopes.
- Study semantic verification passes in `compiler/src/semantic/SemanticAnalyzer.cpp`.
- Understand type compatibility enforcement and constant immutability checks.

---

### 21.1 The Role of Semantic Analysis

A program can be syntactically perfect while being semantically meaningless:
```ipar
fn main() {
    let x = 10;
    let s = "hello";
    let bad = x + s; // Valid grammar! But semantically illegal!
}
```

The **Semantic Analyzer** walks the AST and enforces semantic rules:
1. **Scope Checking**: Are all used variables declared? Are identifiers duplicated in the same scope?
2. **Type Checking**: Do operand types match operator requirements?
3. **Const Checking**: Is code trying to mutate a `const` symbol?
4. **Function Signatures**: Do call argument types and counts match the declared parameters?
5. **Return Types**: Do return values match the function's declared return type?

---

### 21.2 The Symbol Table and Scope Stack (`SymbolTable.h`)

The Symbol Table acts as the compiler's dictionary. To handle nested blocks, IPAR uses a **stack of scope maps**:

```cpp
struct Symbol {
    std::string name;
    Type type;
    bool isConst;
    int stackOffset;
};

class SymbolTable {
    std::vector<std::unordered_map<std::string, Symbol>> m_scopes;
public:
    void enterScope() { m_scopes.emplace_back(); }
    void exitScope()  { m_scopes.pop_back(); }

    bool declare(const Symbol& sym) {
        auto& current = m_scopes.back();
        if (current.find(sym.name) != current.end()) {
            return false; // Redeclaration error!
        }
        current[sym.name] = sym;
        return true;
    }

    Symbol* lookup(const std::string& name) {
        for (auto it = m_scopes.rbegin(); it != m_scopes.rend(); ++it) {
            auto found = it->find(name);
            if (found != it->end()) return &found->second;
        }
        return nullptr; // Undefined identifier!
    }
};
```

When resolving a variable, the compiler searches from the innermost scope outwards.

---

### 21.3 Two-Pass Semantic Checking

To support functions calling other functions declared later in the same file, IPAR uses **two passes**:
- **Pass 1 (Function Hoisting)**: Traverses all top-level functions and registers their signatures in the global symbol table.
- **Pass 2 (Body Verification)**: Walks the statements inside each function body, validating expressions, variable declarations, and type compatibility.

---

### 21.4 Complete Code Example: Semantic Enforcement

```ipar
fn main() {
    const MAX_LIMIT = 100;
    MAX_LIMIT = 200; // Semantic error E2010!
}
```

Running `iparc check const_test.ipar`:
```text
error [E2010]: Cannot reassign to constant 'MAX_LIMIT'
  --> const_test.ipar:3:5
   |
 3 |     MAX_LIMIT = 200;
   |     ^^^^^^^^^
```

---

### 21.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `error [E0012]: Undefined variable 'val'` | Using a variable before declaring it. | Declare variables before use: `let val = 10;`. |
| `error [E2014]: Type mismatch: variable 'x' declared as 'int' cannot be assigned 'float'` | Incompatible assignment. | Ensure expressions match variable types. |

---

### Practical Exercises
1. Write a program that redeclares `let x = 1;` twice in the same block. Run `iparc check` to see the redeclaration diagnostic.
2. Verify that two different functions can declare variables with the same name without collision.

---

### Chapter Summary
- Semantic analysis guarantees that programs obey type, scope, and mutability rules.
- Scopes are managed using a stack of symbol tables.
- Two-pass checking enables out-of-order function declarations.

---

### Review Questions
1. Why can't the parser detect type mismatches?
2. How does the scope stack resolve identifier lookups?
3. What is function hoisting?
4. What error occurs when reassigning a `const` variable?
5. What are the two passes performed during semantic analysis?

---

# Chapter 22: Intermediate Representation (IR)

### Learning Objectives
By the end of this chapter, you will:
- Understand the role of Intermediate Representation (IR) in modern compilers.
- Learn the structure of IPAR 3-Address Code (3AC).
- Study Basic Blocks and Control Flow Graphs (CFG).
- Understand how complex nested AST expressions are flattened into linear IR instructions.

---

### 22.1 Why Use an Intermediate Representation?

If a compiler translated the AST directly to ARM64 machine code, adding support for a second CPU architecture (e.g. x86_64 or RISC-V) would require rewriting the entire code generator.

By introducing an **Intermediate Representation (IR)**:
- The frontend translates source code into IR.
- The backend translates IR into target machine code.
- To support $M$ source languages and $N$ target architectures, you need $M + N$ components instead of $M \times N$!

```text
IPAR Source ──► Frontend ──► IPAR IR ──► ARM64 Backend ──► Apple Silicon
                             IPAR IR ──► x86_64 Backend ──► Intel/AMD
```

---

### 22.2 Structure of IPAR IR (`IR.h`)

IPAR uses a **Three-Address Code (3AC)** representation:
- Each instruction has at most one operator and at most three operands (two inputs and one destination).
- Uses virtual registers (`%v0`, `%v1`, `%v2`, ...) that have infinite capacity.

```text
AST Expression:  let x = (a + b) * (c - d);

Flattened IR:
  %v0 = add %a, %b
  %v1 = sub %c, %d
  %v2 = mul %v0, %v1
  store %x, %v2
```

---

### 22.3 Basic Blocks and Control Flow Graphs

An IR program is organized into **Basic Blocks**:
- A basic block is a straight-line sequence of instructions with **one entry point** (at the top) and **one exit point** (at the bottom).
- Once the first instruction of a basic block executes, all instructions in the block execute in order without branching.
- Jumps and branches can only occur at the very end of a basic block.

```text
Block 0 (Entry):
    %v0 = cmp_gt %x, 10
    branch_cond %v0, Block1, Block2

Block 1 (Then):
    call _ipar_println_str, "Greater"
    jump Block3

Block 2 (Else):
    call _ipar_println_str, "Smaller"
    jump Block3

Block 3 (Exit):
    ret
```

---

### 22.4 Complete Code Example: Inspecting IR

Run:
```bash
iparc ir examples/loop.ipar
```

#### Output Excerpt:
```text
function main():
  entry:
    %v0 = const_int 1
    store %count, %v0
    jump loop_header
  loop_header:
    %v1 = load %count
    %v2 = const_int 5
    %v3 = cmp_le %v1, %v2
    branch_if %v3, loop_body, loop_exit
  loop_body:
    %v4 = load %count
    call _ipar_println_int, %v4
    %v5 = load %count
    %v6 = const_int 1
    %v7 = add %v5, %v6
    store %count, %v7
    jump loop_header
  loop_exit:
    ret_void
```

---

### 22.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| Missing terminator instruction in basic block | Control flow fell off the end of a block without a jump or ret. | Ensure all basic blocks end with a jump, conditional branch, or return. |

---

### Practical Exercises
1. Convert the expression `x = a + b * c - d / e;` into 3-address code instructions by hand.
2. Draw the Control Flow Graph (CFG) for an `if-else` statement using basic blocks.

---

### Chapter Summary
- IR bridges the gap between high-level language ASTs and hardware-specific machine code.
- IPAR IR uses Three-Address Code with infinite virtual registers.
- Code is divided into Basic Blocks connected by branch instructions to form a Control Flow Graph.

---

### Review Questions
1. What does 3AC stand for in compiler terminology?
2. What are the rules that define a Basic Block?
3. Why are virtual registers convenient during IR generation?
4. What instruction terminates a basic block that makes a decision?
5. How does IR reduce the effort of supporting multiple CPU architectures?

---

# Chapter 23: ARM64 Assembly Fundamentals

### Learning Objectives
By the end of this chapter, you will:
- Understand the ARM64 (AArch64) RISC architecture.
- Master general-purpose registers `X0` through `X30` and floating-point registers `D0` through `D31`.
- Learn the ARM64 load/store memory model.
- Understand stack frame prologue and epilogue sequences.

---

### 23.1 Overview of ARM64 Architecture

Modern Macs use Apple Silicon processors built on the ARM64 (AArch64) instruction set. Key architectural features:
- **RISC Philosophy**: Instructions have fixed 32-bit width (4 bytes) and perform simple, fast operations.
- **Load/Store Architecture**: Arithmetic operations can **only** occur between registers. Memory must be explicitly loaded into registers before computation.
- **64-bit Registers**: 31 general-purpose 64-bit registers designated as `X0` through `X30` (or `W0` through `W30` when using their lower 32 bits).

---

### 23.2 Register Roles and Conventions

| Register | Name / Role | Calling Convention (AAPCS64) |
| :--- | :--- | :--- |
| `X0`–`X7` | Arguments & Return Values | Caller-saved; `X0` holds integer return values |
| `X8` | Indirect Result Location | Used when returning structs larger than 16 bytes |
| `X9`–`X15` | Temporary Scratch Registers | Caller-saved; can be freely overwritten |
| `X16`–`X17` | Intra-procedure Call Scratch | Used by linkers and trampolines |
| `X18` | Platform Register | Reserved by macOS Darwin kernel |
| `X19`–`X28` | Callee-saved Registers | Must be preserved across function calls |
| `X29` (`FP`) | Frame Pointer | Holds base of current stack frame |
| `X30` (`LR`) | Link Register | Holds return address of the caller |
| `SP` | Stack Pointer | Current top of the stack (must be 16-byte aligned) |
| `XZR` | Zero Register | Always reads 0; discards written values |

---

### 23.3 Core AArch64 Instructions

#### 1. Arithmetic & Logic
```assembly
add x0, x1, x2      ; x0 = x1 + x2
sub x0, x1, x2      ; x0 = x1 - x2
mul x0, x1, x2      ; x0 = x1 * x2
sdiv x0, x1, x2     ; x0 = x1 / x2 (signed division)
and x0, x1, x2      ; x0 = x1 & x2
orr x0, x1, x2      ; x0 = x1 | x2
```

#### 2. Memory Load & Store
```assembly
ldr x0, [sp, #16]   ; Load 64 bits from stack address (SP + 16) into X0
str x0, [sp, #16]   ; Store 64 bits from X0 into stack address (SP + 16)
ldrb w0, [x1]       ; Load unsigned byte (char) into W0
strb w0, [x1]       ; Store byte from W0
```

#### 3. Control Flow
```assembly
cmp x0, x1          ; Compare X0 and X1, set condition flags (N, Z, C, V)
b.eq label          ; Branch if Equal (Z == 1)
b.ne label          ; Branch if Not Equal (Z == 0)
b.lt label          ; Branch if Less Than (signed)
b.gt label          ; Branch if Greater Than (signed)
b label             ; Unconditional branch
bl _function        ; Branch with Link (calls function, saves return address in LR)
ret                 ; Return to address in LR (X30)
```

---

### 23.4 Function Prologue and Epilogue

Every function in ARM64 follows a strict setup and teardown sequence:

```assembly
_my_function:
    ; === PROLOGUE ===
    stp x29, x30, [sp, #-32]!   ; Allocate 32 bytes on stack, save FP and LR
    mov x29, sp                 ; Set up new Frame Pointer

    ; === FUNCTION BODY ===
    str x0, [x29, #16]          ; Save argument 1 to local stack slot
    ...

    ; === EPILOGUE ===
    ldp x29, x30, [sp], #32     ; Restore FP and LR, reclaim 32 stack bytes
    ret                         ; Return to caller
```

> [!IMPORTANT]
> The macOS ARM64 ABI strictly requires the Stack Pointer `SP` to remain **16-byte aligned** at all times. Failure to align `SP` triggers an immediate bus error or hardware exception!

---

### 23.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `Bus error: 10` | Stack pointer was not 16-byte aligned before a function call. | Ensure all stack allocations are multiples of 16 (e.g. 16, 32, 48). |
| Register clobbering | Overwriting `X19`–`X28` without saving them in prologue. | Use scratch registers `X9`–`X15` or push callee-saved registers to stack. |

---

### Practical Exercises
1. Write by hand an ARM64 assembly routine that adds three numbers in `X0`, `X1`, and `X2` and returns the result in `X0`.
2. Inspect the disassembly of an IPAR binary using `otool -tvV <binary>`.

---

### Chapter Summary
- ARM64 is a 64-bit RISC load/store architecture with 31 general registers.
- `X0`–`X7` pass parameters and return values; `X29` is Frame Pointer; `X30` is Link Register.
- Function calls use `bl`; returns use `ret`.
- The stack pointer `SP` must always maintain 16-byte alignment.

---

### Review Questions
1. How many bytes wide is an ARM64 machine instruction?
2. What register holds the return address when calling a function with `bl`?
3. What is the role of register `XZR`?
4. What instruction loads a 64-bit value from memory into a register?
5. Why must the stack pointer be 16-byte aligned on macOS?

---

# Chapter 24: Machine-Code Encoding

### Learning Objectives
By the end of this chapter, you will:
- Understand how human-readable assembly instructions become raw binary bytes.
- Study the bit fields of 32-bit AArch64 instructions.
- Learn how the IPAR machine code encoder works (`compiler/src/codegen/MachineCodeEncoder.cpp`).
- Calculate the hex encoding of arithmetic, branch, and memory instructions by hand.

---

### 24.1 From Assembly to Binary Bytes

The CPU cannot read text like `add x0, x1, x2`. The CPU hardware consists of silicon logic gates that react exclusively to high and low electrical voltages representing binary bits (`0` and `1`).

In ARM64:
- Every instruction is represented by a **fixed 32-bit unsigned integer (4 bytes)**.
- In memory, these 4 bytes are stored in **little-endian** byte order.

---

### 24.2 Encoding Format: `ADD` Register

Consider the instruction:
```assembly
add x0, x1, x2
```

The ARMv8-A architecture manual defines the binary encoding format for `ADD (shifted register)`:

```text
 31 30 29 28 27 26 25 24 23 22 21 20 16 15  10 9   5 4   0
┌──┬──┬──┬──────────────┬──┬──┬──┬──────┬──────┬──────┬──────┐
│sf│ 0│ 0│ 0  1  0  1  1│ 0│ 0│ 0│  Rm  │imm6  │  Rn  │  Rd  │
└──┴──┴──┴──────────────┴──┴──┴──┴──────┴──────┴──────┴──────┘
```

- **`sf` (bit 31)**: `1` for 64-bit registers (`X`), `0` for 32-bit (`W`).
- **Opcode bits (30–21)**: `0001011000` (binary for ADD).
- **`Rm` (bits 20–16)**: Second source register ($X_2 = 2 = 00010_2$).
- **`imm6` (bits 15–10)**: Shift amount (`000000`).
- **`Rn` (bits 9–5)**: First source register ($X_1 = 1 = 00001_2$).
- **`Rd` (bits 4–0)**: Destination register ($X_0 = 0 = 00000_2$).

#### Bit Calculation:
```text
Bit 31:    1
Bits 30-21: 0001011000
Bits 20-16: 00010 (X2)
Bits 15-10: 000000
Bits 9-5:   00001 (X1)
Bits 4-0:   00000 (X0)

Full 32-bit binary:
1000 1011 0000 0010 0000 0000 0010 0000

Hexadecimal Representation:
0x8B020020
```

In little-endian bytes on disk: `20 00 02 8B`.

---

### 24.3 Inside `MachineCodeEncoder.cpp`

The IPAR compiler implements this bitwise math directly in C++:

```cpp
uint32_t MachineCodeEncoder::encodeAddRegister(int rd, int rn, int rm) {
    uint32_t sf = 1u << 31;            // 64-bit mode
    uint32_t opcode = 0b0001011000u << 21;
    uint32_t regM = (rm & 0x1F) << 16;
    uint32_t regN = (rn & 0x1F) << 5;
    uint32_t regD = (rd & 0x1F);
    return sf | opcode | regM | regN | regD;
}

uint32_t MachineCodeEncoder::encodeRet() {
    return 0xD65F03C0; // Fixed bit pattern for 'ret x30'
}
```

---

### 24.4 Encoding Function Calls (`BL`) and Returns (`RET`)

1. **`RET` (Return)**:
   - Opcode: `11010110010111110000001111000000` = `0xD65F03C0`.
2. **`BL` (Branch with Link)**:
   - Opcode bits: `100101` in bits 31–26.
   - Immediate: 26-bit signed PC-relative word offset in bits 25–0.
   - Calculates the relative distance from caller to callee divided by 4.

---

### 24.5 Common Errors & Solutions

| Error Message | Cause | Solution |
| :--- | :--- | :--- |
| `Illegal instruction: 4` | Emitting an invalid bit combination to CPU. | Verify bit masks against ARMv8 Architecture Reference Manual. |
| Target out of range | 26-bit branch offset exceeded maximum range ($\pm 128$ MB). | Use indirect branch via register `blr Xn` for long jumps. |

---

### Practical Exercises
1. Calculate the 32-bit hex word for `sub x0, x1, x2` using the SUB opcode mask.
2. Verify the hex bytes in an IPAR object file using `xxd -p <file.o>`.

---

### Chapter Summary
- Every ARM64 machine instruction is encoded as a 32-bit word.
- Registers are mapped into 5-bit fields (`0` to `31`).
- Opcode bitmasks determine the operation executed by the hardware ALU.
- Memory storage on Apple Silicon is little-endian.

---

### Review Questions
1. How many bits are allocated for a register index in an ARM64 instruction word?
2. What is the hexadecimal encoding of the ARM64 `ret` instruction?
3. What byte order is used by Apple Silicon for storing instructions?
4. What bit determines if an instruction operates on 32-bit (`W`) vs 64-bit (`X`) registers?
5. How is the destination address calculated in a `BL` instruction?

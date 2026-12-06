# IPAR Formal Language Specification

**Version:** 0.1.0-alpha  
**Author:** Ayush Suresh Ipar  
**Target:** Native ARM64 / Mach-O  

---

## 1. Introduction

IPAR is a statically typed, compiled programming language designed to deliver bare-metal performance, readable syntax, and direct machine code generation. This specification defines the syntax, lexical grammar, type rules, and execution semantics of IPAR.

---

## 2. Feature Status Matrix

To ensure absolute technical precision, this matrix distinguishes verified, working features from planned features.

| Language Feature | Status in v0.1.0-alpha | Description |
| :--- | :--- | :--- |
| **Top-level functions (`fn`)** | **Implemented** | Strongly typed functions with parameter lists & return types |
| **Variables (`let`)** | **Implemented** | Mutable variable bindings with explicit typing or inference |
| **Constants (`const`)** | **Implemented** | Immutable constants checked at semantic analysis |
| **Type Inference** | **Implemented** | Automatic type deduction from initializers (`let x = 10`) |
| **Conditionals (`if` / `else if` / `else`)** | **Implemented** | Boolean branch testing with short-circuit evaluation |
| **While loops (`while`)** | **Implemented** | Condition-driven iteration |
| **For loops (`for .. in ..`)** | **Implemented** | Half-open integer range iteration (`start..end`) |
| **Primitive Types** | **Implemented** | `int` (64-bit), `float` (64-bit), `bool`, `string`, `char`, `void` |
| **Standard I/O** | **Implemented** | `print(...)`, `println(...)`, `input()`, `ipar_exit(...)` |
| **Recursion** | **Implemented** | Function re-entrancy and stack frame management |
| **Rust-style Diagnostics** | **Implemented** | Colored caret reporting with error codes `E0001` - `E2023` |
| **Arrays & Slices (`[T]`)** | *Planned Feature* | Fixed-size and dynamic arrays scheduled for v1.1.0 |
| **Structs (`struct`)** | *Planned Feature* | Custom user-defined composite records |
| **Enums & Pattern Matching** | *Planned Feature* | Tagged unions and match expressions |
| **Module Import (`import`)** | *Planned Feature* | Multi-file compilation & package manager |
| **Exception / Result Handling** | *Planned Feature* | `Result<T, E>` and `try` expressions |

---

## 3. Lexical Grammar

### 3.1 Identifiers & Keywords
Identifiers begin with an ASCII letter or underscore `_`, followed by alphanumeric characters or underscores:
```text
Identifier ::= [a-zA-Z_][a-zA-Z0-9_]*
```

Reserved Keywords:
```text
fn      let     const   if      else    while   for     in
return  true    false   int     float   bool    string  char
void
```

### 3.2 Literals
- **Integer**: Sequence of digits (`[0-9]+`), stored as 64-bit signed two's-complement (`int64_t`).
- **Float**: Digits with a single decimal dot (`[0-9]+\.[0-9]+`), stored as 64-bit IEEE-754 double precision.
- **Boolean**: `true` (evaluated to 1) and `false` (evaluated to 0).
- **Character**: Single character enclosed in single quotes `'a'`, with escape sequences (`'\n'`, `'\t'`, `'\r'`, `'\\'`, `'\''`, `'\0'`).
- **String**: Double-quoted byte sequence `"Hello, IPAR"` supporting escape sequences.

### 3.3 Operators and Delimiters
- **Arithmetic**: `+`, `-`, `*`, `/`, `%`
- **Assignment**: `=`
- **Comparison**: `==`, `!=`, `<`, `<=`, `>`, `>=`
- **Logical**: `&&`, `||`, `!`
- **Range**: `..`
- **Return Type Arrow**: `->`
- **Delimiters**: `(`, `)`, `{`, `}`, `[`, `]`, `:`, `;`, `,`

### 3.4 Comments
- **Single-line**: Starts with `//` and extends to the newline.
- **Multi-line**: Starts with `/*` and ends with `*/`. Unterminated block comments trigger compiler error `E0001`.

---

## 4. Syntactic Grammar (EBNF)

```ebnf
Program         ::= ( FunctionDecl | GlobalVarDecl )* EOF ;

GlobalVarDecl   ::= VarDecl ;

FunctionDecl    ::= "fn" Identifier "(" [ ParamList ] ")" [ "->" Type ] Block ;

ParamList       ::= Param ( "," Param )* ;
Param           ::= Identifier ":" Type ;

Type            ::= "int" | "float" | "bool" | "string" | "char" | "void" | Identifier ;

Block           ::= "{" Statement* "}" ;

Statement       ::= VarDecl
                  | IfStmt
                  | WhileStmt
                  | ForStmt
                  | ReturnStmt
                  | Block
                  | ExprStmt ;

VarDecl         ::= ( "let" | "const" ) Identifier [ ":" Type ] [ "=" Expr ] ";" ;

IfStmt          ::= "if" Expr Block [ "else" ( IfStmt | Block ) ] ;

WhileStmt       ::= "while" Expr Block ;

ForStmt         ::= "for" Identifier "in" RangeExpr Block ;

ReturnStmt      ::= "return" [ Expr ] ";" ;

ExprStmt        ::= Expr [ ";" ] ;

Expr            ::= Assignment ;
Assignment      ::= Identifier "=" Assignment | LogicalOr ;
LogicalOr       ::= LogicalAnd ( "||" LogicalAnd )* ;
LogicalAnd      ::= Equality ( "&&" Equality )* ;
Equality        ::= Comparison ( ( "==" | "!=" ) Comparison )* ;
Comparison      ::= Range ( ( "<" | "<=" | ">" | ">=" ) Range )* ;
Range           ::= Term [ ".." Term ] ;
Term            ::= Factor ( ( "+" | "-" ) Factor )* ;
Factor          ::= Unary ( ( "*" | "/" | "%" ) Unary )* ;
Unary           ::= ( "-" | "!" ) Unary | Primary ;
Primary         ::= IntLiteral
                  | FloatLiteral
                  | StringLiteral
                  | CharLiteral
                  | "true"
                  | "false"
                  | Identifier [ "(" [ ArgList ] ")" ]
                  | "(" Expr ")" ;

ArgList         ::= Expr ( "," Expr )* ;
```

---

## 5. Type System

IPAR uses a nominal, monomorphic type system with local type inference:

1. **Primitive Types**:
   - `int`: Signed 64-bit integer (`-9,223,372,036,854,775,808` to `9,223,372,036,854,775,807`).
   - `float`: 64-bit floating point number.
   - `bool`: 1-byte logical boolean (`true` or `false`).
   - `char`: 8-bit ASCII character.
   - `string`: Pointer to null-terminated sequence of bytes stored in read-only data.
   - `void`: Unit type used for functions that return no value.

2. **Type Inference**:
   If a variable declaration omits the type annotation, the compiler infers the type directly from the initializer expression:
   ```ipar
   let count = 0;        // Inferred as int
   let rate = 4.5;       // Inferred as float
   let flag = true;      // Inferred as bool
   let msg = "Hello";    // Inferred as string
   ```

3. **Type Safety Rules**:
   - Implicit coercion between `int` and `string` is disallowed. Attempting `let x = 10 + " apples";` triggers error `E0013`.
   - Condition expressions in `if` and `while` must evaluate strictly to `bool`.
   - Reassignment to a `const` symbol is prohibited (`E2010`).

---

## 6. Execution & Entry Point

Every standalone IPAR binary requires an entry point named `main`:

```ipar
fn main() {
    // Execution starts here
}
```

The `main` function may return `void` or `int`. If declared as `void`, the compiler automatically inserts an exit status of `0` in the function epilogue.

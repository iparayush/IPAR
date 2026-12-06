# IPAR Formal Language Specification

**Version:** 0.1.0-alpha  
**Author:** Ayush Suresh Ipar  
**Targets:** Native macOS & Linux via LLVM IR (default); Experimental Integer-Only ARM64 Assembly (`--backend arm64`)

---

## 1. Introduction

IPAR is a statically typed, ahead-of-time compiled programming language designed for readable syntax, predictable memory behavior, and native machine-code execution. This specification defines the lexical structure, grammar, type rules, module resolution, and runtime semantics of IPAR `v0.1.0-alpha`.

---

## 2. Feature Status Matrix

| Language Feature | Status in v0.1.0-alpha | Description |
| :--- | :--- | :--- |
| **Top-level functions (`fn`)** | **Implemented** | Typed functions with parameter lists & optional `-> Type` (`void` default) |
| **Global & local bindings (`let`, `const`)** | **Implemented** | Mutable variables, immutable constants, and top-level globals |
| **Type inference** | **Implemented** | Local & global type deduction from initializers (`let x = 10;`) |
| **Conditionals (`if` / `else if` / `else`)** | **Implemented** | Boolean branching with short-circuit `&&` and `\|\|` evaluation |
| **Loops (`while`, `for .. in ..`)** | **Implemented** | Condition loops, half-open integer ranges `start..end`, `break`, `continue` |
| **Compound & update operators** | **Implemented** | `+=`, `-=`, `*=`, `/=`, `%=`, and postfix/prefix `++`, `--` |
| **Primitive types** | **Implemented** | `int` (64-bit), `float` (64-bit IEEE-754), `bool`, `string`, `char`, `void` |
| **Arrays (`[T]`, `[T; N]`)** | **Implemented** | Dynamic and fixed arrays, literals, `a[i]`, `a[i] = x`, `len()`, `push()`, bounds checks |
| **Structs (`struct`)** | **Implemented** | Named composite types, literal initialization, `.` field access & mutation |
| **Extended strings** | **Implemented** | Concatenation (`+`), comparisons (`==`, `!=`, `<`, `<=`, `>`, `>=`), `len(s)`, `s[i]`, `substring`, `to_string`, `parse_int` |
| **Error handling (`panic`, `assert`)** | **Implemented** | Runtime assertions and fatal errors with message & exit status |
| **Imports & standard library** | **Implemented** | Multi-file `import "file.ipar";` with cycle detection; `stdlib/{math,string,array,io}.ipar` + file I/O |
| **Tooling (`fmt`, `repl`)** | **Implemented** | Source formatter (`iparc fmt`) and interactive REPL (`iparc repl`) |
| **Diagnostics** | **Implemented** | TTY-aware colored caret errors (`E0001`–`E2035`, `W0001`) |
| **ARM64 assembly backend** | **Experimental** | Integer-only ARM64 emitter (`--backend arm64`); LLVM backend handles full feature set |
| **Enums & pattern matching** | *Planned (Post-v0.1)* | Tagged unions and `match` expressions |
| **Algebraic `Result<T, E>`** | *Planned (Post-v0.1)* | Checked error propagation values |

---

## 3. Lexical Grammar

### 3.1 Identifiers & Keywords

```text
Identifier ::= [a-zA-Z_][a-zA-Z0-9_]*
```

Reserved keywords:
```text
fn       let      const    if       else     while    for      in
return   break    continue struct   import   true     false    int
float    bool     string   char     void
```

### 3.2 Literals
- **Integer**: Sequence of decimal digits (`[0-9]+`), stored as signed 64-bit two's-complement (`int64_t`).
- **Float**: Digits with decimal point (`[0-9]+\.[0-9]+`), stored as IEEE-754 64-bit `double`.
- **Boolean**: `true` and `false`.
- **Character**: Single character or escape sequence inside `'...'` (`\n`, `\t`, `\r`, `\\`, `\'`, `\0`).
- **String**: Double-quoted UTF-8 sequence `"..."` supporting escape sequences (`\"`, `\n`, `\t`, `\r`, `\\`, `\0`).

### 3.3 Operators and Delimiters
- **Arithmetic**: `+`, `-`, `*`, `/`, `%`
- **Assignment & Update**: `=`, `+=`, `-=`, `*=`, `/=`, `%=`, `++`, `--`
- **Comparison**: `==`, `!=`, `<`, `<=`, `>`, `>=`
- **Logical**: `&&`, `||`, `!`
- **Range & Member**: `..`, `.`
- **Return Arrow**: `->`
- **Delimiters**: `(`, `)`, `{`, `}`, `[`, `]`, `:`, `;`, `,`

### 3.4 Comments
- **Single-line**: `// ...` until newline.
- **Multi-line**: `/* ... */` (unterminated triggers `E0001`).

---

## 4. Syntactic Grammar (EBNF)

```ebnf
Program         ::= ( ImportDecl | StructDecl | FunctionDecl | GlobalVarDecl )* EOF ;

ImportDecl      ::= "import" StringLiteral ";" ;
StructDecl      ::= "struct" Identifier "{" [ FieldList ] "}" ;
FieldList       ::= Field ( "," Field )* [ "," ] ;
Field           ::= Identifier ":" Type ;

GlobalVarDecl   ::= VarDecl ;
FunctionDecl    ::= "fn" Identifier "(" [ ParamList ] ")" [ "->" Type ] Block ;
ParamList       ::= Param ( "," Param )* ;
Param           ::= Identifier ":" Type ;

Type            ::= "int" | "float" | "bool" | "string" | "char" | "void"
                  | Identifier
                  | "[" Type [ ";" IntLiteral ] "]" ;

Block           ::= "{" Statement* "}" ;

Statement       ::= VarDecl
                  | IfStmt
                  | WhileStmt
                  | ForStmt
                  | ReturnStmt
                  | BreakStmt
                  | ContinueStmt
                  | Block
                  | ExprStmt ;

VarDecl         ::= ( "let" | "const" ) Identifier [ ":" Type ] [ "=" Expr ] ";" ;
IfStmt          ::= "if" Expr Block [ "else" ( IfStmt | Block ) ] ;
WhileStmt       ::= "while" Expr Block ;
ForStmt         ::= "for" Identifier "in" Expr Block ;
ReturnStmt      ::= "return" [ Expr ] ";" ;
BreakStmt       ::= "break" ";" ;
ContinueStmt    ::= "continue" ";" ;
ExprStmt        ::= Expr ";" ;

Expr            ::= Assignment ;
Assignment      ::= Unary [ ( "=" | "+=" | "-=" | "*=" | "/=" | "%=" ) Assignment ] ;
LogicalOr       ::= LogicalAnd ( "||" LogicalAnd )* ;
LogicalAnd      ::= Equality ( "&&" Equality )* ;
Equality        ::= Comparison ( ( "==" | "!=" ) Comparison )* ;
Comparison      ::= Range ( ( "<" | "<=" | ">" | ">=" ) Range )* ;
Range           ::= Term [ ".." Term ] ;
Term            ::= Factor ( ( "+" | "-" ) Factor )* ;
Factor          ::= Unary ( ( "*" | "/" | "%" ) Unary )* ;
Unary           ::= ( "-" | "!" | "++" | "--" ) Unary | Postfix ;
Postfix         ::= Primary ( "(" [ ArgList ] ")"
                            | "[" Expr "]"
                            | "." Identifier
                            | "++"
                            | "--" )* ;
Primary         ::= IntLiteral | FloatLiteral | StringLiteral | CharLiteral
                  | "true" | "false"
                  | "[" [ ArgList ] "]"
                  | Identifier [ "{" [ StructInitList ] "}" ]
                  | "(" Expr ")" ;

StructInitList  ::= Identifier ":" Expr ( "," Identifier ":" Expr )* [ "," ] ;
ArgList         ::= Expr ( "," Expr )* ;
```

---

## 5. Type System & Semantics

1. **Primitives**: `int` (`int64_t`), `float` (`double`), `bool` (`i1`), `char` (`i8`), `string` (`const char*`), `void`.
2. **Arrays**:
   - `[T]` is a heap-allocated dynamic array (`len(a)` and `push(a, val)` supported).
   - `[T; N]` is a fixed-length array (length `N` checked against literal initialization; `push` disallowed with `E2028`).
   - All element reads/writes (`a[i]`, `a[i] = v`) perform runtime bounds checks (`0 <= i < len`).
3. **Structs**: Declared with `struct Name { field: Type, ... }`. Initialized with `Name { field: expr, ... }` with all fields required (`E2033`, `E2035`). Passed by pointer reference in runtime calls so field mutations persist.
4. **Control-Flow Safety**:
   - `break` and `continue` must appear inside a loop (`E2024`, `E2025`).
   - Non-void functions must return on all execution paths (`E2022`).
   - `&&` and `||` perform guaranteed short-circuit evaluation.

---

## 6. Execution & Entry Point

Every standalone executable requires `fn main()`:

```ipar
fn main() {
    println("Hello, IPAR!");
}
```

`main` may return `void` (defaulting to exit code `0`) or `int`.

# IPAR Compiler Error Diagnostic Index

The IPAR compiler (`iparc`) reports structured errors and warnings with source locations, highlighted spans, and color support (`--color=auto|always|never`, respects `NO_COLOR` and non-TTY output).

---

## Lexer Diagnostics

| Code | Severity | Description | Help & Remediation |
| :--- | :--- | :--- | :--- |
| `E0001` | Error | Unterminated block comment | Add `*/` to close the comment block. |
| `E0002` | Error | Number literal out of range | Ensure integer or float literal fits in 64-bit storage. |
| `E0003` | Error | Unterminated string literal | Add closing `"` on the same line. |
| `E0004` | Error | Unterminated escape sequence | Complete escape after `\` before end of line. |
| `E0005` | Error | Empty character literal | Provide a character between `'...'`. |
| `E0006` | Error | Unclosed character literal | Add closing `'`. |
| `E0007` | Error | Unexpected character `&` | Use `&&` for logical AND. |
| `E0008` | Error | Unexpected character `\|` | Use `\|\|` for logical OR. |
| `E0009` | Error | Unexpected character | Remove illegal source character. |
| `W0001` | Warning | Unknown escape sequence | Use standard escapes (`\n`, `\t`, `\r`, `\\`, `\'`, `\"`, `\0`). |

---

## Parser & Driver Diagnostics

| Code | Description | Help & Remediation |
| :--- | :--- | :--- |
| `E1001` | Unexpected token | Check punctuation, semicolons, and matched braces. |
| `E1002` | Expected type name | Valid types: `int`, `float`, `bool`, `string`, `char`, `void`, `[T]`, `[T; N]`, or struct name. |
| `E1003` | Constant missing initializer | `const <name> = <val>;` requires an initial value. |
| `E1004` | Invalid range in `for` loop | Range syntax: `for i in start..end { ... }`. |
| `E1005` | Unexpected token at top-level | Top level allows `import`, `struct`, `fn`, `let`, or `const`. |
| `E1006` | Invalid assignment target | Can only assign to mutable variables, array elements, or struct fields. |
| `E1007` | Expected expression | Check expression syntax. |
| `E1008` | Circular import detected | Break the cycle between imported `.ipar` files. |
| `E1009` | Imported file not found | Verify relative path or `stdlib/` module name. |

---

## Semantic Diagnostics

| Code | Description | Help & Remediation |
| :--- | :--- | :--- |
| `E0012` | Undefined variable | Declare variable with `let` or `const` before referencing. |
| `E0013` | Incompatible binary types | Binary operators require compatible operand types. |
| `E2001` | Duplicate function definition | Rename or change parameter types to avoid conflict. |
| `E2002` | Invalid operator on operands | Arithmetic requires numeric types (`+` also allows `string`). |
| `E2003` | Comparing incompatible types | Cannot compare values of mismatched types. |
| `E2004` | Comparison requires ordered types | `<`, `<=`, `>`, `>=` require `int`, `float`, or `string`. |
| `E2005` | Logical operator requires bool | `&&` and `\|\|` require boolean operands. |
| `E2006` | Unary negation requires number | `-` applies only to `int` or `float`. |
| `E2007` | Unary not requires bool | `!` requires a `bool` operand. |
| `E2008` | Undefined function call | Declare function or import defining module first. |
| `E2009` | Argument count/type mismatch | Match function parameter count and types. |
| `E2010` | Reassignment to constant | Variables declared with `const` cannot be modified. |
| `E2011` | Assignment type mismatch | Assigned value must match target variable type. |
| `E2012` | Range start not integer | Start expression in `for` range must be `int`. |
| `E2013` | Range end not integer | End expression in `for` range must be `int`. |
| `E2014` | Declaration type mismatch | Declared annotation does not match initializer type. |
| `E2015` | Missing type or initializer | Specify `: Type` or `= expr`. |
| `E2016` | Duplicate variable in scope | Choose a distinct variable name in the same block. |
| `E2017` | `if` condition not boolean | Condition expression must evaluate to `bool`. |
| `E2018` | `while` condition not boolean | Condition expression must evaluate to `bool`. |
| `E2019` | `return` outside function | `return` is only valid inside `fn` bodies. |
| `E2020` | Void function returning value | Remove return value or add `-> Type` to function signature. |
| `E2021` | Return type mismatch | Returned expression must match function return type. |
| `E2022` | Non-void function missing return | Return a value on every execution path. |
| `E2023` | Duplicate parameter name | Function parameter names must be unique. |
| `E2024` | `break` outside of loop | Only use `break` inside `while` or `for` bodies. |
| `E2025` | `continue` outside of loop | Only use `continue` inside `while` or `for` bodies. |
| `E2026` | Untyped empty array literal | Provide `: [T]` annotation on empty `[]`. |
| `E2027` | Array literal element mismatch | All elements or fixed-array size must match declared element type/count. |
| `E2028` | Invalid array/index operation | Indexing requires array or string; `push` requires dynamic `[T]`. |
| `E2029` | Array/string index not `int` | Index expressions must evaluate to `int`. |
| `E2030` | Duplicate struct definition | Rename duplicate `struct`. |
| `E2031` | Duplicate struct field | Field names in struct definitions and literals must be unique. |
| `E2032` | Unknown type | Check spelling or missing `import` for referenced struct type. |
| `E2033` | Missing struct literal field | Initialize every field declared in the `struct`. |
| `E2034` | Member access on non-struct | `.` requires an expression of struct type. |
| `E2035` | Unknown struct field | Field does not exist on the target struct definition. |

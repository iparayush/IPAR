# IPAR Compiler Error Diagnostic Index

The IPAR compiler provides detailed, structured error codes and messages to help developers quickly locate and resolve bugs.

---

## Lexer Diagnostics

| Code | Description | Help & Remediation |
| :--- | :--- | :--- |
| `E0001` | Unterminated block comment | Add `*/` to close the comment block. |
| `E0002` | Number literal out of range | Ensure the integer or float literal fits in 64-bit storage. |
| `E0003` | Unterminated string literal | Add closing quote `"` on the same line. |
| `E0004` | Unterminated escape sequence | Check trailing `\` at line end. |
| `E0005` | Empty character literal | Use a character inside `'...'`. |
| `E0006` | Unclosed character literal | Add closing single quote `'`. |
| `E0007` | Unexpected character `&` | Use `&&` for logical AND. |
| `E0008` | Unexpected character `\|` | Use `\|\|` for logical OR. |
| `E0009` | Unexpected character | Remove illegal character. |

---

## Parser Diagnostics

| Code | Description | Help & Remediation |
| :--- | :--- | :--- |
| `E1001` | Unexpected token | Check punctuation, semicolons, and matched braces. |
| `E1002` | Expected type name | Valid types: `int`, `float`, `bool`, `string`, `char`, `void`. |
| `E1003` | Constant missing initializer | `const <name> = <val>;` requires an initial value. |
| `E1004` | Invalid range in for loop | Range syntax: `for i in start..end`. |
| `E1005` | Unexpected token at top-level | Top level only allows `fn`, `let`, or `const`. |
| `E1006` | Invalid assignment target | Can only assign to mutable variable identifiers. |
| `E1007` | Expected expression | Check expression syntax. |

---

## Semantic Diagnostics

| Code | Description | Help & Remediation |
| :--- | :--- | :--- |
| `E0012` | Undefined variable | Declare variable with `let` or `const` before referencing. |
| `E0013` | Incompatible arithmetic types | Cannot apply operator between mismatched types. |
| `E2001` | Duplicate function definition | Function with matching parameter types already exists. |
| `E2002` | Invalid operator on operands | Numeric operators require `int` or `float`. |
| `E2003` | Comparing incompatible types | Cannot compare values of different types. |
| `E2004` | Comparison requires numbers | `<`, `>`, `<=`, `>=` require numbers. |
| `E2005` | Logical operator requires bool | `&&` and `\|\|` require boolean operands. |
| `E2006` | Unary negation requires number | Cannot negate non-numeric value. |
| `E2007` | Unary not requires bool | `!` requires a boolean operand. |
| `E2008` | Undefined function call | Ensure function is declared. |
| `E2009` | No matching overload | Check function argument types and count. |
| `E2010` | Reassignment to constant | Variables declared with `const` are immutable. |
| `E2011` | Assignment type mismatch | Assigned value type does not match variable type. |
| `E2012` | Range start not integer | Range start expression must evaluate to `int`. |
| `E2013` | Range end not integer | Range end expression must evaluate to `int`. |
| `E2014` | Variable declaration type mismatch | Declared type does not match initializer type. |
| `E2015` | Missing type or initializer | Variable needs explicit `: type` or `= init`. |
| `E2016` | Duplicate variable in scope | Variable already defined in this block. |
| `E2017` | If condition not boolean | Condition must evaluate to `bool`. |
| `E2018` | While condition not boolean | Condition must evaluate to `bool`. |
| `E2019` | Return outside function | `return` is only valid inside function bodies. |
| `E2020` | Void function returning value | Void functions must not return a value. |
| `E2021` | Return type mismatch | Returned value does not match declared return type. |
| `E2022` | Non-void function missing return | Function must return a value. |
| `E2023` | Duplicate parameter name | Parameters must have unique names. |

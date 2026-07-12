# The Complete IPAR Programming Guide

Welcome to the definitive guide and reference book for the **IPAR** programming language. Whether you are a beginner writing your first script or an experienced developer working on packages, this guide covers everything you need to know to write, format, test, and distribute IPAR code.

---

## Table of Contents
1. [Core Philosophy](#1-core-philosophy)
2. [Getting Started](#2-getting-started)
3. [Language Guide & Syntax Reference](#3-language-guide--syntax-reference)
   - [Variables & Assignments](#variables--assignments)
   - [Data Types & Literals](#data-types--literals)
   - [Operators](#operators)
   - [Control Flow](#control-flow)
   - [Loops](#loops)
   - [Functions & Recursion](#functions--recursion)
   - [Built-in Functions](#built-in-functions)
   - [Comments](#comments)
4. [The Package Manager (`ipm`)](#4-the-package-manager-ipm)
5. [Ecosystem & Developer Tools](#5-ecosystem--developer-tools)
6. [Program Portfolio (Examples)](#6-program-portfolio-examples)

---

## 1. Core Philosophy

IPAR is designed to be **highly readable, modern, and friendly to beginners**. It combines standard symbol-based expressions (`=`, `==`, `+`, `*`) with clear English block structure keywords (`Function`, `End`, `If`, `While`). 

Unlike older languages, IPAR does not require line ending semicolons `;` or trailing periods `.`, and blocks are cleanly terminated with a unified `End` keyword.

---

## 2. Getting Started

### Installation
You can install the IPAR interpreter globally from your project root:
```bash
pip install .
```
This registers the global CLI commands `ipar` and `ipm`.

### Rebuilding Standalone Binaries
If you want to package the interpreter as a standalone executable (no Python installation required):
```bash
python3 build.py
```
This outputs compiled executables to the `dist/` directory. Copy them to your system path to update them globally:
```bash
sudo cp dist/ipar /usr/local/bin/
sudo cp dist/ipm /usr/local/bin/
```

### Running Your First Script
Create a file named `hello.ipar`:
```ipar
Note My first IPAR program
Show("Hello World!")
```
Run it via the CLI:
```bash
ipar hello.ipar
```

### Interactive REPL
To run code interactively, type `ipar` in your shell:
```bash
$ ipar
IPAR REPL. Write statements and press Enter.
Type 'exit()' to quit.

>>> Set x = 10
>>> Show(x * 5)
50
```

---

## 3. Language Guide & Syntax Reference

### Variables & Assignments
Variables are created and assigned using the `Set` keyword and the equals `=` sign:
```ipar
Set x = 5
Set message = "Hello"
```
To modify numbers, you can also use `Increase` and `Decrease`:
```ipar
Increase x by 1
Decrease x by 2
```

### Data Types & Literals
IPAR supports six native data types:

| Type | Literal Syntax | Description |
|---|---|---|
| **String** | `"Hello"` | Double-quoted text strings |
| **Integer** | `123` or `-5` | Whole numbers |
| **Float** | `12.5` | Decimal numbers |
| **Boolean** | `True` or `False` | Logical truth values |
| **Null** | `Null` | Representation of empty/null values |
| **List** | `[1, 2, 3]` | Ordered list collection |
| **Map** | `{"name": "Ayush", "age": 22}` | Key-value dictionary |

### Operators
IPAR supports standard arithmetic, comparison, and logical operators.

#### Arithmetic
- `+` : Addition or String Concatenation (`"Hello " + "World"` -> `"Hello World"`)
- `-` : Subtraction
- `*` : Multiplication
- `/` : Division (raises runtime error on division by zero)
- `%` : Modulo remainder division

#### Comparisons
All comparisons evaluate to `True` or `False`:
- `==` : Equals
- `!=` : Not equals
- `>` : Greater than
- `<` : Less than
- `>=` : Greater than or equal to (At least)
- `<=` : Less than or equal to (At most)

#### Logical
- `and` : Evaluates to True if both sides are True
- `or` : Evaluates to True if at least one side is True
- `not` : Inverts a Boolean value

### Control Flow
Conditional blocks are introduced by `If`, `ElseIf`, and `Else`. Statements are separated by newlines and the block ends with `End`:

```ipar
If score >= 90
    Show("Grade A")
ElseIf score >= 80
    Show("Grade B")
Else
    Show("Grade F")
End
```

### Loops

#### While Loop
Runs continuously as long as the condition remains `True`:
```ipar
Set count = 1
While count <= 5
    Show("Count is", count)
    Set count = count + 1
End
```

#### For Loop
Iterates over each item inside a list:
```ipar
Set items = ["Apple", "Mango", "Banana"]
For fruit in items
    Show("I love", fruit)
End
```

### Functions & Recursion
Functions are declared using the `Function` keyword, followed by the function name and parameter list in parentheses. They return values using the `Return` keyword:

```ipar
Function calculateInterest(principal, rate, time)
    Return (principal * rate * time) / 100
End

Set interest = calculateInterest(1000, 5, 2)
Show(interest)
```

Functions support full recursion (functions calling themselves):
```ipar
Function fibonacci(n)
    If n <= 1
        Return n
    End
    Return fibonacci(n - 1) + fibonacci(n - 2)
End
```

### Built-in Functions

#### `Show(value1, value2, ...)` or `Print(value1, value2, ...)`
Prints all values to stdout separated by spaces:
```ipar
Show("Hello", 42, [1, 2])
```

#### `Input(prompt)`
Displays a prompt and reads input from standard input:
```ipar
Set name = Input("Enter username: ")
```

#### `Length(value)`
Returns the length of a String, List, or Map:
```ipar
Show(Length("Ayush"))   # 5
Show(Length([1, 2]))    # 2
```

#### `Type(value)`
Returns a String representing the value's type name:
```ipar
Show(Type(10))          # "number"
Show(Type("hi"))        # "string"
Show(Type(True))        # "boolean"
Show(Type(Null))        # "null"
```

### Comments
Comments start with the keyword `Note` and run up to the end of the line:
```ipar
Note This is an IPAR comment and will be completely ignored.
```

---

## 4. The Package Manager (`ipm`)

IPAR includes a dedicated package manager (`ipm`) to initialize packages, download registry modules, and execute multi-file configurations.

### `ipm init`
Bootstraps a package directory by generating an `ipm.json` file and a default `main.ipar` script.

### `ipm install <package>`
Downloads dependencies into the local `ipm_packages/` directory. Built-in mock registry packages:
- `math`: square and absolute helper functions.
- `utils`: min and max comparisons.

```bash
$ ipm install math
Installing 'math'...
Successfully installed 'math' and updated ipm.json.
```

### `ipm run`
Pre-loads all files in `ipm_packages/` and runs the main entry file (`main.ipar` by default).

---

## 5. Ecosystem & Developer Tools

### Syntax Highlight (VS Code)
Color mappings for `.ipar` extensions are located under `editors/vscode/`. 

### Formatting Code
Format any script cleanly via the command line:
```bash
# Print formatted code to stdout
ipar format my_file.ipar

# Format the file in-place
ipar format my_file.ipar --in-place
```

### LSP Language Server
Real-time diagnostics and parser error logging are supported. Start the server using:
```bash
ipar lsp
```

---

## 6. Program Portfolio (Examples)

### 1. FizzBuzz Implementation
```ipar
Note FizzBuzz in IPAR

Set i = 1
While i <= 30
    Set fizz = (i % 3 == 0)
    Set buzz = (i % 5 == 0)

    If fizz and buzz
        Show("FizzBuzz")
    ElseIf fizz
        Show("Fizz")
    ElseIf buzz
        Show("Buzz")
    Else
        Show(i)
    End

    Set i = i + 1
End
```

### 2. Interactive Store Budget Calculator
```ipar
Note Compute shopping total and check against budget

Set budget = 100
Set total = 0
Set prices = [25.5, 30.0, 15.2, 45.0]

For price in prices
    Set total = total + price
End

Show("Your total bill is:", total)
If total > budget
    Show("Alert: You exceeded your budget by", total - budget)
Else
    Show("Success: You stayed within your budget! Remaining:", budget - total)
End
```

### 3. User Login Validator
```ipar
Note Validates username and age for account creation

Set username = Input("Enter new username: ")
Set age = Input("Enter age: ")

If Length(username) < 3
    Show("Error: Username must be at least 3 characters.")
ElseIf age < 18
    Show("Error: You must be 18 or older to register.")
Else
    Show("Welcome", username + "! Registration complete.")
End
```

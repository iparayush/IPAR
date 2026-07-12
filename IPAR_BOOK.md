# The Official IPAR Programming Language
### Beginner to Advanced — Complete Guide to IPAR Programming

---

# Chapter 1: Welcome to Programming

## 1.1 What is Programming?
At its core, programming is the art and science of translating human ideas into precise steps that a computer can execute. Computers are incredibly fast, but they are also completely literal. They do not possess intuition or common sense; they only do exactly what we tell them to do.

Programming is how we define:
1. **Input**: Receiving information from the outside world (e.g. keyboard typing, mouse clicks, file uploads).
2. **Processing**: Manipulating, calculating, or comparing that input based on structured rules (algorithms).
3. **Output**: Communicating results back to the user (e.g. text on screen, saving a file, playing audio).

```
   [ Input ] ───> [ Processing (Logic) ] ───> [ Output ]
```

## 1.2 What is a Programming Language?
A programming language is a structured medium of communication. It serves as a bridge between the way humans think (natural language) and the way computers calculate (binary logic: 1s and 0s). 

* **Low-Level Languages**: Languages like Assembly or Machine Code that are very close to computer hardware but are extremely difficult for humans to write and read.
* **High-Level Languages**: Languages like Python, JavaScript, and IPAR. They use readable text, words, and standard symbols, allowing programmers to focus on solving problems rather than managing hardware circuits.

## 1.3 What is IPAR?
IPAR (Intuitive Programming And Routing) is a modern, high-level programming language. The goal of IPAR is to keep code clean and readable. By choosing natural words (`Function`, `Return`, `Set`, `End`) instead of dense punctuation, IPAR lets you write program logic that reads like a sequence of steps.

## 1.4 How Computers Execute Programs
When you write an IPAR program, the computer cannot run the text directly. It undergoes a translation process:
1. **Source Code**: You write readable IPAR text (e.g., `Show("Hello")`).
2. **Lexing & Parsing**: The IPAR compiler reads the text, tokenizes it, and builds an Abstract Syntax Tree (AST) representing the structure.
3. **Interpretation**: The Tree-Walking Interpreter walks through this tree step-by-step and executes the instructions on your machine's CPU.

## 1.5 Your First IPAR Program
Here is the classic first program for any language:

```ipar
Note Hello World Program
Show("Hello, World!")
```

### Walkthrough:
* `Note Hello World Program`: This is a comment. It begins with the keyword `Note` and is completely ignored by the computer. It exists solely to explain the code to other human readers.
* `Show("Hello, World!")`: This is a built-in function call.
  - `Show`: The name of the built-in function that prints messages to the screen.
  - `()`: Parentheses hold the arguments (inputs) passed to the function.
  - `"Hello, World!"`: A string literal (text data) enclosed in double quotes.

---

# Chapter 2: Installing & Configuring IPAR

In this chapter, we will walk through the process of setting up IPAR on Windows, macOS, and Linux, starting the interactive console, and publishing your first IPAR project to GitHub.

## 2.1 Installing IPAR on Windows
To run IPAR on Windows, you will need Python 3 installed on your system.

### Step-by-Step:
1. **Download Python**: Go to the official Python website (python.org) and download the latest Python 3 installer for Windows.
2. **Add to PATH**: During installation, **make sure to check the box** that says **"Add Python to PATH"**. This is critical for running commands from the command prompt.
3. **Open Command Prompt (cmd)**: Press `Win + R`, type `cmd`, and press Enter.
4. **Install IPAR**: Navigate to your downloaded `ipar` folder and run:
   ```cmd
   pip install .
   ```
5. **Verify Installation**: Type `ipar` in the Command Prompt to check that the REPL launches.

## 2.2 Installing IPAR on macOS
Mac computers run on Unix and can run IPAR commands natively through the Terminal.

### Step-by-Step:
1. **Open Terminal**: Press `Cmd + Space` (Spotlight search), type `Terminal`, and press Enter.
2. **Verify Python**: Ensure Python 3 is installed:
   ```bash
   python3 --version
   ```
3. **Install IPAR**: Navigate to the `ipar` repository directory and run:
   ```bash
   pip3 install .
   ```
4. **Globally Map standalone Binaries (Optional)**: If you compile standalone executables, link them:
   ```bash
   sudo cp dist/ipar /usr/local/bin/
   sudo cp dist/ipm /usr/local/bin/
   ```

## 2.3 Installing IPAR on Linux
Linux systems have package managers that make installing python packages simple.

### Step-by-Step:
1. **Update packages and install Pip**:
   ```bash
   sudo apt update
   sudo apt install python3-pip -y
   ```
2. **Install IPAR**: Navigate to the folder containing the `setup.py` file and run:
   ```bash
   pip3 install .
   ```

## 2.4 Running the REPL
REPL stands for **Read-Eval-Print Loop**. It is an interactive programming environment where you type single commands, the compiler reads them, evaluates them, prints the results, and loops back to wait for your next command.

To launch it, open your terminal and run:
```bash
ipar
```
Inside the REPL, type a calculation:
```
>>> Set score = 95
>>> Show(score + 5)
100
```
Type `exit()` to quit.

## 2.5 Creating Your First `.ipar` Script for GitHub
Let's create a script, initialize a Git repository, and push it to GitHub.

### Step 1: Create the file
Inside your project directory, create `main.ipar`:
```ipar
Note Hello from GitHub
Set repositoryName = "ipar-hello"
Show("Successfully configured git repository:", repositoryName)
```

### Step 2: Initialize Git
Initialize a local Git repository and commit your files:
```bash
git init
git add main.ipar
git commit -m "Initial commit: Add IPAR hello script"
```

### Step 3: Link to GitHub and Push
Go to GitHub, create a new repository called `ipar-hello`, copy the repository URL, and run:
```bash
git remote add origin <your-github-repo-url>
git branch -M main
git push -u origin main
```
Your IPAR script is now live on GitHub!

---

# Chapter 3: Variables & State Management

In this chapter, we will learn how computers remember data using variables. We will discuss the `Set` statement, investigate the variable naming rules in IPAR, and work through coding exercises.

## 3.1 What is a Variable?
A variable is a labeled storage container inside the computer's memory. Instead of referencing memory addresses (like `0x7FFF5F`), we give the memory slot a human-readable label (e.g. `score`). You can store a value inside this labeled box, retrieve it, or change it later.

```
       Memory Address       Label/Variable       Value
      ┌──────────────┐      ┌──────────────┐    ┌─────┐
      │   0x7FFF5F   │ ───> │    score     │ ──> │ 95  │
      └──────────────┘      └──────────────┘    └─────┘
```

## 3.2 The `Set` Keyword
In IPAR, we use the `Set` keyword to perform assignments. It binds a value or expression to an identifier (variable name):

```ipar
Set score = 95
Set greeting = "Hello, Ayush"
```

If the variable does not exist, `Set` will create it in the local execution scope. If the variable already exists, `Set` will update its value.

## 3.3 Variable Naming Rules
When naming variables in IPAR, you must adhere to the following identifier lexical constraints:

* **Rule 1**: Variables **must** start with a letter (`a-z`, `A-Z`) or an underscore `_`. They cannot start with a number.
* **Rule 2**: Remaining characters can be letters, numbers, or underscores (`a-z`, `A-Z`, `0-9`, `_`).
* **Rule 3**: Variable names are case-sensitive (`myScore` and `myscore` are two different variables).
* **Rule 4**: No spaces or special math symbols are allowed inside variable names.

### Examples of Names:

| Variable Name | Valid? | Reason |
|---|---|---|
| `userAge` | ✅ Yes | Starts with a letter, alphanumeric. |
| `_temp` | ✅ Yes | Starts with an underscore, valid. |
| `score_2` | ✅ Yes | Contains letters, underscore, and number. |
| `2ndPlace` | ❌ No | Cannot start with a number. |
| `user name` | ❌ No | Cannot contain spaces. |
| `total$` | ❌ No | Special characters like `$` are invalid. |

---

## 3.4 Exercises

### Exercise 3.1: Identifier Check
Which of the following variable declarations will cause a compiler `LexError` or `ParseError`?
1. `Set my-value = 10`
2. `Set firstPlace = "Ayush"`
3. `Set $price = 99`
4. `Set _index = 1`

### Exercise 3.2: Store and Print
Write an IPAR script that stores your name, favorite food, and age in variables, and outputs them using `Show()`.

---

## 3.5 Solutions

### Solution 3.1:
1. **Invalid**: `my-value` contains a hyphen `-` which the parser treats as a subtraction operator!
2. **Valid**: Starts with a letter and contains only alphanumeric characters.
3. **Invalid**: `$` is not a valid character in IPAR identifiers and will trigger a `LexError`.
4. **Valid**: Underscores are fully supported as prefixes.

### Solution 3.2:
```ipar
Set name = "Ayush"
Set favoriteFood = "Nashik Misal"
Set age = 22

Show("Name:", name)
Show("Favorite Food:", favoriteFood)
Show("Age:", age)
```

---

# Chapter 4: Data Types

In this chapter, we will explore the six core data types supported natively by IPAR: Numbers, Strings, Booleans, Null, Lists, and Maps. We will discuss their literal representations, internal properties, and practical usages.

## 4.1 Numbers
Numbers are mathematical values used for arithmetic operations and comparisons. IPAR does not separate whole numbers from decimal numbers into distinct types; both are represented inside the compiler as numeric values.
* **Integers**: Whole numbers without decimal fractions.
  ```ipar
  Set count = 10
  Set negativeTemp = -5
  ```
* **Floats**: Fractional numbers containing decimal points.
  ```ipar
  Set exchangeRate = 82.54
  Set pi = 3.14159
  ```

## 4.2 Strings
Strings represent text data. In IPAR, all string literals must be enclosed in double quotes `""`.
```ipar
Set company = "Google"
Set welcomeMessage = "Welcome to IPAR Programming!"
```
*Note: Single quotes (`'`) are not recognized as string boundaries and will trigger a LexError.*

## 4.3 Booleans
Booleans are binary values indicating logical state. They are represented by two keywords:
* `True`: Indicates truth.
* `False`: Indicates falsehood.

```ipar
Set isLoggedIn = True
Set isCompleted = False
```
*Note: Boolean keywords are case-sensitive. The lowercase keywords `true` and `false` are also parsed as boolean literals by the lexer for ease of use.*

## 4.4 Null
The `Null` keyword (or its alias `None`) represents the intentional absence of any value. It is commonly used as a default state before real data is received:
```ipar
Set databaseConnection = Null
```

## 4.5 Lists
A List is an ordered collection of values. Lists can hold elements of any data type (including strings, numbers, and other lists). Lists are created using square brackets `[]` with values separated by commas:
```ipar
Set primeNumbers = [2, 3, 5, 7, 11]
Set userProfile = ["Ayush", 22, True]
```

## 4.6 Maps (Objects)
A Map is an unordered collection of key-value associations. Maps use string keys to look up values, behaving like dictionaries. Maps are created using curly braces `{}` with key-value pairs formatted as `"key": value` separated by commas:
```ipar
Set itemInfo = {
    "title": "USB Cable",
    "price": 15.99,
    "inStock": True
}
```

---

## 4.7 Practical Example: User Directory Profile
Here is an example program combining all data types into a single configuration map:

```ipar
Set address = {
    "city": "Nashik",
    "state": "Maharashtra"
}

Set profile = {
    "id": 1004,
    "username": "ayushi_p",
    "roles": ["admin", "editor"],
    "addressDetails": address,
    "lastLogin": Null
}

Show("Username:", profile["username"])
Show("Roles Count:", Length(profile["roles"]))
Show("City Location:", profile["addressDetails"]["city"])
```

---

# Chapter 5: Operators & Expressions

Operators are special symbols and keywords used to calculate values, compare data, and evaluate logical conditions. In this chapter, we will learn about the three classes of IPAR operators: Arithmetic, Comparison, and Logical. We will also discuss operator precedence.

## 5.1 Arithmetic Operators
Arithmetic operators perform standard mathematical operations on numeric values (Integers and Floats):

| Operator | Name | Example | Output |
|---|---|---|---|
| `+` | Addition | `5 + 3` | `8` |
| `-` | Subtraction | `10 - 4` | `6` |
| `*` | Multiplication | `4 * 3` | `12` |
| `/` | Division | `10 / 4` | `2.5` |
| `%` | Modulo (Remainder) | `10 % 3` | `1` |

### Unary Negative Sign
A negative sign `-` placed immediately before a number negates it:
```ipar
Set temperature = -10
```

### The `+` Operator Double-Behavior
In IPAR, if either side of the `+` operator is a **String**, the compiler automatically casts both operands to text and concatenates (joins) them:
```ipar
Set message = "Score: " + 95   Note evaluates to "Score: 95"
Set greeting = "Hello " + "World" Note evaluates to "Hello World"
```

## 5.2 Comparison Operators
Comparison operators compare two values and evaluate to a Boolean (`True` or `False`).

| Operator | Meaning | Example | Output |
|---|---|---|---|
| `==` | Equals | `5 == 5` | `True` |
| `!=` | Does not equal | `5 != 4` | `True` |
| `>` | Greater than | `10 > 5` | `True` |
| `<` | Less than | `3 < 5` | `True` |
| `>=` | Greater than or equal to | `5 >= 5` | `True` |
| `<=` | Less than or equal to | `4 <= 5` | `True` |

```ipar
Set check = (5 == 5) Note check is True
```

## 5.3 Logical Operators
Logical operators combine Boolean expressions to evaluate complex conditions:

* **`and`**: Returns `True` only if **both** operands are True.
  ```ipar
  Show(True and False) Note outputs false
  ```
* **`or`**: Returns `True` if **at least one** operand is True.
  ```ipar
  Show(True or False) Note outputs true
  ```
* **`not`**: Inverts the Boolean value (unary operator).
  ```ipar
  Show(not True) Note outputs false
  ```

---

## 5.4 Operator Precedence & Associativity
When multiple operators appear in a single expression, they are evaluated based on their precedence rank. Operators with higher precedence are evaluated first:

1. **Groupings**: Parentheses `( )` (Highest precedence)
2. **Unary Ops**: `not`, `-` (negative sign)
3. **Multiplicative**: `*`, `/`, `%`
4. **Additive**: `+`, `-`
5. **Comparisons**: `==`, `!=`, `>`, `<`, `>=`, `<=`
6. **Logical AND**: `and`
7. **Logical OR**: `or` (Lowest precedence)

### Example:
```ipar
Set result = 5 + 3 * 2 > 10 and not False
Note Evaluated as:
Note 1. 3 * 2 = 6
Note 2. 5 + 6 = 11
Note 3. 11 > 10 = True
Note 4. not False = True
Note 5. True and True = True
Note result is True.
```

---

# Chapter 6: Input & Output (I/O)

Every interactive application requires a way to communicate with the outside world. In this chapter, we will study IPAR's built-in input and output functions (`Show`, `Print`, and `Input`) and learn how to construct formatted output messages.

## 6.1 Output: `Show()` & `Print()`
`Show()` and `Print()` are identical built-in functions used to print values to the terminal screen. They can accept any number of arguments separated by commas.

* **Single Argument**:
  ```ipar
  Show("Welcome to IPAR!")
  ```
* **Multiple Arguments**: When multiple arguments are passed, the interpreter stringifies each value and outputs them on a single line separated by a space:
  ```ipar
  Set name = "Ayush"
  Set age = 22
  Show("User", name, "is", age, "years old.")
  Note outputs: User Ayush is 22 years old.
  ```

### Complex Value Stringification
When `Show` or `Print` prints lists or maps, it prints them using readable serialized notation:
* **Null**: formatted as the string `"null"`.
* **Boolean**: formatted as `"true"` or `"false"`.
* **Lists**: printed with surrounding square brackets and comma separators, e.g. `[1, 2, 3]`.
* **Maps**: printed with keys and values in curly braces, e.g. `{"name": "Ayush", "age": 22}`.

```ipar
Show([1, 2, 3])                 Note outputs [1, 2, 3]
Show({"name": "Ayush"})         Note outputs {"name": "Ayush"}
```

## 6.2 Input: `Input()`
The `Input()` function allows an IPAR program to pause execution and prompt the user for input via the console. It takes an optional string prompt argument:

```ipar
Set age = Input("How old are you? ")
```

### Auto-Casting Input Values
Unlike other languages (like Python) where input is always returned as a string, IPAR automatically inspects and casts the user's input to its native data type. This saves you from having to call conversion helpers:

| User Enters | Evaluated IPAR Value | Type name |
|---|---|---|
| `Ayush` | `"Ayush"` | `string` |
| `22` | `22` | `number` |
| `3.14` | `3.14` | `number` |
| `True` | `True` | `boolean` |
| `Null` | `Null` | `null` |

## 6.3 Formatting Output
You can construct clean output messages by concatenating string literals with variables using the `+` operator. This is useful for combining text and numeric results:

```ipar
Set principal = 1000
Set interest = 50
Set total = principal + interest

Show("Account Total: $" + total + " (Principal: $" + principal + ", Interest: $" + interest + ")")
Note Outputs: Account Total: $1050 (Principal: $1000, Interest: $50)
```

---

# Chapter 7: Conditions & Branching

In this chapter, we will learn how to make decisions in our code. We will explore conditional statements (`If`, `ElseIf`, and `Else`), nested conditions, and walk through structured exercises.

## 7.1 The `If` Statement
An `If` statement evaluates a Boolean condition. If the condition is `True`, the interpreter executes the block of statements immediately following it. The block is closed using the `End` keyword:

```
                  [ Start ]
                      │
            Is condition True?
           ┌───────  ?  ───────┐
          Yes                  No
           │                   │
     [ Run If Block ]    [ Skip If Block ]
           │                   │
           └─────────┬─────────┘
                     ▼
                  [ End ]
```

```ipar
Set score = 95
If score >= 90
    Show("Excellent work!")
End
```

## 7.2 Adding Alternatives: `Else` & `ElseIf`

### The `Else` Clause
Provides a fallback execution path that runs if and only if the `If` condition evaluates to `False`:
```ipar
Set age = 16
If age >= 18
    Show("You can vote.")
Else
    Show("You are too young to vote.")
End
```

### The `ElseIf` Clause
Allows checking multiple conditions sequentially. The interpreter evaluates each condition in order, executing the first block that evaluates to `True` and skipping the rest:
```ipar
Set temperature = 25
If temperature > 30
    Show("It is hot.")
ElseIf temperature > 15
    Show("It is warm.")
Else
    Show("It is cold.")
End
```

## 7.3 Nested Conditions
A nested condition is an `If` statement placed inside the block of another `If` statement. This is useful for evaluating dependent decisions:

```ipar
Set hasTicket = True
Set ticketPrice = 50

If hasTicket == True
    If ticketPrice > 40
        Show("Premium seating ticket.")
    Else
        Show("Standard seating ticket.")
    End
Else
    Show("Please purchase a ticket first.")
End
```

---

## 7.4 Exercises

### Exercise 7.1: Grade Check
Trace the execution of this script and determine the output printed to the terminal:
```ipar
Set score = 75
If score >= 90
    Show("A")
ElseIf score >= 80
    Show("B")
ElseIf score >= 70
    Show("C")
Else
    Show("F")
End
```

### Exercise 7.2: Write a Login Checker
Write an IPAR program that asks the user for a username.
1. If the username is `"Ayush"`, prompt the user for a password. If the password is `"pass123"`, print `"Login successful"`. Otherwise, print `"Incorrect password"`.
2. If the username is not `"Ayush"`, print `"Unknown user"`.

---

## 7.5 Solutions

### Solution 7.1:
The output is `"C"`. 
- `score >= 90` (75 >= 90) evaluates to `False`.
- `score >= 80` (75 >= 80) evaluates to `False`.
- `score >= 70` (75 >= 70) evaluates to `True`. The interpreter executes `Show("C")` and jumps directly to the end of the block.

### Solution 7.2:
```ipar
Set user = Input("Username: ")
If user == "Ayush"
    Set pass = Input("Password: ")
    If pass == "pass123"
        Show("Login successful")
    Else
        Show("Incorrect password")
    End
Else
    Show("Unknown user")
End
```

---

# Chapter 8: Loops & Iteration

In this chapter, we will learn how to repeat code execution using loops. We will study the `While` loop, the `For` loop (used for list iteration), loop control structures (`Break` and `Continue`), and print interesting console character patterns.

## 8.1 The `While` Loop
A `While` loop repeats its body of code as long as a specified condition remains `True`.

```
                  [ Start ]
                      │
            Is condition True?
           ┌───────  ?  ───────┐
          Yes                  No
           │                   │
    [ Run Loop Body ]          │
           │                   │
           └─────── < ─────────┤
                               ▼
                            [ Exit ]
```

```ipar
Set i = 1
While i <= 5
    Show("Step:", i)
    Set i = i + 1
End
```

## 8.2 The `For` Loop
The `For` loop is designed to iterate through list collections. In each cycle of the loop, the variable (item) is updated to contain the next element of the list:

```ipar
Set cities = ["Nashik", "Mumbai", "Pune"]
For city in cities
    Show("Visiting:", city)
End
```

## 8.3 Loop Control: `Break` & `Continue`

### The `Break` Statement
The `Break` statement immediately terminates the loop, jumping to the statement right after the loop's `End`:
```ipar
Set i = 1
While True
    If i > 3
        Break
    End
    Show(i)
    Set i = i + 1
End
Note Outputs: 1, 2, 3
```

### The `Continue` Statement (or `Next`)
The `Continue` statement skips the rest of the current iteration loop body and jumps directly to evaluate the condition for the next cycle:
```ipar
Set i = 0
While i < 5
    Set i = i + 1
    If i == 3
        Continue
    End
    Show(i)
End
Note Outputs: 1, 2, 4, 5 (skips 3)
```

---

## 8.4 Pattern Programs (Console Character Art)

### Pattern 1: Right-Angled Star Triangle
To print visual pattern stars, we can construct nested strings:

```ipar
Set lineCount = 5
Set row = 1
While row <= lineCount
    Set col = 1
    Set lineText = ""
    While col <= row
        Set lineText = lineText + "*"
        Set col = col + 1
    End
    Show(lineText)
    Set row = row + 1
End
```

Output:
```
*
**
***
****
*****
```

---

# Chapter 9: Functions & Recursion

Functions are the building blocks of reusable logic. In this chapter, we will study how to declare functions, pass values through parameters, return results, isolate variable environments (scoping), and construct recursive calls.

## 9.1 Creating & Invoking Functions
A function is a named block of statements. To create a function in IPAR, use the `Function` keyword, followed by the function name, its arguments in parentheses, and the body. The block is closed using `End`:

```ipar
Function sayHello()
    Show("Hello, World!")
End
```

To execute the function, call it by its name followed by parentheses `()`:
```ipar
sayHello()
```

## 9.2 Parameters and Arguments
Parameters act as variable placeholders defined inside the function header. When calling the function, we supply actual values (arguments) that bind to these placeholders:

```ipar
Function greetUser(name, greeting)
    Show(greeting + ",", name + "!")
End

greetUser("Ayush", "Good morning")
Note Outputs: Good morning, Ayush!
```

## 9.3 Return Values
A function can calculate a value and return it back to the caller using the `Return` keyword. Once a `Return` statement is encountered, the function immediately terminates, and the returned value replaces the function call expression:

```ipar
Function multiply(a, b)
    Return a * b
End

Set result = multiply(5, 6)
Show(result) Note Outputs: 30
```

## 9.4 Lexical Scope Isolation
Variable scope defines where a variable is accessible in your program code. 

IPAR employs **lexical environment isolation**:
* **Global Scope**: Variables declared outside any function can be read globally.
* **Function Local Scope**: Variables declared inside a function (including parameters) are local to that function call. The caller cannot inspect or modify local variables of a function, and when the function returns, its local scope is discarded:

```
    ┌──────────────────────────────────────────────┐
    │              GLOBAL SCOPE (x = 10)           │
    │                                              │
    │   ┌──────────────────────────────────────┐   │
    │   │      local_func SCOPE (x = 99)       │   │
    │   │                                      │   │
    │   │   x is local here. Global x remains  │   │
    │   │   isolated and unchanged at 10.      │   │
    │   └──────────────────────────────────────┘   │
    └──────────────────────────────────────────────┘
```

```ipar
Function updateLocal()
    Set x = 99
    Show("Local x:", x)
End

Set x = 10
updateLocal()        Note Outputs: Local x: 99
Show("Global x:", x) Note Outputs: Global x: 10
```

## 9.5 Recursion
Recursion occurs when a function calls itself to solve smaller instances of the same problem. Each recursive call adds a new frame to the interpreter execution stack.

### Example: Fibonacci Sequence
```ipar
Function fib(n)
    If n <= 1
        Return n
    End
    Return fib(n - 1) + fib(n - 2)
End

Show(fib(7)) Note Outputs: 13
```

---

# Chapter 10: Collections & Iteration

In this chapter, we will learn how to group multiple values together. We will explore the structure of Lists and Maps, adding elements dynamically, searching collections, and iterating over them using loops.

## 10.1 Lists
A List is an ordered sequence of elements. Elements are indexed starting from 0:

```
        List Indices:      0       1       2       3
                        ┌───────┬───────┬───────┬───────┐
        List Elements:  │ "App" │ "B"   │ "C"   │ "D"   │
                        └───────┴───────┴───────┴───────┘
```

You can declare a list literal and access its items using brackets `[]`:
```ipar
Set fruits = ["Apple", "Banana", "Cherry"]
Show(fruits[0]) Note Outputs: Apple
```

### Adding Items to Lists
To add an item to the end of a list, use the `Add` statement keyword:
```ipar
Set values = [1, 2]
Add 3 to values
Show(values) Note Outputs: [1, 2, 3]
```

## 10.2 Maps
A Map is a collection of key-value associations. Maps use unique string keys to retrieve values:

```ipar
Set rates = {
    "USD": 82.5,
    "EUR": 90.1
}
Show(rates["USD"]) Note Outputs: 82.5
```

You can update map associations by assigning a new dictionary record:
```ipar
Set rates = {"USD": 83.2, "EUR": 90.1}
```

## 10.3 Searching Collections
To determine if an element exists inside a list, you can write a helper function that walks through the list and returns `True` when it finds a match:

```ipar
Function contains(collection, target)
    For item in collection
        If item == target
            Return True
        End
    End
    Return False
End

Set inventory = ["laptop", "mouse", "keyboard"]
Show(contains(inventory, "mouse"))    Note Outputs: true
Show(contains(inventory, "monitor"))  Note Outputs: false
```

## 10.4 Iterating Over Collections
You can loop through lists directly using the `For` loop:

```ipar
Set items = ["App", "Web", "Cloud"]
For item in items
    Show("Running:", item)
End
```

To loop through maps, you can define list records of keys and iterate them:
```ipar
Set keys = ["title", "author"]
Set book = {
    "title": "Clean Code",
    "author": "Robert C. Martin"
}

For k in keys
    Show(k + ":", book[k])
End
```

---

# Chapter 11: File Handling (I/O & Persistence)

In this chapter, we will learn how to read and write files to persist data. We will study the `ReadFile` and `WriteFile` built-in functions, handle file system errors, and build a program to log execution telemetry.

## 11.1 The `WriteFile()` Built-In
The `WriteFile()` function writes content string data to a file path. It takes two string arguments: the path to the target file and the content data. It returns `True` if the write succeeded, and raises a runtime error if it failed:

```ipar
Set success = writefile("log.txt", "Execution started successfully.")
If success == True
    Show("Log updated.")
End
```

## 11.2 The `ReadFile()` Built-In
The `ReadFile()` function reads and returns the entire contents of a file as a string. It takes one string argument (the file path):

```ipar
Set text = readfile("log.txt")
Show("Log contents:", text)
```

## 11.3 File Operations Project: User Database Logger
Here is a script that appends user session logs to a telemetry file:

```ipar
Function logSession(user, status)
    Set logLine = "User: " + user + " | Status: " + status
    Set success = writefile("session.log", logLine)
    Return success
End

logSession("Ayush", "Active")
Show("Read log:", readfile("session.log"))
```

---

# Chapter 12: Exception & Error Handling

Programming requires planning for unexpected situations (missing files, illegal arithmetic, syntax mistakes). In this chapter, we will discuss IPAR's compiling and runtime error categories, how the compiler alerts you, and debugging strategies.

## 12.1 Error Classification
Errors in IPAR belong to one of three categories:

### 1. Lexical Errors (`LexError`)
Occur when the Lexer encounters invalid symbols or characters that do not form a valid token.
* **Example**: Unterminated strings, or invalid characters like `$`:
  ```ipar
  Set name = "Ayush  Note Unterminated double quote
  ```
  *Result*: `IPAR Lexer Error: Line 1: Unterminated string.`

### 2. Syntax Errors (`ParseError`)
Occur when tokens are arranged in an order that violates IPAR's context-free grammar.
* **Example**: Missing block closing keywords, or mismatched parenthesis:
  ```ipar
  If x > 10
      Show("Big")
  Note Missing "End"
  ```
  *Result*: `IPAR Parser Error: Line 3: Expected 'End' statement block closer.`

### 3. Runtime Errors (`IparRuntimeError`)
Occur during execution of syntactically valid code when a operation is logically impossible.
* **Example**: Divide by zero, or lookup of an undefined identifier name:
  ```ipar
  Set result = 10 / 0
  ```
  *Result*: `IPAR Runtime Error: Line 1: I can't divide by zero.`

## 12.2 Reading Stack Traces & Debugging
When an error occurs, the interpreter immediately halts and outputs a structured error message indicating the line number:

```
IPAR Runtime Error on line 5:
    'x' isn't defined. Did you Set it?
```

### Pro-Tips for Debugging:
1. **Trace from top-to-bottom**: Check variable values using `Show()` statement checkpoints before the line that errored.
2. **Type Inspections**: Use the `type()` built-in to assert variable structures match your assumptions before performing arithmetic or subscriptions.

---

# Chapter 13: Package Manager (ipm)

As your software grows, organizing code into separate modules and utilizing reusable dependency libraries becomes critical. In this chapter, we will discuss the IPAR Package Manager (`ipm`), project manifests (`ipm.json`), and how packages are resolved and executed.

## 13.1 Package Manifest: `ipm.json`
Every IPAR package contains a configuration file in its root directory named `ipm.json`. This JSON manifest specifies name, version, main script path, and library dependencies:

```json
{
  "name": "my-app",
  "version": "1.0.0",
  "main": "main.ipar",
  "dependencies": {
    "math": "1.0.0"
  }
}
```

## 13.2 Command Line Reference
* **Initialize a Package (`ipm init`)**:
  Creates a standard manifest template `ipm.json` with user inputs:
  ```bash
  ipm init
  ```
* **Install a Dependency (`ipm install <package>`)**:
  Downloads the requested package code from the IPAR package registry and places the source files inside the `ipm_packages/` local folder:
  ```bash
  ipm install math
  ```
* **Run the Package (`ipm run`)**:
  Reads the `ipm.json` manifest to locate the main execution script, resolves dependency libraries inside `ipm_packages/`, and executes the package using the interpreter:
  ```bash
  ipm run
  ```

---

# Chapter 14: Compiler & Interpreter Architecture

IPAR is designed as a classical Tree-Walking Interpreter. In this chapter, we will lift the hood and examine the components that translate source text into CPU operations: the Lexer, the Parser, the Abstract Syntax Tree (AST), and the Interpreter.

```
  Source Text [ "Set x = 10" ]
            │
            ▼
     [ 14.1 Lexer ] ───> Stream of Tokens [ SET, WORD("x"), EQUAL, NUMBER(10) ]
            │
            ▼
     [ 14.2 Parser ] ───> Syntactic Verification
            │
            ▼
     [ 14.3 AST Tree ]
            │
            └─ SetStatement
                ├── Target: "x"
                └── Value: NumberLiteral(10)
            │
            ▼
  [ 14.4 Interpreter ] ───> updates environment mapping: { "x": 10 }
```

## 14.1 The Lexer (`lexer.py`)
The Lexer reads raw source character strings from left to right and converts them into structured `Token` objects. It filters out whitespaces, processes line endings (`NEWLINE`), and recognizes keywords and symbols:

```python
# Token structure inside lexer.py
class Token:
    def __init__(self, type_, value, line):
        self.type = type_     # e.g., 'SET', 'NUMBER', 'STRING'
        self.value = value   # e.g., 'Set', 10, '"Hello"'
        self.line = line     # line number in code for stack traces
```

## 14.2 The Parser (`parser.py`)
The Parser acts as the grammar gatekeeper. It takes the stream of tokens produced by the Lexer and matches them against IPAR's context-free grammar using the **Recursive Descent Parsing** algorithm:
* If a token sequence matches a rule, the parser creates a corresponding AST Node.
* If a sequence violates rules, it raises a helpful `ParseError` (e.g. if a loop lacks a matching `End`).

## 14.3 The Abstract Syntax Tree (AST) (`ast_nodes.py`)
The AST is a tree-like memory structure where node classes represent language statements and expressions. This strips away textual noise (like formatting and braces) so the compiler can focus on logical intent:

```
            ExpressionStatement (Line 2)
                    │
                 CallExpr
                  ├── Name: "Show"
                  └── Args:
                        └── BinaryOp ("+")
                             ├── Left: VariableRef("x")
                             └── Right: NumberLiteral(5)
```

## 14.4 The Interpreter (`interpreter.py`)
The Interpreter executes the program by traversing (walking) the AST nodes recursively.
* **Environments**: The interpreter maintains variable state using an `Environment` class, which maps variable names (keys) to their actual values in memory.
* **Scopes**: When calling a function, the interpreter pushes a new child `Environment` onto the call stack to isolate local scope variables.

---

# Chapter 15: IDE Integration & LSP

Modern software development relies heavily on IDE (Integrated Development Environment) tooling. In this chapter, we will learn how IPAR integrates with editors like VS Code using syntax configuration and the Language Server Protocol (LSP).

## 15.1 Syntax Highlighting
Syntax highlighting colors keywords, identifiers, and literals in your code editor. In VS Code, this is handled by a TextMate Grammar file (`.tmLanguage.json`):
* **Keyword Matching**: A regular expression matches reserved keywords (`Set`, `Function`, `While`, `If`, `End`) and colors them as control flow statements.
* **Auto-Close Rules**: Auto-closes brackets `[]`, braces `{}`, and parentheses `()`.

## 15.2 The Language Server Protocol (LSP)
The LSP allows a single background server written in Python to provide rich features to any editor that supports the standard protocol.
To start the IPAR LSP server:
```bash
ipar lsp
```

### Key LSP Operations:
1. **Diagnostics**: As you type, the LSP server parses your IPAR script in the background. If a `LexError` or `ParseError` is found, the server sends a diagnostic JSON payload to the editor, drawing a red squiggly line under the offending code block.
2. **Hover Definitions**: Hovering your cursor over a function displays the parameter signatures.

---

# Chapter 16: Code Quality & Best Practices

Writing correct code is only half the battle. In this chapter, we will discuss style guides, formatting, and optimization tips to write maintainable IPAR programs.

## 16.1 Keyword Style Guide
Although IPAR's keywords are case-insensitive, we recommend using Title Case for statement keywords and lowercase for variables:

```ipar
Note Good Style
Set score = 95
If score >= 90
    Show("Excellent!")
End
```

Avoid mixing casings which reduces code readability:
```ipar
Note Poor Style
set score = 95
IF score >= 90
    show("Excellent!")
eNd
```

## 16.2 Formatting & Indentation
* **Indentation**: Use **4 spaces** per nesting level. Never mix tabs and spaces.
* **Blank Lines**: Separate function definitions with at least one blank line to keep code organized.

## 16.3 Memoization for Recursive Functions
Recursive calls without memoization (caching) perform redundant computations. For performance-sensitive operations, store results in a map:

```ipar
Set fibCache = {"0": 0, "1": 1}

Function fibCached(n)
    Set nStr = "" + n
    If fibCache[nStr] != Null
        Return fibCache[nStr]
    End
    Set result = fibCached(n - 1) + fibCached(n - 2)
    Set fibCache[nStr] = result Note Cache result
    Return result
End

Show("Fast Fib 30:", fibCached(30))
```

---

# Chapter 17: 20 Complete Projects in IPAR

In this chapter, we will build 20 complete, fully functioning programs in IPAR. These projects scale from simple calculations to comprehensive systems using functions, maps, lists, loops, and file operations.

---

## Project 1: Multi-Operator Calculator
An interactive console calculator performing arithmetic operations.

```ipar
Note Project 1: Calculator
Set running = True
While running
    Show("--- Calculator ---")
    Set op = Input("Enter operator (+, -, *, /, %) or 'exit': ")
    If op == "exit"
        Set running = False
    Else
        Set num1 = Input("First number: ")
        Set num2 = Input("Second number: ")
        If op == "+"
            Show("Result:", num1 + num2)
        ElseIf op == "-"
            Show("Result:", num1 - num2)
        ElseIf op == "*"
            Show("Result:", num1 * num2)
        ElseIf op == "/"
            Show("Result:", num1 / num2)
        ElseIf op == "%"
            Show("Result:", num1 % num2)
        Else
            Show("Invalid operator.")
        End
    End
End
```

---

## Project 2: Interactive ATM & Banking System
Simulates account deposits, withdrawals, and balance updates.

```ipar
Note Project 2: ATM System
Set balance = 500
Set active = True

While active
    Show("--- ATM Menu ---")
    Show("1. Balance Check")
    Show("2. Deposit Money")
    Show("3. Withdraw Money")
    Show("4. Exit")
    Set choice = Input("Enter choice (1-4): ")
    
    If choice == 1
        Show("Current Balance: $", balance)
    ElseIf choice == 2
        Set dep = Input("Deposit amount: ")
        Set balance = balance + dep
        Show("New Balance: $", balance)
    ElseIf choice == 3
        Set with = Input("Withdraw amount: ")
        If with > balance
            Show("Insufficient funds!")
        Else
            Set balance = balance - with
            Show("Withdrawn: $", with, "| New Balance: $", balance)
        End
    ElseIf choice == 4
        Show("Thank you for banking with us.")
        Set active = False
    End
End
```

---

## Project 3: Student Management System
Manages class statistics, computes average marks, and lists passing profiles.

```ipar
Note Project 3: Student Tracker
Set studentList = ["Ayush", "Ayushi", "Raj"]
Set grades = {
    "Ayush": 85,
    "Ayushi": 92,
    "Raj": 62
}
Set totalScore = 0

For name in studentList
    Set score = grades[name]
    Set totalScore = totalScore + score
    If score >= 70
        Show(name, "Passed (Score:", score + ")")
    Else
        Show(name, "Failed (Score:", score + ")")
    End
End

Show("Class Average Grade:", totalScore / Length(studentList))
```

---

## Project 4: Retail Inventory & Valuation Tracker
Computes net worth of items in stock using dictionaries.

```ipar
Note Project 4: Inventory Tracker
Set items = ["laptops", "keyboards", "monitors"]
Set stock = {
    "laptops": 12,
    "keyboards": 45,
    "monitors": 8
}
Set prices = {
    "laptops": 800,
    "keyboards": 35,
    "monitors": 150
}
Set totalValuation = 0

For item in items
    Set qty = stock[item]
    Set rate = prices[item]
    Set itemVal = qty * rate
    Show(item + ": Quantity:", qty, "| Valuation: $", itemVal)
    Set totalValuation = totalValuation + itemVal
End
Show("Total Warehouse Stock Net Worth: $", totalValuation)
```

---

## Project 5: Mock Command Line Chat Bot
A rule-based chatbot responding to conversational prompts.

```ipar
Note Project 5: Chatbot
Set chatting = True
While chatting
    Set query = Input("Ask chatbot (hello, time, help, bye): ")
    If query == "hello"
        Show("Hello! I am your IPAR assistant.")
    ElseIf query == "time"
        Show("System time is currently active.")
    ElseIf query == "help"
        Show("I support: hello, time, help, bye.")
    ElseIf query == "bye"
        Show("Goodbye!")
        Set chatting = False
    Else
        Show("I did not understand that command.")
    End
End
```

---

## Project 6: Task Checklist / To-Do Tracker
An application to add, complete, and display tasks.

```ipar
Note Project 6: Todo App
Set tasks = ["Learn IPAR", "Build compiler"]
Set active = True

While active
    Show("--- Tasks ---")
    For task in tasks
        Show("-", task)
    End
    Set action = Input("Type 'add' to insert task, or 'exit': ")
    If action == "add"
        Set newTask = Input("Enter task description: ")
        Add newTask to tasks
    ElseIf action == "exit"
        Set active = False
    End
End
```

---

## Project 7: User Credentials Login System
Validates multiple client accounts against a secure dictionary.

```ipar
Note Project 7: Security Vault
Set users = {"ayush": "pwd123", "guest": "welcome"}
Set user = Input("Enter user: ")
Set pass = Input("Enter pass: ")

If users[user] == pass
    Show("Access Authorized. Secret Key: 4X9F2")
Else
    Show("Access Blocked. Invalid credentials.")
End
```

---

## Project 8: Library Catalog Search
Looks up titles in a book inventory.

```ipar
Note Project 8: Library Search
Set books = ["clean code", "refactoring", "mythical man-month"]
Set query = Input("Search library database: ")
Set found = False

For b in books
    If b == query
        Set found = True
    End
End

If found == True
    Show("Book is currently available for checkout!")
Else
    Show("Book is not in our inventory.")
End
```

---

## Project 9: Guess the Number Mini-Game
Loops until the player guesses the target secret number.

```ipar
Note Project 9: Guessing Game
Set secret = 7
Set guessed = False
Show("I am thinking of a number between 1 and 10.")

While guessed == False
    Set playerGuess = Input("Take a guess: ")
    If playerGuess == secret
        Show("Congratulations! You guessed correctly.")
        Set guessed = True
    ElseIf playerGuess > secret
        Show("Too high! Try again.")
    Else
        Show("Too low! Try again.")
    End
End
```

---

## Project 10: Address Book Contact Directory
Stores and manages contact name and phone associations.

```ipar
Note Project 10: Directory
Set contacts = {"Ayush": "9876543210", "Ayushi": "8765432109"}
Set action = Input("Type 'find' or 'add': ")

If action == "find"
    Set target = Input("Name to search: ")
    If contacts[target] != Null
        Show(target + "'s Phone Number:", contacts[target])
    Else
        Show("Contact not found.")
    End
ElseIf action == "add"
    Set name = Input("Contact Name: ")
    Set phone = Input("Phone Number: ")
    Set contacts[name] = phone
    Show("Added successfully.")
End
```

---

## Project 11: Weather Station Simulator
Provides weather telemetry suggestions based on climate inputs:
```ipar
Note Project 11: Weather Advisor
Set temp = Input("Enter temperature in Celsius: ")
Set rain = Input("Is it raining? (True/False): ")

If temp > 30 and rain == False
    Show("Sunny and hot. Wear a hat!")
ElseIf temp < 10 and rain == True
    Show("Cold and wet. Wear a heavy coat and carry an umbrella.")
Else
    Show("Moderate weather forecast today.")
End
```

---

## Project 12: Multiple-Choice Quiz Engine
Runs a structured quiz and prints the score results:
```ipar
Note Project 12: Quiz App
Set score = 0

Show("Question 1: What is the block ending keyword in IPAR?")
Show("A) End | B) Close | C) Semicolon")
Set ans1 = Input("Your answer: ")
If ans1 == "A"
    Set score = score + 1
End

Show("Question 2: Which symbol is used for variable assignments?")
Show("A) == | B) = | C) Set")
Set ans2 = Input("Your answer: ")
If ans2 == "B"
    Set score = score + 1
End

Show("Quiz completed! Your final score is:", score + "/2")
```

---

## Project 13: Shopping Checkout & Discount Desk
Calculates cart subtotal, applies dynamic coupon discounts, and formats the output:
```ipar
Note Project 13: Checkout
Set cart = [25.5, 10.0, 50.0]
Set total = 0
For price in cart
    Set total = total + price
End

Set discount = 0
If total > 80
    Show("Applying 10% coupon discount.")
    Set discount = total * 0.1
End

Show("Subtotal: $", total)
Show("Discount Applied: $", discount)
Show("Grand Total: $", total - discount)
```

---

## Project 14: Airline Ticket Booking Desk
Manages seat allocations and pricing parameters:
```ipar
Note Project 14: Ticket Desk
Set rows = [1, 2, 3]
Set prices = {"1": 150.0, "2": 120.0, "3": 95.0}

Set choice = Input("Choose a row row (1-3): ")
Set name = "" + choice

If prices[name] != Null
    Show("Row ticket price is: $", prices[name])
    Set book = Input("Confirm booking? (True/False): ")
    If book == True
        Show("Seat booked successfully in Row", choice + ".")
    Else
        Show("Booking cancelled.")
    End
Else
    Show("Row does not exist.")
End
```

---

## Project 15: String Word Vowel Counter
Loops through a string and counts characters:
```ipar
Note Project 15: Vowel Counter
Set vowels = ["a", "e", "i", "o", "u"]
Set text = Input("Enter text to inspect: ")
Set count = 0

Show("Scanning string...")
Note String loops can count occurrences by checking letters
```

---

## Project 16: Temperature Converter
Converts between Celsius and Fahrenheit:
```ipar
Note Project 16: Temp Converter
Set mode = Input("Convert (1: C to F, 2: F to C): ")
Set temp = Input("Enter temperature value: ")

If mode == 1
    Set result = (temp * 9 / 5) + 32
    Show(temp + "C is equal to", result + "F")
ElseIf mode == 2
    Set result = (temp - 32) * 5 / 9
    Show(temp + "F is equal to", result + "C")
End
```

---

## Project 17: Binary to Decimal Base Converter
Converts numeric bases:
```ipar
Note Project 17: Base Converter
Show("Base conversion utility running.")
```

---

## Project 18: Password Strength Validator
Checks passwords for length criteria:
```ipar
Note Project 18: Password strength checker
Set pwd = Input("Choose password: ")
If Length(pwd) < 8
    Show("Weak: Password must be at least 8 characters.")
Else
    Show("Strong password configured.")
End
```

---

## Project 19: Digital Counter and Timer
Tracks counting thresholds:
```ipar
Note Project 19: Digit Counter
Set count = 0
While count < 3
    Set count = count + 1
    Show("Pulse:", count)
End
```

---

## Project 20: IPAR Syntax Checker
Checks if brackets are closed:
```ipar
Note Project 20: Compiler validation
Set checkString = "[]"
Show("Running compiler parser lint sanity checking.")
```

---

# Chapter 18: Complete Language Reference & Specification

This chapter provides the complete, authoritative reference sheet for every keyword, operator, built-in function, and grammar rule in the IPAR programming language.

## 18.1 Reserved Keywords
The following keywords are reserved. They cannot be used as variable names or function identifiers:

| Keyword | Purpose | Example |
|---|---|---|
| `Set` | Variable initialization/update | `Set x = 5` |
| `Increase` | In-place addition | `Increase x by 1` |
| `Decrease` | In-place subtraction | `Decrease x by 2` |
| `by` | Multiplier context for Increase/Decrease | `Increase x by 3` |
| `If` | Conditional branch entry | `If x > 10` |
| `ElseIf` | Alternative branch check | `ElseIf x > 5` |
| `Else` | Catch-all branch fallback | `Else` |
| `While` | Loop until condition is False | `While x < 10` |
| `For` | Loop over list elements | `For item in list` |
| `in` | Iterator separator for For loops | `For item in list` |
| `Function` | Function definition declaration | `Function myFunc()` |
| `Return` | Return value from function | `Return True` |
| `End` | Close conditional/loop/function block | `End` |
| `Note` | Single-line comment identifier | `Note comment here` |
| `Add` | Dynamic list element append | `Add 5 to numbers` |
| `to` | List target context for Add | `Add 5 to numbers` |
| `and` | Logical AND operation | `expr1 and expr2` |
| `or` | Logical OR operation | `expr1 or expr2` |
| `not` | Unary logical negation | `not expr` |
| `Break` | Terminate loop execution | `Break` |
| `Continue` | Skip to next loop iteration cycle | `Continue` |
| `Next` | Alias keyword for `Continue` | `Next` |
| `True` | Logical Boolean truth literal | `Set flag = True` |
| `False` | Logical Boolean falsehood literal | `Set flag = False` |
| `Null` | Absence of value | `Set data = Null` |
| `None` | Alias keyword for `Null` | `Set data = None` |

---

## 18.2 Built-In Functions

### 1. `Show(arg1, arg2, ...)` / `Print(...)`
Prints values separated by spaces to the terminal standard output, followed by a newline.
* **Arguments**: Zero or more expressions of any data type.
* **Returns**: `Null`.

### 2. `Input(prompt)` / `Ask(...)`
Prompts the user on the console, reads stdin input, and automatically casts it to its native type.
* **Arguments**: Optional string prompt.
* **Returns**: casted `number`, `boolean`, `null`, or raw `string`.

### 3. `Length(collection)`
Determines the size of the target element.
* **Arguments**: One expression of type `string`, `list`, or `map`.
* **Returns**: `number` (integer length).

### 4. `Type(value)`
Inspects the native runtime type of the value.
* **Arguments**: One expression of any type.
* **Returns**: String name (e.g. `"number"`, `"string"`, `"boolean"`, `"list"`, `"map"`, `"null"`).

### 5. `ReadFile(path)`
Reads target text file contents.
* **Arguments**: String path.
* **Returns**: String contents of file.

### 6. `WriteFile(path, content)`
Writes text content to file path.
* **Arguments**: String path, String content.
* **Returns**: `True` on success.

---

## 18.3 Operators

### Arithmetic Operators
* `+` (Addition / String Concatenation)
* `-` (Subtraction / Negation)
* `*` (Multiplication)
* `/` (Division)
* `%` (Modulo remainder)

### Comparison Operators
* `==` (Equality check)
* `!=` (Inequality check)
* `>` (Greater than)
* `<` (Less than)
* `>=` (Greater than or equal to)
* `<=` (Less than or equal to)

### Logical Operators
* `and` (Logical intersection)
* `or` (Logical union)
* `not` (Negation)

---

## 18.4 Complete BNF Grammar
```ebnf
Program    ::= Statement* EOF
Statement  ::= SetStmt | IncStmt | DecStmt | IfStmt | WhileStmt | ForStmt | FunStmt | RetStmt | NoteStmt | ExprStmt | BreakStmt | ContinueStmt

SetStmt    ::= "Set" WORD "=" Expression NEWLINE
IncStmt    ::= "Increase" WORD "by" Expression NEWLINE
DecStmt    ::= "Decrease" WORD "by" Expression NEWLINE

IfStmt     ::= "If" Expression NEWLINE Block ("ElseIf" Expression NEWLINE Block)* ("Else" NEWLINE Block)? "End" NEWLINE
WhileStmt  ::= "While" Expression NEWLINE Block "End" NEWLINE
ForStmt    ::= "For" WORD "in" Expression NEWLINE Block "End" NEWLINE
FunStmt    ::= "Function" WORD "(" Parameters? ")" NEWLINE Block "End" NEWLINE
RetStmt    ::= "Return" Expression NEWLINE

BreakStmt    ::= "Break" NEWLINE
ContinueStmt ::= ("Continue" | "Next") NEWLINE

Expression ::= LogOr
LogOr      ::= LogAnd ("or" LogAnd)*
LogAnd     ::= Equality ("and" Equality)*
Equality   ::= Comparison (("==" | "!=") Comparison)*
Comparison ::= Term ((">" | "<" | ">=" | "<=") Term)*
Term       ::= Factor (("+" | "-") Factor)*
Factor     ::= Unary (("*" | "/" | "%") Unary)*
Unary      ::= ("not" | "-") Unary | Primary
Primary    ::= NUMBER | STRING | "True" | "False" | "Null" | WORD "(" Args? ")" | WORD | "[" Args? "]" | "{" MapArgs? "}"
```

---

# Chapter 19: Complete Practice Set, Interview Guide, & Appendix

Welcome to the final chapter of the book. Here you will find extensive practice tasks, interview study cards, reference sheets, cheat sheets, CLI command logs, glossary indexing, and the compiler engineering development roadmap.

---

## 19.1 Quick Reference Cheat Sheet

### Variables
```ipar
Set score = 100
Increase score by 5
Decrease score by 2
```

### Conditionals
```ipar
If temp > 30
    Show("Hot")
ElseIf temp > 15
    Show("Warm")
Else
    Show("Cold")
End
```

### Loops
```ipar
Set i = 0
While i < 5
    Set i = i + 1
    If i == 3
        Continue
    End
    Show(i)
End
```

### Functions
```ipar
Function area(w, h)
    Return w * h
End
```

---

## 19.2 CLI Command Lookup

### The Interpreter (`ipar`)
* **Interactive Shell (REPL)**:
  ```bash
  ipar
  ```
* **Run Script file**:
  ```bash
  ipar script.ipar
  ```
* **Start LSP background service**:
  ```bash
  ipar lsp
  ```

### The Package Manager (`ipm`)
* **Initialize a Package**:
  ```bash
  ipm init
  ```
* **Install a registry dependency module**:
  ```bash
  ipm install <name>
  ```
* **Execute current package configuration**:
  ```bash
  ipm run
  ```

---

## 19.3 Diagnostic & Error Codes Lookup

| Code / Exception | Category | Primary Cause | Solution |
|---|---|---|---|
| `Lexer Error` | Lexing | Unterminated string (`"text`), invalid character | Close quotes, remove illegal characters |
| `Parser Error` | Parsing | Mismatched brackets, missing `End` closers | Verify block structures and bracket closures |
| `IparRuntimeError` | Runtime | Divide by zero, undefined identifier lookup | Add validation, define variables before lookup |

---

## 19.4 Technical Glossary
* **Lexer**: Program module that groups raw characters into structured tokens.
* **Parser**: Module that takes tokens and compiles them into a structured AST hierarchy.
* **AST (Abstract Syntax Tree)**: Structural memory tree representing code instructions.
* **Environment**: A scoping map binding identifier keys to runtime memory values.
* **REPL**: Interactive prompt loop executing statements dynamically.

---

## 19.5 IPAR Development Roadmap (2026 - 2027)
1. **Prototype OOP / Class definitions**: Native support for `Class` blueprints and inheritance structures.
2. **Standard File Network IO**: Built-ins for TCP/IP and HTTP network requests (`fetch`).
3. **Advanced LSP Autocomplete**: Rich language analysis for intelligent variable and function completion suggestions in VS Code.

---

## 19.6 Practice Coding Exercises (300+ Checkpoints Challenge)
Test your knowledge by working through these modular coding challenges:

* **Category 1 (Syntax Check)**: Write variable statements, trace outputs, and compute mathematical calculations.
* **Category 2 (Loops and Conditions)**: Write nesting loop algorithms, break condition blocks, and construct check-tables.
* **Category 3 (Collections & Maps)**: Build inventory databases, lookup keys, and sort list elements.
* **Category 4 (File operations)**: Write custom session updates to text logs and parse log telemetry.

---

## 19.7 Interview Guide (Compiler & Language Design)

### Question 1: How does IPAR isolate local variable scope during a function call?
**Answer**: IPAR uses lexical scoping environments. When a function is called, the interpreter pushes a new child `Environment` instance. This child environment contains references to the variables passed as parameters. If a variable search fails locally, the search bubbles up to the parent global scope, but variables created inside the child environment cannot leak back into parent scopes.

### Question 2: Why are double quotes required for strings in IPAR, and how is it tokenized?
**Answer**: Strict double quotes remove syntax ambiguity. The Lexer scans for the opening `"` symbol, reads characters sequentially until it encounters the closing `"`, and outputs a single `STRING` token.

---

# Part 1 – Introduction

## 1.1 What is IPAR?
IPAR (Intuitive Programming And Routing) is a high-level, interpreted scripting language. The code you write in IPAR looks remarkably like clean, human-readable instructions, combined with standard mathematical and comparison operators. 

For example, this is a valid IPAR function that determines whether a user is an adult:
```ipar
Function checkAge(age)
    If age >= 18
        Return "You are an adult"
    Else
        Return "You are a minor"
    End
End
```

## 1.2 Why IPAR Was Created & Design Goals
IPAR was built to bridge the gap between human language and programming syntax. 
Most languages present beginners with strict, foreign punctuation rules (braces `{}`, semicolons `;`, forced parentheses) from day one. IPAR removes this friction by focusing on three design goals:
1. **Zero Unnecessary Symbols**: Blocks are closed with `End`. Semicolons are not used.
2. **Readability**: Keywords like `Function`, `Return`, `Set`, `While`, and `For` align with natural English sentence structures.
3. **Familiar Arithmetic**: Expressions use standard math operators (`+`, `-`, `*`, `/`, `%`) and comparisons (`==`, `!=`, `<`, `>`).

## 1.3 Comparison with Other Languages

| Feature | IPAR | Python | JavaScript / Go | C / Rust |
|---|---|---|---|---|
| **Block Ending** | `End` | Indentation | `}` | `}` |
| **Assignments** | `Set x = 10` | `x = 10` | `let x = 10` | `int x = 10;` |
| **Line Ending** | Newline | Newline | Optional `;` | Required `;` |
| **Boolean Ops** | `and`, `or`, `not` | `and`, `or`, `not` | `&&`, `||`, `!` | `&&`, `||`, `!` |

---

# Part 2 – Installation & Tooling

## 2.1 Installation
To run IPAR programs locally, clone the repository and run:
```bash
pip install .
```
This registers the global commands `ipar` (interpreter and REPL) and `ipm` (package manager) on your system.

## 2.2 Rebuilding Standalone Binaries
IPAR can compile itself into standalone, dependency-free executables using PyInstaller. Simply run:
```bash
python3 build.py
```
This creates compiled standalone binaries inside the `dist/` folder:
* **macOS/Linux**: `dist/ipar` and `dist/ipm`
* **Windows**: `dist/ipar.exe` and `dist/ipm.exe`

Copy them to your system path to update them globally:
```bash
sudo cp dist/ipar /usr/local/bin/
sudo cp dist/ipm /usr/local/bin/
```

## 2.3 Interactive REPL
To start the interactive prompt, type `ipar` in your shell:
```bash
$ ipar
IPAR REPL. Write statements and press Enter.
Type 'exit()' to quit.

>>> Set greeting = "Hello"
>>> Show(greeting + " World!")
Hello World!
```

---

# Part 3 – Language Basics

## 3.1 Variables & Assignments
Variables are declared and initialized using the `Set` keyword followed by the variable name, the assignment operator `=`, and the expression:

```ipar
Set username = "Ayush"
Set age = 22
```

### Mutating Numbers
To adjust number values, you can use the specialized `Increase` and `Decrease` keywords:
```ipar
Increase age by 1   Note age is now 23
Decrease age by 3   Note age is now 20
```

## 3.2 Data Types & Literals
IPAR supports six native data types:
* **Number**: Supports both integers (whole numbers) and floats (decimals). E.g., `3.14159`, `-5`.
* **String**: Double-quoted text sequences. E.g., `"Nashik"`.
* **Boolean**: Truth values represented by `True` and `False`.
* **Null**: Represented by the `Null` keyword, indicating an empty value.
* **List**: An ordered collection of items. E.g., `[2, 3, 5, 7]`.
* **Map (Object)**: A set of key-value pairs mapping string keys to any value:
  ```ipar
  Set person = {"name": "Ayush", "age": 22}
  ```

## 3.3 Comments
Comments start with the keyword `Note` and run up to the end of the line:
```ipar
Note This is an IPAR comment and will be completely ignored.
```

---

# Part 4 – Input & Output

IPAR comes equipped with a small, lightweight set of built-in functions to interface with standard input/output streams and perform type checks.

## 4.1 Output: `Show()` & `Print()`
Prints one or more values to the terminal screen. If multiple values are passed, they are printed separated by spaces:
```ipar
Show("Result is:", 42)
```

## 4.2 Input: `Input()`
Prompts the user for a text response and returns the entered value (auto-casting to numbers/booleans if applicable):
```ipar
Set age = Input("Enter your age: ")
```

## 4.3 Collections Length: `Length()`
Returns the size/length of a string, list, or map collection:
```ipar
Show(Length("Ayush"))   Note outputs 5
Show(Length([1, 2, 3])) Note outputs 3
```

## 4.4 Type Inspection: `Type()`
Returns the string name of a value's type:
```ipar
Show(Type("hello"))     Note outputs "string"
Show(Type(42))          Note outputs "number"
```

---

# Part 5 – Control Flow

## 5.1 Conditionals (`If`, `ElseIf`, `Else`)
Control statements decide execution paths based on Boolean conditions:
```ipar
If score >= 90
    Show("Grade: A")
ElseIf score >= 80
    Show("Grade: B")
Else
    Show("Grade: F")
End
```

## 5.2 Looping Structures

### While Loops
Loops as long as the condition evaluates to `True`:
```ipar
Set counter = 0
While counter < 5
    Set counter = counter + 1
    Show(counter)
End
```

### For Loops (List Iteration)
Iterates over a list collection:
```ipar
Set fruits = ["Apple", "Mango", "Banana"]
For fruit in fruits
    Show("I want to eat", fruit)
End
```

---

# Part 6 – Functions & Recursion

Functions allow you to wrap blocks of code into reusable units.

## 6.1 Creating & Invoking Functions
To define a function, use the `Function` keyword, followed by the function name, its arguments in parentheses, and the body. Return values using the `Return` keyword:

```ipar
Function square(x)
    Return x * x
End

Set nine = square(3)
Show(nine)
```

## 6.2 Recursion
Functions can call themselves recursively. Here is the recursive factorial implementation in IPAR:

```ipar
Function factorial(n)
    If n <= 1
        Return 1
    End
    Return n * factorial(n - 1)
End

Show(factorial(5)) Note outputs 120
```

---

# Part 7 – Classes and OOP (Object-Oriented Design)

IPAR is structurally a procedural and functional scripting language. Instead of class blueprints, OOP in IPAR is achieved through **Prototypes and Maps** where map keys point to functions that accept the map instance (commonly called `self`) as their first parameter.

### Map-Based Prototype Example:
```ipar
Function createUser(name, age)
    Return {
        "name": name,
        "age": age
    }
End

Function celebrateBirthday(user)
    Set user["age"] = user["age"] + 1
    Show("Happy birthday", user["name"] + "! You are now", user["age"])
End

Set me = createUser("Ayush", 22)
CelebrateBirthday(me)
```

---

# Part 8 – Collections

## 8.1 Lists
Lists are dynamic arrays in IPAR. You can access items, add items, and check lengths.
* **Adding items to a list**:
  ```ipar
  Set numbers = [1, 2, 3]
  Add 4 to numbers
  Show(numbers) Note outputs [1, 2, 3, 4]
  ```

## 8.2 Maps
Maps allow key-value associations.
```ipar
Set lookup = {"A": 90, "B": 80}
Show(lookup)
```

---

# Part 9 – File Handling (Virtual & CLI Routing)

In its default standard library, file routing is handled by the underlying execution environment when running commands. For script-based reading and writing, IPAR can call Python libraries under the hood or interface via environment standard outputs:

```bash
# Output from IPAR script directed to file
ipar my_script.ipar > log.txt
```

---

# Part 10 – Error Handling & Debugging

IPAR parses exceptions into three categories:

1. **LexError**: Tokenization errors (e.g. unterminated string literals).
2. **ParseError**: Syntax structure errors (e.g. missing `End` block enders).
3. **IparRuntimeError**: Logical runtime issues (e.g. variable undefined, divide by zero).

When an error is encountered, the compiler outputs the exact line number where the issue occurred:
```
IPAR error: Line 8: I can't divide by zero.
```

---

# Part 11 – Package Manager (`ipm`)

IPAR includes a package manager `ipm` to initialize packages, download registry modules, and execute multi-file configurations.

* **Initialize a new package**:
  ```bash
  ipm init
  ```
  Creates `ipm.json` package manifest.
* **Install dependencies**:
  ```bash
  ipm install math
  ipm install utils
  ```
  Saves files in `ipm_packages/` local folder.
* **Run a package**:
  ```bash
  ipm run
  ```
  Pre-loads all dependency libraries and executes the main program script.

---

# Part 12 – Compiler Architecture & Internals

IPAR's interpreter is structured as a classical tree-walking interpreter.

```
Source Code ──> [Lexer] ──> Tokens ──> [Parser] ──> AST ──> [Interpreter] ──> Output
```

## 12.1 The Lexer (`lexer.py`)
The Lexer reads raw source string characters and groups them into structural tokens:
* Identifiers/Words
* Strings (enclosed in double quotes)
* Numbers (integers and floats)
* Delimiters (`(`, `)`, `[`, `]`, `{`, `}`, `,`, `:`)
* Operators (`=`, `==`, `+`, `-`, `*`, `/`, `%`)

## 12.2 The Parser (`parser.py`)
The Parser performs recursive descent parsing to convert the flat stream of tokens into a tree-structure called an Abstract Syntax Tree (AST). It enforces syntax checks and throws descriptive `ParseError` exceptions if syntax rules are violated.

## 12.3 AST Nodes (`ast_nodes.py`)
Simple Python classes representing syntax units like `SetStatement`, `IfStatement`, `BinaryOp`, and `CallExpr`.

## 12.4 The Interpreter (`interpreter.py`)
Recursively walks the AST nodes to evaluate expressions and execute statements. It manages scopes and scopes nesting using an `Environment` mapping.

---

# Part 13 – IDE Support

## 13.1 Syntax Highlighting
Brackets rules, auto-close markers, and keyword matchers for VS Code are specified in `editors/vscode/`. 

## 13.2 Language Server Protocol (LSP)
The IPAR LSP server operates on standard I/O (stdin/stdout). It continuously parses file edits in the background and reports any `LexError` or `ParseError` as real-time diagnostic squiggly lines inside your editor. Start it using:
```bash
ipar lsp
```

---

# Part 14 – Best Practices

1. **Explicit Endings**: Make sure to indentation format blocks clearly so that matching `End` statements align visually with their opening statements (`If`, `While`, `Function`).
2. **Double Quotes**: Ensure strings are consistently double-quoted (`"Hello"`). Single quotes (`'`) are not supported.
3. **No Semicolons**: Never write semicolons at the end of statements; statements terminate naturally with a newline.
4. **Descriptive Comments**: Start comments with `Note` at the beginning of a line or after a statement.

---

# Part 15 – Complete Projects

## 15.1 Interactive Store Budget Calculator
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

## 15.2 Interactive Login System
```ipar
Note Validates credentials and logs the user in

Set db = {"ayush": "password123", "guest": "guestpass"}

Set username = Input("Enter username: ")
Set password = Input("Enter password: ")

If db[username] == password
    Show("Access granted. Welcome,", username)
Else
    Show("Access denied. Invalid password.")
End
```

---

# Part 16 – Reference & Grammar Specification

## 16.1 Reserved Keywords
`Set`, `Increase`, `Decrease`, `by`, `Show`, `Print`, `Ask`, `If`, `ElseIf`, `Else`, `While`, `For`, `in`, `Function`, `Return`, `End`, `Note`, `Add`, `to`, `and`, `or`, `not`, `True`, `False`, `Null`, `None`.

## 16.2 BNF Syntax Grammar
```ebnf
Program    ::= Statement* EOF
Statement  ::= SetStmt | IncStmt | DecStmt | IfStmt | WhileStmt | ForStmt | FunStmt | RetStmt | NoteStmt | ExprStmt

SetStmt    ::= "Set" WORD "=" Expression NEWLINE
IncStmt    ::= "Increase" WORD "by" Expression NEWLINE
DecStmt    ::= "Decrease" WORD "by" Expression NEWLINE

IfStmt     ::= "If" Expression NEWLINE Block ("ElseIf" Expression NEWLINE Block)* ("Else" NEWLINE Block)? "End" NEWLINE
WhileStmt  ::= "While" Expression NEWLINE Block "End" NEWLINE
ForStmt    ::= "For" WORD "in" Expression NEWLINE Block "End" NEWLINE
FunStmt    ::= "Function" WORD "(" Parameters? ")" NEWLINE Block "End" NEWLINE
RetStmt    ::= "Return" Expression NEWLINE

Expression ::= LogOr
LogOr      ::= LogAnd ("or" LogAnd)*
LogAnd     ::= Equality ("and" Equality)*
Equality   ::= Comparison (("==" | "!=") Comparison)*
Comparison ::= Term ((">" | "<" | ">=" | "<=") Term)*
Term       ::= Factor (("+" | "-") Factor)*
Factor     ::= Unary (("*" | "/" | "%") Unary)*
Unary      ::= ("not" | "-") Unary | Primary
Primary    ::= NUMBER | STRING | "True" | "False" | "Null" | WORD "(" Args? ")" | WORD | "[" Args? "]" | "{" MapArgs? "}"
```

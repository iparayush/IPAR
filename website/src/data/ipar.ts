export interface IparExample {
  id: string;
  file: string;
  title: string;
  category: string;
  code: string;
  output: string;
}

export interface DocSection {
  slug: string;
  title: string;
  summary: string;
  content: string[];
  code?: string;
  output?: string;
}

export const PROJECT_INFO = {
  name: "IPAR",
  fullTitle: "IPAR Programming Language",
  creator: "Ayush Suresh Ipar",
  tagline: "From Beginner to Native Machine Code.",
  version: "0.1.0-alpha",
  releaseTag: "v0.1.0-alpha",
  license: "MIT",
  repoUrl: "https://github.com/iparayush/IPAR",
  issuesUrl: "https://github.com/iparayush/IPAR/issues",
  contributingUrl: "https://github.com/iparayush/IPAR/blob/main/CONTRIBUTING.md",
  changelogUrl: "https://github.com/iparayush/IPAR/blob/main/CHANGELOG.md",
  bookPdfUrl: "https://github.com/iparayush/IPAR/raw/main/IPAR_Programming_Language_Book.pdf",
  npmPackage: "ipar-lang",
  tarballs: {
    macosArm64: "https://github.com/iparayush/IPAR/releases/download/v0.1.0-alpha/ipar-0.1.0-alpha-macos-arm64.tar.gz",
    linuxX64: "https://github.com/iparayush/IPAR/releases/download/v0.1.0-alpha/ipar-0.1.0-alpha-linux-x64.tar.gz"
  }
};

export const VERIFIED_EXAMPLES: IparExample[] = [
  {
    id: "hello",
    file: "examples/hello.ipar",
    title: "Hello, IPAR!",
    category: "Basics",
    code: `fn main() {
    Show("Hello, IPAR!");
}`,
    output: "Hello, IPAR!"
  },
  {
    id: "math",
    file: "examples/math.ipar",
    title: "Factorial & Fibonacci",
    category: "Recursion",
    code: `fn factorial(n: int) -> int {
    if n <= 1 {
        return 1;
    }
    return n * factorial(n - 1);
}

fn fibonacci(n: int) -> int {
    if n <= 0 {
        return 0;
    }
    if n == 1 {
        return 1;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

fn main() {
    print("factorial(5) = ");
    println(factorial(5));

    print("fibonacci(7) = ");
    println(fibonacci(7));
}`,
    output: "factorial(5) = 120\nfibonacci(7) = 13"
  },
  {
    id: "primes",
    file: "examples/primes.ipar",
    title: "Prime Sieve (2..50)",
    category: "Algorithms",
    code: `fn is_prime(n: int) -> bool {
    if n < 2 { return false; }
    if n == 2 { return true; }
    if n % 2 == 0 { return false; }

    let d = 3;
    while d * d <= n {
        if n % d == 0 { return false; }
        d += 2;
    }
    return true;
}

fn main() {
    println("Primes up to 50:");
    let count = 0;
    for n in 2..51 {
        if !is_prime(n) { continue; }
        print(n);
        print(" ");
        count++;
    }
    println();
    println("Total primes: " + to_string(count));
}`,
    output: "Primes up to 50:\n2 3 5 7 11 13 17 19 23 29 31 37 41 43 47 \nTotal primes: 15"
  },
  {
    id: "sorting",
    file: "examples/sorting.ipar",
    title: "Bubble Sort on [int]",
    category: "Arrays",
    code: `fn bubble_sort(nums: [int]) {
    let n = len(nums);
    for i in 0..n {
        let swapped = false;
        for j in 0..(n - i - 1) {
            if nums[j] > nums[j + 1] {
                let tmp = nums[j];
                nums[j] = nums[j + 1];
                nums[j + 1] = tmp;
                swapped = true;
            }
        }
        if !swapped { break; }
    }
}

fn print_arr(label: string, nums: [int]) {
    print(label + " [");
    for i in 0..len(nums) {
        if i > 0 { print(", "); }
        print(nums[i]);
    }
    println("]");
}

fn main() {
    let data: [int] = [42, 7, 19, 3, 25, 11, 1];
    print_arr("Before:", data);
    bubble_sort(data);
    print_arr("After: ", data);
}`,
    output: "Before: [42, 7, 19, 3, 25, 11, 1]\nAfter:  [1, 3, 7, 11, 19, 25, 42]"
  },
  {
    id: "struct_demo",
    file: "examples/struct_demo.ipar",
    title: "Structs & Field Mutation",
    category: "Structs",
    code: `struct Point { x: int, y: int }
struct Rect { origin: Point, width: int, height: int }

fn area(r: Rect) -> int {
    return r.width * r.height;
}

fn translate(p: Point, dx: int, dy: int) {
    p.x = p.x + dx;
    p.y = p.y + dy;
}

fn main() {
    let r = Rect {
        origin: Point { x: 2, y: 3 },
        width: 10,
        height: 4,
    };
    println("Area: " + to_string(area(r)));
    translate(r.origin, 5, -1);
    println("Moved origin: " + to_string(r.origin.x) + ", " + to_string(r.origin.y));
}`,
    output: "Area: 40\nMoved origin: 7, 2"
  },
  {
    id: "string_demo",
    file: "examples/string_demo.ipar",
    title: "Strings & stdlib/string.ipar",
    category: "Strings",
    code: `import "stdlib/string.ipar";

fn main() {
    let greeting = "Hello, " + "IPAR!";
    println("Text: " + greeting);
    println("Length: " + to_string(len(greeting)));
    println("First char: " + to_string(greeting[0]));
    println("Slice: " + substring(greeting, 7, 4));
    println("Starts with Hello? " + to_string(starts_with(greeting, "Hello")));
    println("Contains IPAR? " + to_string(contains(greeting, "IPAR")));

    let num = parse_int("42");
    println("Answer=" + to_string(num * 2));
    println("Compare 'apple' < 'banana': " + to_string("apple" < "banana"));
}`,
    output: "Text: Hello, IPAR!\nLength: 12\nFirst char: H\nSlice: IPAR\nStarts with Hello? true\nContains IPAR? true\nAnswer=84\nCompare 'apple' < 'banana': true"
  },
  {
    id: "imports_demo",
    file: "examples/imports_demo.ipar",
    title: "Imports & Math Stdlib",
    category: "Modules",
    code: `import "stdlib/math.ipar";
import "helpers/banner.ipar";

fn main() {
    print_banner("Imports & Stdlib Demo");
    println("abs(-42) = " + to_string(abs(-42)));
    println("max(18, 99) = " + to_string(max(18, 99)));
    println("pow(2, 10) = " + to_string(pow(2, 10)));
    println("sqrt(81.0) = " + to_string(sqrt(81.0)));
}`,
    output: "=== Imports & Stdlib Demo ===\nabs(-42) = 42\nmax(18, 99) = 99\npow(2, 10) = 1024\nsqrt(81.0) = 9"
  }
];

export const DOC_SECTIONS: DocSection[] = [
  {
    slug: "introduction",
    title: "Introduction",
    summary: "What IPAR is, why it was built, and how it compiles to native machine code.",
    content: [
      "IPAR is a statically typed, ahead-of-time compiled programming language implemented in C++20 with a lightweight C static runtime (libipar_runtime.a).",
      "Programs use the .ipar extension and compile via iparc into standalone executables on macOS Apple Silicon (ARM64) and Linux x86_64 using the default LLVM IR backend."
    ],
    code: `fn main() {\n    Show("Hello, IPAR!");\n}`,
    output: "Hello, IPAR!"
  },
  {
    slug: "installation",
    title: "Installation",
    summary: "Install iparc on macOS ARM64, Linux x64, via npm, or from C++20 source.",
    content: [
      "iparc invokes host clang to assemble object code and link executables. On macOS install Xcode Command Line Tools (xcode-select --install); on Ubuntu/Debian install clang, make, cmake, and python3.",
      "Prebuilt v0.1.0-alpha binaries are available via npm (npx ipar-lang / npm install -g ipar-lang) and GitHub Release tarballs for macOS ARM64 and Linux x64."
    ],
    code: `npx ipar-lang run examples/hello.ipar\n# or install globally\nnpm install -g ipar-lang\niparc doctor`
  },
  {
    slug: "getting-started",
    title: "Getting Started",
    summary: "Compile vs. run workflows with iparc build and iparc run.",
    content: [
      "Every standalone IPAR executable begins inside fn main(). Use iparc run <file.ipar> during quick iteration, or iparc build <file.ipar> -O2 -o <output> to emit a native binary."
    ],
    code: `iparc build examples/hello.ipar -o hello\n./hello`,
    output: "Hello, IPAR!"
  },
  {
    slug: "syntax",
    title: "Syntax",
    summary: "Brace-delimited blocks, semicolons, comments, and imports.",
    content: [
      "IPAR groups blocks with { ... } rather than indentation. Simple statements end with a semicolon (;). Single-line (//) and block (/* ... */) comments are supported."
    ]
  },
  {
    slug: "variables",
    title: "Variables",
    summary: "Mutable let bindings, immutable const declarations, and top-level globals.",
    content: [
      "Declare mutable bindings with let and immutable constants with const. Type annotations are optional when initialized from an expression; reassigning a const triggers E2010."
    ],
    code: `const LIMIT = 10;\nfn main() {\n    let count = 0;\n    count += 5;\n    println(count);\n}`
  },
  {
    slug: "data-types",
    title: "Data Types",
    summary: "int, float, bool, char, string, void, [T], [T; N], and struct.",
    content: [
      "Primitives include signed 64-bit int, IEEE-754 64-bit float, bool (true/false), char, UTF-8 string, and void. Composite types include dynamic arrays [T], fixed arrays [T; N], and named struct types."
    ]
  },
  {
    slug: "operators",
    title: "Operators",
    summary: "Arithmetic, comparison, short-circuit logic, compound assignment, and ranges.",
    content: [
      "Supports +, -, *, /, %, compound updates (+=, -=, *=, /=, %=), prefix/postfix ++ and --, comparisons (==, !=, <, <=, >, >=), short-circuit && and ||, logical !, and half-open ranges a..b."
    ]
  },
  {
    slug: "conditions",
    title: "Conditions",
    summary: "Boolean branching with if / else if / else.",
    content: [
      "Conditions must evaluate to bool (enforced at compile time via E2017)."
    ],
    code: `fn main() {\n    let x: int = 10;\n    if x > 5 {\n        print("Greater");\n    } else {\n        print("Smaller");\n    }\n}`,
    output: "Greater"
  },
  {
    slug: "loops",
    title: "Loops",
    summary: "while loops, half-open for .. in ranges, break, and continue.",
    content: [
      "for i in start..end iterates from start up to end - 1. Both while and for support break and continue (checked against loop scope via E2024/E2025)."
    ],
    code: `fn main() {\n    let sum = 0;\n    for i in 1..20 {\n        if i % 2 == 0 { continue; }\n        if i > 11 { break; }\n        sum += i;\n    }\n    println("Sum of odd integers 1..11: " + to_string(sum));\n}`,
    output: "Sum of odd integers 1..11: 36"
  },
  {
    slug: "functions",
    title: "Functions",
    summary: "Typed parameters, recursion, and exhaustive return checking.",
    content: [
      "Functions start with fn, declare parameter types (name: Type), and specify -> ReturnType when returning a value. Non-void functions are checked on every execution path (E2022)."
    ]
  },
  {
    slug: "arrays",
    title: "Arrays",
    summary: "Bounds-checked dynamic [T] and fixed-size [T; N] arrays.",
    content: [
      "Use len(arr) on any array and push(arr, val) on dynamic arrays. Out-of-bounds reads or writes fail safely at runtime."
    ]
  },
  {
    slug: "strings",
    title: "Strings",
    summary: "Heap concatenation, lexicographical comparison, slicing, and stdlib/string.ipar.",
    content: [
      "Strings support +, ==, !=, <, <=, >, >=, len(s), character indexing s[i], substring(s, start, len), to_string(val), and parse_int(s)."
    ]
  },
  {
    slug: "compiler-architecture",
    title: "Compiler Architecture",
    summary: "C++20 pipeline from Lexer to clang linking.",
    content: [
      "iparc processes source through Lexer -> Parser (AST) -> Import Resolver -> SemanticAnalyzer -> IRGenerator -> LLVMIRCodeGen / ARM64CodeGen -> clang link against libipar_runtime.a."
    ]
  },
  {
    slug: "llvm-backend",
    title: "LLVM Backend",
    summary: "Default host-triple LLVM IR emission and clang optimization flags.",
    content: [
      "--backend llvm is the default and supports all v0.1.0-alpha features across macOS and Linux with -O0..-O3 optimization. --backend arm64 is an experimental integer-only assembly backend."
    ]
  },
  {
    slug: "cli-reference",
    title: "CLI Reference",
    summary: "All iparc commands and flags.",
    content: [
      "Core commands: iparc build, iparc run, iparc check, iparc emit-ir, iparc emit-llvm, iparc emit-asm, iparc emit-obj, iparc fmt, iparc repl, iparc doctor, and iparc --version."
    ]
  },
  {
    slug: "examples",
    title: "Examples",
    summary: "Verified example programs from the IPAR repository.",
    content: [
      "Explore 16 standalone programs in examples/ covering recursion, primes, sorting, structs, strings, file I/O, panic/assert, and module imports."
    ]
  },
  {
    slug: "faq",
    title: "FAQ",
    summary: "Common questions about IPAR v0.1.0-alpha.",
    content: [
      "Does IPAR use Python or a VM? No—iparc is written in C++20 and compiles ahead of time to native machine code via LLVM IR and clang. GCC does not compile .ipar files directly.",
      "What platforms are supported today? macOS Apple Silicon (ARM64) and Linux x86_64 have prebuilt release tarballs; macOS Intel and Windows prebuilt binaries are planned."
    ]
  }
];

# IPAR Programming Language (`ipar-lang`)

**IPAR** (`v0.1.0-alpha`) is a statically typed, natively compiled programming language targeting macOS and Linux via LLVM IR (default) and experimental Apple Silicon ARM64 assembly.

This npm package installs a thin wrapper that downloads the prebuilt native `iparc` compiler, `libipar_runtime.a`, and standard library (`stdlib/*.ipar`) from GitHub Releases on `postinstall`.

## Quick Start

```bash
# Run directly with npx
npx ipar-lang run hello.ipar

# Or install globally
npm install -g ipar-lang
iparc --version
iparc run hello.ipar
```

Example (`hello.ipar`):

```ipar
fn main() {
    println("Hello, IPAR!");
}
```

## Prerequisites

`iparc` uses your system `clang` toolchain to compile LLVM IR object files and link executables:
- **macOS:** `xcode-select --install`
- **Ubuntu/Debian:** `sudo apt install clang`

Supported platforms in `v0.1.0-alpha`: macOS (`arm64`, `x64`) and Linux (`x64`, `arm64`). Windows is not yet supported.

## Documentation

Full language specification, compiler architecture, and examples live at [github.com/iparayush/IPAR](https://github.com/iparayush/IPAR).

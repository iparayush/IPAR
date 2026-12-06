# IPAR Installation & Configuration Guide

**Language:** IPAR  
**Compiler:** `iparc`  
**Platform:** macOS Apple Silicon (ARM64 / AArch64)  
**Author:** Ayush Suresh Ipar  

---

## 1. System Requirements

To install and run the IPAR language compiler on your Mac:

- **Hardware:** Apple Silicon Mac (M1, M2, M3, M4, or Pro/Max/Ultra variants)
- **Operating System:** macOS 11.0 (Big Sur) or newer
- **C++ Toolchain:** Apple Clang with C++20 support (included with Xcode Command Line Tools)
- **Make:** Standard BSD Make (`/usr/bin/make`)
- **Python:** Python 3 (for running automated test suites)

To verify that your system is ready, run:
```bash
clang++ --version
make --version
uname -m
```
The architecture (`uname -m`) must output `arm64`.

---

## 2. Installing Xcode Command Line Tools

If `clang++` or `make` is not found, install the command line tools:

```bash
xcode-select --install
```

Follow the on-screen prompt to complete the installation.

---

## 3. Building and Installing IPAR

From the root directory of the IPAR repository:

### Method A: One-Command Installation (Recommended)

```bash
./install.sh
```

This runs the automated build, compiles `libipar_runtime.a` and `iparc`, copies the files to your personal bin directory (`~/.local/bin`), and displays verification details.

### Method B: Using Make

```bash
# 1. Compile compiler and runtime
make

# 2. Run the automated test suite
make test

# 3. Install to ~/.local
make install
```

---

## 4. Installed Locations

The installation script places all files in standard Unix user paths:

| Component | Default Path | Purpose |
| :--- | :--- | :--- |
| **Compiler Binary** | `~/.local/bin/iparc` | The command-line compiler driver |
| **Runtime Library** | `~/.local/lib/libipar_runtime.a` | Standard runtime static library (I/O, memory) |
| **Runtime Header** | `~/.local/include/ipar/ipar_runtime.h` | C interface definition for standard library |

---

## 5. Configuring PATH

Ensure `~/.local/bin` is in your shell `PATH`. On macOS (using `zsh`):

1. Open your `~/.zshrc` file:
   ```bash
   nano ~/.zshrc
   ```

2. Add this line at the end:
   ```bash
   export PATH="$HOME/.local/bin:$PATH"
   ```

3. Reload the shell:
   ```bash
   source ~/.zshrc
   ```

---

## 6. Verifying the Installation

Check that `iparc` is globally available:

```bash
iparc version
```

Expected output:
```text
iparc version 1.0.0 (Apple Silicon arm64-apple-darwin)
IPAR Native Systems Programming Language Compiler
```

Test running your first program:

```bash
echo 'fn main() { print("IPAR is fully operational!\n"); }' > test.ipar
iparc run test.ipar
```

Expected output:
```text
IPAR is fully operational!
```

---

## 7. Uninstallation

To remove IPAR from your system:

```bash
make uninstall
```
Or manually delete the installed files:
```bash
rm -f ~/.local/bin/iparc
rm -f ~/.local/lib/libipar_runtime.a
rm -rf ~/.local/include/ipar
```

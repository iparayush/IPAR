# IPAR Package Manager (`ipm`) Design Document

**Status:** Design Specification (Planned for `v0.2.0-alpha`)  
**Manifest File:** `ipar.toml`  
**Lockfile:** `ipar.lock`

---

## 1. Goals

`ipm` will manage IPAR projects, third-party dependencies, and local workspace builds on top of `iparc`'s native `import` system (introduced in `v0.1.0-alpha`).

Key design principles:
- **Zero-config single files:** Standalone `.ipar` scripts continue compiling directly with `iparc build file.ipar` without requiring `ipar.toml`.
- **Reproducible builds:** Exact resolved dependency versions and SHA-256 checksums recorded in `ipar.lock`.
- **Simple search path integration:** `ipm` resolves package names into concrete `.ipar` paths passed or mapped for `iparc`.

---

## 2. Manifest Format (`ipar.toml`)

```toml
[package]
name = "hello_ipar"
version = "0.1.0"
edition = "2026"
entry = "src/main.ipar"
license = "MIT"
authors = ["Ayush Suresh Ipar"]

[dependencies]
json = { git = "https://github.com/ipar-lang/ipar-json.git", tag = "v0.1.0" }
utils = { path = "../local-utils" }

[build]
backend = "llvm"
opt_level = 2
```

---

## 3. Directory Layout

```text
my_app/
├── ipar.toml
├── ipar.lock
├── src/
│   └── main.ipar
└── .ipar/
    └── packages/       # Cached dependencies fetched by ipm
```

---

## 4. Planned CLI Workflow

| Command | Behavior |
| :--- | :--- |
| `ipm init <name>` | Scaffolds `ipar.toml` and `src/main.ipar` |
| `ipm add <pkg>` | Adds dependency to `ipar.toml` and updates `ipar.lock` |
| `ipm build` | Resolves dependencies and invokes `iparc build` on `[package].entry` |
| `ipm run` | Builds and executes the package entry binary |
| `ipm test` | Runs `tests/*.ipar` in the package |

---

## 5. Compiler Integration

When `iparc` encounters `import "pkg/mod.ipar";` inside a project containing `ipar.toml`:
1. Resolve relative to the importing file.
2. Check `stdlib/` for built-in standard library modules.
3. Check `.ipar/packages/<pkg>/src/` (or path dependencies declared in `ipar.toml`).
4. Apply the existing DFS cycle detector (`E1008`) and module deduplication across all resolved files.

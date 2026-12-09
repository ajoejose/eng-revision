---
title: "Compiling and linking"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Compiling and linking

> **Prereqs:** [C language](03-c-language.md) · **Home of:** the build pipeline, symbols and libraries · **Used by:** [reading assembly](05-reading-assembly.md), [CMake](../08-build-and-codebases/01-cmake.md), [Linux internals](../03-os/10-linux-internals.md), [other tools](../09-debugging-profiling/09-other-tools.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Building has four steps: **preprocess** (.c → expanded source) → **compile** (→ assembly) → **assemble** (→ object file .o) → **link** (→ executable or library).
- Each object file has a **symbol table** (defined and undefined names) and **relocations** (places to patch with final addresses).
- The linker resolves undefined symbols against other objects and libraries and applies relocations. "Undefined reference" = no definition found; "multiple definition" = two found.
- **Static libraries** (.a) are copied into the executable; **shared libraries** (.so/.dll) are loaded at runtime by the dynamic loader, saving memory and allowing updates.
- **Visibility** controls which symbols a shared library exports; position-independent code (PIC) lets a library load at any address.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does the linker do?* — Combines object files and libraries, resolves each undefined symbol to one definition, assigns final addresses and patches relocations.
2. *Static vs shared library?* — Static: code copied into the executable at link time, no runtime dependency. Shared: one copy loaded at runtime and shared between processes; can be updated separately but must be found by the loader.
3. *Undefined reference error: three causes?* — Missing library on the link line, wrong library order (for static libs), or a name mismatch such as C vs C++ mangling (missing extern "C").

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
"Undefined reference", "multiple definition", "symbol not found at runtime", ABI mismatches between libraries: these errors come from the build pipeline, not your logic. Large C++ projects (LLVM, PyTorch, vendor runtimes) also rely on shared libraries, plugins and symbol visibility.

## Mental model
```
a.c ─cpp─▶ a.i ─cc1─▶ a.s ─as─▶ a.o ┐
b.c ─────────────────────────▶ b.o ┼─ ld ─▶ app (executable) ─ at run time ld.so loads libfoo.so
              libfoo.a / libfoo.so ┘
```
`gcc -E` (preprocess), `-S` (to assembly), `-c` (to object), default (link). `-save-temps` keeps every stage.

## Core concepts
- **Object files** (ELF .o): sections (.text, .data, .bss, .rodata), a **symbol table** (defined: `T`, `D`, `B`; undefined: `U`), and **relocations** (places to patch once addresses are known).
- **Linking**: resolve each undefined symbol to exactly one definition; merge sections; apply relocations. Archive (.a) members are pulled in only if they resolve something still undefined, so **order matters** (`-lfoo` after the objects that need it).
- **Errors**: undefined reference (missing definition, wrong library order, C/C++ mangling mismatch, missing template instantiation); multiple definition (non-inline definition in a header included twice).
- **Static vs shared**: static copies code into the binary (simple deployment, bigger); shared loads at run time (shared memory, updates, but versioning and search-path issues). `-fPIC` required for shared libraries.
- **Dynamic linking**: ld.so maps libraries, resolves symbols through the **GOT/PLT** (lazy binding by default); search order: RPATH/RUNPATH, `LD_LIBRARY_PATH`, `/etc/ld.so.cache`. `dlopen`/`dlsym` load plugins at run time.
- **Visibility**: `-fvisibility=hidden` + `__attribute__((visibility("default")))` on the public API: smaller export tables, faster loading, fewer clashes. Symbol versioning (`GLIBC_2.34`) keeps old binaries working.
- **Name mangling**: C++ encodes namespaces and types in symbol names (`_ZN4mlir…`); `extern "C"` disables it for C-compatible APIs. `c++filt` demangles.
- **ABI**: calling convention, type layout, name mangling, exception tables; mixing libraries built with different `_GLIBCXX_USE_CXX11_ABI` or compilers can break.

## In my work
LLVM/MLIR-based tools link dozens of static or shared libraries; a common failure is linking a pass plugin against a different LLVM build than the host tool (symbol mismatches at `dlopen`). PyTorch extensions and Python bindings (pybind11/nanobind) are shared libraries loaded by Python, where visibility and the C++ ABI flag matter.

## Across the industry
| Tool | Role |
|---|---|
| GNU ld, gold, lld, mold | linkers (lld/mold much faster for big C++) |
| ld.so (glibc), musl loader | dynamic loaders |
| nm, readelf, objdump, ldd | inspection |
| LTO plugins | link-time optimisation across objects |

## Gotchas
- Static library order: dependencies must come after dependents (or use `--start-group`).
- Two copies of the same static library in different shared objects means two copies of its globals.
- `LD_LIBRARY_PATH` set in your shell but not in CI explains "works on my machine".

## Recall
- Q:: Name the four build stages. ;; A:: Preprocess, compile, assemble, link.
- Q:: What is a relocation? ;; A:: A record in an object file saying where an address must be patched once the final location of a symbol is known.
- Q:: What does `nm` show? ;; A:: The symbols in an object or library, with their type (defined, undefined, etc.).
- Q:: What is position-independent code? ;; A:: Code that works at any load address, using relative addressing and a global offset table; required for shared libraries.
- Q:: Why does extern "C" matter for linking? ;; A:: It turns off C++ name mangling so C and C++ code agree on symbol names.
- Q:: What does the dynamic loader do? ;; A:: At program start (or dlopen), finds shared libraries, maps them into memory and resolves their symbols.

## You can now…
- [ ] Walk a source file through all four build stages with the right gcc flags
- [ ] Diagnose undefined-reference and multiple-definition errors
- [ ] Explain GOT/PLT, RPATH/RUNPATH and symbol visibility

## References
- John Levine, *Linkers and Loaders*
- Ian Lance Taylor's linker blog series (2007)
- Ulrich Drepper, How To Write Shared Libraries
- man ld(1), ld.so(8)

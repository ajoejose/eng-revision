---
title: "Compiling and linking"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Compiling and linking

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** preprocess → compile → assemble → link, object files, symbols, relocations, static vs shared libraries, visibility, loader basics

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
TODO

## Mental model
TODO (one analogy + one diagram + where the analogy breaks)

## Core concepts
TODO

## In my work
TODO (public sources only. Prompts: why does XDNA do it this way? what breaks if…? why does NVIDIA differ?)

## Across the industry
TODO (one comparison table)

## Gotchas
TODO

## Recall
- Q:: Name the four build stages. ;; A:: Preprocess, compile, assemble, link.
- Q:: What is a relocation? ;; A:: A record in an object file saying where an address must be patched once the final location of a symbol is known.
- Q:: What does `nm` show? ;; A:: The symbols in an object or library, with their type (defined, undefined, etc.).
- Q:: What is position-independent code? ;; A:: Code that works at any load address, using relative addressing and a global offset table; required for shared libraries.
- Q:: Why does extern "C" matter for linking? ;; A:: It turns off C++ name mangling so C and C++ code agree on symbol names.
- Q:: What does the dynamic loader do? ;; A:: At program start (or dlopen), finds shared libraries, maps them into memory and resolves their symbols.

## You can now…
- [ ] TODO

## References
TODO

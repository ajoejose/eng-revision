---
title: "Other tools"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Other tools

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** strace, ltrace, objdump, nm, readelf, ldd, Compiler Explorer

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `strace` traces system calls (what files a program opens, where it blocks); `ltrace` traces library calls.
- `objdump -d` disassembles; `nm` lists symbols; `readelf -a` shows ELF headers and sections; `ldd` lists shared-library dependencies.
- **Compiler Explorer** (godbolt) shows the assembly for small snippets across compilers and flags.
- `c++filt` demangles C++ symbol names.
- `time -v` (GNU) reports peak memory; `hyperfine` benchmarks commands statistically.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *A program can't find a config file. How do you see where it looks?* — strace -e trace=openat ./prog shows every path it tries to open.
2. *Which tool tells you missing shared libraries?* — ldd ./prog (shows 'not found').
3. *How do you check whether a function was inlined?* — Look for its symbol and calls in objdump -d output or in Compiler Explorer.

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
- Q:: Demangle a C++ symbol? ;; A:: c++filt.
- Q:: List symbols in a library? ;; A:: nm (nm -D for dynamic symbols).
- Q:: Show ELF sections? ;; A:: readelf -S.
- Q:: Trace library calls? ;; A:: ltrace.
- Q:: Benchmark command-line programs with statistics? ;; A:: hyperfine.

## You can now…
- [ ] TODO

## References
TODO

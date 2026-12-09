---
title: "Other tools"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Other tools

> **Prereqs:** [compile and link](../01-foundations/04-compile-and-link.md), [Linux shell](../01-foundations/10-linux-shell.md) · **Home of:** binary and system inspection tools · **Used by:** [core dumps](05-core-dumps.md), [compiler debugging](07-compiler-debugging.md)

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
Many problems aren't in your code's logic but around it: a missing library, a wrong symbol version, a file the program can't open, a function the compiler didn't inline. These small tools answer such questions in seconds without a debugger.

## Mental model
Ask "which layer is wrong?" and pick the tool for that layer:
```
system calls (files, sockets, waits)   → strace
library calls                          → ltrace
which libraries get loaded             → ldd, LD_DEBUG=libs
symbols in a binary                    → nm, readelf -s, c++filt
sections, headers, relocations         → readelf, objdump -h/-r
generated code                         → objdump -d, Compiler Explorer
time and memory                        → /usr/bin/time -v, hyperfine
```

## Core concepts
- **strace**: `strace -f -e trace=openat,execve ./app` (which files and programs); `-p PID` attaches to a running process to see where it's blocked; `-c` summarises syscall counts and time.
- **ltrace**: library call tracing (`ltrace -e malloc+free`); less reliable with modern linkers.
- **ldd ./app**: shared libraries and where they resolve; "not found" explains startup failures. `LD_DEBUG=libs ./app` shows the loader's search.
- **nm**: `nm -C lib.so | grep Kernel` (demangled), `nm -D` dynamic symbols; `U` = undefined (needed from elsewhere), `T` = defined in text.
- **readelf**: `-h` header (architecture, entry), `-S` sections, `-s` symbols, `-d` dynamic section (NEEDED, RPATH/RUNPATH), `--debug-dump` DWARF.
- **objdump**: `-d -C --no-show-raw-insn` disassemble; `-S` interleave source (with `-g`); `-r` relocations. `llvm-objdump` handles more targets.
- **c++filt**: demangle `_ZN4mlir2OpE…`.
- **Compiler Explorer** (godbolt.org): compare compilers, flags and targets on a snippet; check vectorisation, inlining, codegen.
- **/usr/bin/time -v**: max resident set size, page faults; **hyperfine**: statistical CLI benchmarking with warm-up.
- **lsof** (open files and ports), **pmap** (process memory map), **perf** (see [perf](04-perf-and-profiling.md)).

## In my work
Typical NPU toolchain issues: "undefined symbol" when loading a plugin (nm/ldd to find the mismatched library version), XRT failing to find the xclbin or device (strace on `openat`), and checking an AIE ELF's sections and symbols with the target-aware llvm-objdump/readelf from the AIE toolchain.

## Across the industry
| Platform | Equivalents |
|---|---|
| macOS | dtruss, otool, nm, `DYLD_PRINT_LIBRARIES` |
| Windows | Process Monitor, dumpbin, Dependencies |
| GPU binaries | cuobjdump, nvdisasm; roc-obj / llvm-objdump for AMDGPU |

## Gotchas
- `ldd` can execute the binary's loader; don't run it on untrusted binaries.
- Stripped binaries have no symbols; keep debug info separately (`objcopy --only-keep-debug`).
- strace slows the program heavily; timing-dependent bugs may disappear.

## Recall
- Q:: Demangle a C++ symbol? ;; A:: c++filt.
- Q:: List symbols in a library? ;; A:: nm (nm -D for dynamic symbols).
- Q:: Show ELF sections? ;; A:: readelf -S.
- Q:: Trace library calls? ;; A:: ltrace.
- Q:: Benchmark command-line programs with statistics? ;; A:: hyperfine.

## You can now…
- [ ] Find why a program fails to start using ldd, LD_DEBUG and strace
- [ ] Inspect symbols and sections with nm, readelf and objdump
- [ ] Check codegen for a snippet on Compiler Explorer

## References
- man pages: strace(1), ltrace(1), ldd(1), nm(1), readelf(1), objdump(1)
- Compiler Explorer (godbolt.org)
- hyperfine documentation

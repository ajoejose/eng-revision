---
title: "gdb"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# gdb

> **Prereqs:** [compiling and linking](../01-foundations/04-compile-and-link.md), [reading assembly](../01-foundations/05-reading-assembly.md) · **Home of:** gdb · **Used by:** [core dumps](05-core-dumps.md), [compiler debugging](07-compiler-debugging.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Build with `-g` (and `-O0` or `-Og` for easy stepping); optimised code shows `<optimized out>` variables and jumps around.
- Core loop: `break file:line` / `break func if cond`, `run`, `next` / `step` / `finish`, `bt`, `frame N`, `info locals`, `print expr`.
- Inspect memory with `x/16xw addr`, types with `ptype`, arrays with `p *arr@n`; STL pretty-printers show containers.
- **Watchpoints** (`watch var`) stop when memory changes: the fastest way to find who corrupts data. `thread apply all bt` debugs hangs and deadlocks.
- Advanced: `attach PID`, `gdbserver` for remote targets, `catch throw`, `layout asm` + `stepi`, and record/replay with `rr` to step backwards.

**Must-know numbers and formulas**
- lldb equivalents: b, r, n, s, finish, bt, frame select, p, memory read, watchpoint set.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you find what overwrites a variable?* — Set a watchpoint (watch var, or watch -l *(int*)addr) and continue; gdb stops at the instruction that writes it.
2. *A multithreaded program hangs. What do you do in gdb?* — Attach or interrupt, then thread apply all bt to see each thread's stack; look for threads waiting on locks held by each other.
3. *Why do variables show `<optimized out>`?* — At -O2 the value lives only in registers or was eliminated; build with -Og or -O0, or inspect registers and assembly.

</details>
<!-- p0:end -->

---

## Why it exists

When a compiler crashes, a runtime hangs or a kernel launcher corrupts memory, a debugger finds the cause faster than printf. gdb is the standard on Linux, and using it well (watchpoints, thread inspection, scripting) is a mark of a strong systems engineer.

## Mental model

A pause button and microscope for a running program: stop it at chosen points, inspect every variable and memory location, step forward one line or instruction, and ask to stop the moment a particular value changes.

```
 $ g++ -g -O0 prog.cpp -o prog
 $ gdb --args ./prog 1024
 (gdb) break gemm.cpp:42 if i == 100
 (gdb) run
 (gdb) bt                    # where am I?
 (gdb) p A[i*N + k]          # inspect values
 (gdb) watch C[5]            # stop when C[5] changes
 (gdb) continue
```

**Where the analogy breaks:** optimised code doesn't map line-by-line to source; variables may be "optimized out" and execution jumps around.

## Core concepts

### 1. Building for debugging
`-g` adds debug info; `-O0` or `-Og` keeps code close to source. `-O2 -g` (RelWithDebInfo) works but expect reordered lines and missing variables.

### 2. Breakpoints and stepping
`break file:line`, `break func`, conditional (`if expr`), temporary (`tbreak`); `run`, `continue`, `next` (step over), `step` (step into), `finish` (run to return), `until` (finish a loop).

### 3. Inspecting state
`bt` (backtrace), `frame N`, `info locals/args`, `print expr` (with `/x` formats), `p *arr@n` (array slices), `ptype`, `x/16xw addr` (raw memory). STL pretty-printers show containers readably.

### 4. Watchpoints
`watch var` stops when a value changes (hardware watchpoints, a few at a time); `rwatch`/`awatch` for reads. The fastest way to find who corrupts memory.

### 5. Threads and signals
`info threads`, `thread N`, `thread apply all bt` (find deadlocks), `set scheduler-locking on` (step one thread), `catch throw` (C++ exceptions), `handle SIGSEGV`.

### 6. Attaching and remote debugging
`gdb -p PID` attaches to a running process; `gdbserver` on a target plus `target remote host:port` debugs embedded or remote systems.

### 7. Low level and automation
`layout asm` / TUI, `stepi`, `info registers`; breakpoint `commands` to log and continue; Python scripting; `rr` for record and replay with reverse execution.

### Running example
The tiled GEMM gives wrong results at N = 197 only. Set `break gemm.cpp:<inner loop> if j >= N`, run, and inspect `jj`, `T` and the loop bounds: the bug is a missing `min(jj + T, N)` in one loop. A watchpoint on `C[196*N + 196]` shows which iteration writes the wrong value.

### 🔬 P2: Advanced use
Pretty-printers for custom types, `.gdbinit` scripts, non-stop mode, debugging forked processes (`follow-fork-mode`), and debugging JIT-compiled code.

## In my work

Prompts:
- How would you debug a crash inside an mlir-opt pass for an AIE lowering?
- How do you debug host code that waits forever on an NPU fence?

## Across the industry

| gdb | lldb |
|---|---|
| break f / b f | b f / breakpoint set -n f |
| run / r | run / r |
| bt | bt |
| p x | p x / frame variable x |
| watch x | watchpoint set variable x |
| info threads | thread list |
| x/16xw addr | memory read -fx -c16 addr |

## Gotchas

- **Debugging -O2 code without knowing variables can be optimized out.**
- **Too many software watchpoints** (very slow); use hardware ones.
- **Forgetting `--args`** when passing program arguments.

## Recall
- Q:: Set a conditional breakpoint? ;; A:: break file.cpp:42 if i == 100.
- Q:: Print 10 elements of a pointer array? ;; A:: p *arr@10.
- Q:: Step into vs step over? ;; A:: step enters calls; next steps over them.
- Q:: Debug a remote embedded target? ;; A:: Run gdbserver (or OpenOCD) on the target and target remote host:port from gdb.
- Q:: What does rr add? ;; A:: Record a run once, then replay deterministically, including reverse execution.
- Q:: Stop when a C++ exception is thrown? ;; A:: catch throw.

## You can now…
- [ ] Build for debugging and set conditional breakpoints.
- [ ] Inspect stacks, variables, arrays and raw memory.
- [ ] Use watchpoints to find memory corruption.
- [ ] Debug multithreaded hangs and attach to running processes.

## References
- GDB manual (sourceware.org/gdb/documentation).
- rr project documentation (rr-project.org).
- LLDB to GDB command map (lldb.llvm.org).

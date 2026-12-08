---
title: "gdb"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# gdb

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** build flags and optimised code, breakpoints, stepping, print/x/ptype, pretty-printers, watchpoints, threads, catch, commands, TUI and asm, Python, attach, gdbserver, record and rr; lldb command map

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
- Q:: Set a conditional breakpoint? ;; A:: break file.cpp:42 if i == 100.
- Q:: Print 10 elements of a pointer array? ;; A:: p *arr@10.
- Q:: Step into vs step over? ;; A:: step enters calls; next steps over them.
- Q:: Debug a remote embedded target? ;; A:: Run gdbserver (or OpenOCD) on the target and target remote host:port from gdb.
- Q:: What does rr add? ;; A:: Record a run once, then replay deterministically, including reverse execution.
- Q:: Stop when a C++ exception is thrown? ;; A:: catch throw.

## You can now…
- [ ] TODO

## References
TODO

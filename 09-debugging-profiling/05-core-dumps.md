---
title: "Core dumps"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Core dumps

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** enabling, loading in gdb, triage from a backtrace

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A core dump is a snapshot of a crashed process's memory and registers, for debugging after the fact.
- Enable them with `ulimit -c unlimited`; `/proc/sys/kernel/core_pattern` (or systemd-coredump with `coredumpctl`) decides where they go.
- Load with `gdb ./prog core`; `bt` shows the crash stack; inspect variables and threads as usual.
- Keep the exact binary and debug symbols for each release so dumps can be read.
- Common causes: null or dangling pointers, stack overflow, aborts from assertions or std::terminate.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *A service crashed overnight. How do you debug it?* — Get the core dump (coredumpctl or core_pattern path), load it in gdb with the matching binary and symbols, run bt and thread apply all bt, then inspect state.
2. *Why keep debug symbols for releases?* — Without matching symbols, the dump's stacks and variables can't be mapped to source.
3. *What does SIGABRT in a dump usually mean?* — An assertion failure, std::terminate, or detected heap corruption.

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
- Q:: Enable core dumps in a shell? ;; A:: ulimit -c unlimited.
- Q:: List systemd core dumps? ;; A:: coredumpctl list.
- Q:: Open a core in gdb? ;; A:: gdb ./prog core.
- Q:: Where is the core location configured? ;; A:: /proc/sys/kernel/core_pattern.
- Q:: What does a dump contain? ;; A:: The process's memory and register state at the crash.

## You can now…
- [ ] TODO

## References
TODO

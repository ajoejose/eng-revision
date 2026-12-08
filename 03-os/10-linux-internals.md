---
title: "Linux internals"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Linux internals

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** /proc and /sys, ELF, dynamic loader, LD_PRELOAD, cgroups, namespaces

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `/proc` exposes process and kernel state (e.g. /proc/PID/maps, /proc/meminfo); `/sys` exposes devices and drivers.
- Executables are **ELF** files: headers, sections (.text, .data, .bss) and segments the loader maps.
- The **dynamic loader** (ld.so) loads shared libraries at start-up; `LD_PRELOAD` injects a library first to override functions.
- **cgroups** limit and account resources (CPU, memory, I/O); **namespaces** isolate views (PID, network, mount). Together they make containers.
- Useful commands: `top/htop`, `vmstat`, `iostat`, `lsof`, `strace`, `perf`, `dmesg`.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do containers work on Linux?* — Namespaces give a process its own view of PIDs, network, mounts and so on; cgroups cap its resources; an image provides its file system.
2. *What does LD_PRELOAD let you do?* — Load a library before others so its symbols override, e.g. to intercept malloc or trace calls.
3. *Where do you see a process's memory mappings?* — /proc/PID/maps (and smaps for details).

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
- Q:: What is ELF? ;; A:: Executable and Linkable Format: the standard binary format on Linux.
- Q:: What does dmesg show? ;; A:: The kernel log, including driver messages.
- Q:: cgroups vs namespaces? ;; A:: cgroups limit resources; namespaces isolate what a process can see.
- Q:: Which tool lists open files and sockets? ;; A:: lsof.
- Q:: Where are device attributes exposed? ;; A:: /sys (sysfs).

## You can now…
- [ ] TODO

## References
TODO

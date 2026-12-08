---
title: "Startup code and linker scripts"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Startup code and linker scripts

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** reset handler, .data/.bss initialisation, sections, linker scripts

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- On reset the CPU loads the stack pointer and jumps to the **reset handler**.
- Startup code copies initialised data (**.data**) from flash to RAM, zeroes **.bss**, sets up clocks, then calls `main` (and C++ constructors).
- The **linker script** defines memory regions (FLASH, RAM) and places sections in them, defining symbols the startup code uses.
- Sections: `.text` (code), `.rodata` (constants), `.data` (initialised globals), `.bss` (zero-initialised), stack and heap.
- Map files (`-Wl,-Map`) show where everything landed and how much memory is used.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does startup code do before main?* — Set the stack, copy .data from flash to RAM, zero .bss, configure clocks and FPU, run constructors, call main.
2. *.data vs .bss?* — .data holds initialised globals (initial values stored in flash); .bss holds zero-initialised globals (only cleared at startup).
3. *What is a linker script for?* — Describing the memory layout and telling the linker where to place each section.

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
- Q:: Where are .data initial values stored? ;; A:: In flash, copied to RAM at startup.
- Q:: What is the first entry of the Cortex-M vector table? ;; A:: The initial stack pointer.
- Q:: How do you check memory usage after linking? ;; A:: Read the map file or use size.
- Q:: What is .rodata? ;; A:: Read-only constant data.
- Q:: What does the MEMORY command in a linker script do? ;; A:: Defines named memory regions with origin and length.

## You can now…
- [ ] TODO

## References
TODO

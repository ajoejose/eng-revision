---
title: "Startup code and linker scripts"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Startup code and linker scripts

> **Prereqs:** [compile and link](../01-foundations/04-compile-and-link.md), [memory map and buses](../04-embedded-architecture/03-memory-map-and-buses.md) · **Home of:** startup code and linker scripts · **Used by:** [boot process](../03-os/13-boot-process.md), [embedded debugging](../09-debugging-profiling/06-embedded-debugging.md)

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
On a microcontroller, nothing runs before your code: no loader, no OS. Startup code and the linker script are what place code in flash, set up RAM, and get to `main`. They also explain where every byte of memory goes.

## Mental model
```
reset → CPU reads vector table: [0] initial SP, [1] Reset_Handler
Reset_Handler:
  copy .data  (load address in flash → run address in RAM)
  zero .bss
  SystemInit() (clocks, FPU, caches), __libc_init_array() (C++ constructors)
  main()
```

## Core concepts
- **Sections**: `.isr_vector` (vector table), `.text` (code), `.rodata` (constants), `.data` (initialised globals: stored in flash, copied to RAM), `.bss` (zero-initialised, RAM only), `.heap`, `.stack`, custom sections (`.ramfunc`, `.dma_buffers`).
- **Linker script** (GNU ld):
```ld
MEMORY {
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}
SECTIONS {
  .isr_vector : { KEEP(*(.isr_vector)) } > FLASH
  .text   : { *(.text*) *(.rodata*) } > FLASH
  _sidata = LOADADDR(.data);
  .data   : { _sdata = .; *(.data*) _edata = .; } > RAM AT > FLASH
  .bss    : { _sbss = .; *(.bss*) *(COMMON) _ebss = .; } > RAM
  _estack = ORIGIN(RAM) + LENGTH(RAM);
}
```
  `> RAM AT > FLASH` = run address (VMA) in RAM, load address (LMA) in flash; symbols like `_sdata` are used by startup code.
- **KEEP** prevents `--gc-sections` from discarding the vector table; `-ffunction-sections -fdata-sections -Wl,--gc-sections` removes unused code.
- **Placing code/data**: `__attribute__((section(".ramfunc")))` for flash-erase routines or speed; DMA buffers in non-cacheable or DMA-reachable RAM.
- **Inspecting**: `arm-none-eabi-size app.elf` (text/data/bss), map file (`-Wl,-Map=app.map`) for per-symbol placement, `nm --size-sort`.
- **Stack sizing**: static analysis (`-fstack-usage`), stack painting (fill with a pattern, check high-water mark), MPU guard.

## In my work
The same concepts appear in accelerator toolchains: AIE core ELFs have their own linker scripts placing code in program memory and buffers/stack in local data memory banks, and running out of the 16 KB program memory or misplacing buffers shows up at link time. Embedded experience with map files transfers directly.

## Across the industry
| Toolchain | Linker script style |
|---|---|
| GCC/binutils, LLVM lld | GNU ld scripts |
| Arm Compiler (armlink) | scatter files |
| IAR | .icf files |
| Zephyr | generated linker scripts from device tree/Kconfig |

## Gotchas
- Forgetting to copy `.data` gives globals with garbage initial values.
- Static constructors not run (missing `__libc_init_array`) breaks C++ globals.
- Stack and heap growing into each other corrupt memory silently.

## Recall
- Q:: Where are .data initial values stored? ;; A:: In flash, copied to RAM at startup.
- Q:: What is the first entry of the Cortex-M vector table? ;; A:: The initial stack pointer.
- Q:: How do you check memory usage after linking? ;; A:: Read the map file or use size.
- Q:: What is .rodata? ;; A:: Read-only constant data.
- Q:: What does the MEMORY command in a linker script do? ;; A:: Defines named memory regions with origin and length.

## You can now…
- [ ] Walk through the reset sequence to main
- [ ] Write a minimal linker script with VMA/LMA for .data
- [ ] Use size, map files and gc-sections to manage memory

## References
- GNU ld manual: Linker Scripts
- Arm CMSIS startup files
- Embedded Artistry and Memfault Interrupt blog posts on linker scripts and startup code

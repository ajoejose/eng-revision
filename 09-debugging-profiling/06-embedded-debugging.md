---
title: "Embedded debugging"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Embedded debugging

> **Prereqs:** [gdb](01-gdb.md), [interrupt controllers](../04-embedded-architecture/04-interrupt-controllers.md), [startup and linker scripts](../05-embedded-software/03-startup-and-linker-scripts.md) · **Home of:** embedded debugging · **Used by:** [accelerator debugging](08-accelerator-debugging.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Microcontrollers are debugged through **JTAG** or **SWD** probes (J-Link, ST-Link, CMSIS-DAP) with **OpenOCD** or vendor servers bridging to gdb.
- Hardware breakpoints are few (e.g. 4–8 on Cortex-M); flash code can't take software breakpoints.
- **HardFault triage** on Cortex-M: read the stacked PC and LR from the exception frame and the fault status registers (CFSR, HFSR, MMFAR, BFAR).
- Trace and logging: SWO/ITM printf, RTT, or GPIO toggles with a logic analyser for timing.
- On Linux-capable SoCs (Versal Arm cores), use gdbserver or JTAG via the vendor debugger.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you find where a HardFault happened?* — In the fault handler, read the stacked exception frame (PC at fault, LR) and decode CFSR/HFSR (and BFAR/MMFAR addresses) to see the cause.
2. *Why are hardware breakpoints limited?* — They're comparator registers in the debug unit, and code in flash can't be patched with breakpoint instructions.
3. *How do you measure ISR timing without a debugger stopping it?* — Toggle a GPIO on entry and exit and measure with a logic analyser or scope.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Embedded targets have no screen, often no OS and little memory; bugs show up as resets, hangs or HardFaults. Debug probes, fault registers and trace are the only way in, and the same ideas (JTAG, hardware breakpoints, trace) apply to SoCs and accelerator bring-up.

## Mental model
```
host: gdb ── (TCP) ── OpenOCD / J-Link GDB server ── USB ── probe ── SWD/JTAG ── target's debug access port
          halt, step, read/write memory and registers, set hardware breakpoints/watchpoints, flash
```

## Core concepts
- **JTAG** (TCK, TMS, TDI, TDO, optional TRST): daisy-chains multiple devices; also used for boundary scan and FPGA configuration. **SWD** (SWDIO, SWCLK): Arm's 2-wire alternative; **SWO** pin adds trace output.
- **Probes**: SEGGER J-Link, ST-LINK, CMSIS-DAP; AMD/Xilinx platform cable / SmartLynq for Zynq/Versal.
- **Servers**: OpenOCD, pyOCD, J-Link GDB server; then `arm-none-eabi-gdb app.elf` → `target extended-remote :3333`, `monitor reset halt`, `load`.
- **Breakpoints**: hardware breakpoint units (FPB: e.g. 6 on Cortex-M4, 4 on M0+) for code in flash; **watchpoints** (DWT comparators) stop on data access to an address: ideal for "who corrupts this variable?".
- **HardFault triage (Cortex-M)**:
  1. In the handler, find the active stack (EXC_RETURN bit 2: MSP vs PSP) and read the stacked frame: R0–R3, R12, LR, **PC** (faulting instruction), xPSR.
  2. Read **CFSR** (UFSR/BFSR/MMFSR bits: undefined instruction, unaligned access, divide by zero, imprecise/precise bus fault, MPU violation), **HFSR** (FORCED = escalated fault), **MMFAR/BFAR** (faulting address when valid).
  3. `addr2line -e app.elf <PC>` or `list *0x…` in gdb.
  Typical causes: null/wild pointers, stack overflow, unaligned access to packed structs, calling a function pointer with an even address (Thumb bit), executing from a non-executable region.
- **Logging and trace**: ITM/SWO printf, SEGGER RTT (memory-buffer based, very low overhead), ETM instruction trace (with trace probes), GPIO toggles + logic analyser for timing.
- **Linux-capable SoCs**: gdbserver on target over Ethernet, or JTAG via vendor debuggers (AMD Vitis debugger, XSDB) for bare-metal R5/A72 code.

## In my work
Versal bring-up uses XSDB/JTAG to inspect the PMC, R5F and A72 states, read memory and load images when boot fails; AIE-level debugging uses the AIE simulator, hardware event traces and (for some flows) the AIE debugger. The habits from MCU debugging (check fault registers first, use watchpoints for corruption, minimise intrusive logging) carry over.

## Across the industry
| Target | Debug path |
|---|---|
| Cortex-M MCUs | SWD + OpenOCD/J-Link + gdb, RTT/SWO |
| Cortex-A Linux boards | gdbserver, JTAG via vendor tools, kernel kgdb |
| FPGAs/Versal | JTAG (Vivado hardware manager, XSDB), ILA for logic |
| RISC-V | RISC-V debug spec, OpenOCD |

## Gotchas
- Breakpoints change timing; peripherals keep running while the core is halted (some have debug-freeze bits).
- Low-power modes can disconnect the debugger; enable debug-in-sleep bits during development.
- Optimised code makes stepping confusing; debug with `-Og` where possible.

## Recall
- Q:: SWD vs JTAG? ;; A:: SWD is Arm's 2-wire debug interface; JTAG is the 4–5-wire standard.
- Q:: What does OpenOCD do? ;; A:: Bridges a debug probe to gdb and flashes targets.
- Q:: Which register explains a Cortex-M fault cause? ;; A:: CFSR (configurable fault status register).
- Q:: What is SWO? ;; A:: Serial wire output for trace and printf over the debug port.
- Q:: Low-overhead logging on Cortex-M? ;; A:: SEGGER RTT or ITM via SWO.

## You can now…
- [ ] Connect gdb to an MCU through OpenOCD and flash, halt and step
- [ ] Triage a Cortex-M HardFault from the stacked frame and fault registers
- [ ] Choose between SWO/ITM, RTT, ETM and GPIO timing for tracing

## References
- Arm Cortex-M fault exception documentation (Armv7-M ARM, CFSR/HFSR)
- OpenOCD user guide
- SEGGER J-Link and RTT documentation
- Memfault Interrupt blog: How to debug a HardFault on an Arm Cortex-M MCU

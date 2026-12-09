---
title: "C for embedded"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# C for embedded

> **Prereqs:** [C language](../01-foundations/03-c-language.md), [number systems](../01-foundations/01-number-systems.md) · **Home of:** C pitfalls for embedded and systems code · **Used by:** [MMIO and ISRs](02-mmio-and-isrs.md), [peripherals and protocols](04-peripherals-and-protocols.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `volatile` tells the compiler every access matters (MMIO registers, variables changed by ISRs); it does **not** make code thread-safe or atomic.
- `restrict` promises no aliasing, enabling optimisation.
- Alignment and **packing**: packed structs match wire formats but cause slow or faulting unaligned access.
- **Endianness**: byte order differs between systems and protocols; convert explicitly (htonl, builtin byte swaps).
- Traps: integer promotion (uint8 + uint8 is int), signed/unsigned comparison, bitfield layout is implementation-defined, shifts of signed values.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *When must a variable be volatile?* — When it's a hardware register or changed outside normal flow (ISR, DMA) and every read or write must really happen.
2. *Does volatile make a variable safe between threads?* — No: it gives no atomicity or ordering between threads; use atomics or proper synchronisation.
3. *Why avoid bitfields for register maps?* — Their layout, ordering and access width are implementation-defined, so use masks and shifts.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Embedded and driver code talks to hardware through memory, shares data with interrupt handlers and parses binary protocols. Exactly the corners of C that application code never touches (volatile, alignment, endianness, promotion) decide whether it works.

## Mental model
The compiler assumes memory only changes when your code changes it, that pointers of different types don't alias, and that integer arithmetic follows promotion rules. Hardware breaks the first assumption; type punning breaks the second; small integer types trip the third.

## Core concepts
- **volatile**: every read and write happens, in program order relative to other volatile accesses. Use for MMIO registers and ISR-shared flags. Not atomic, not a memory barrier for other data, not for threads (use C11 atomics or barriers).
```c
#define UART_SR (*(volatile uint32_t *)0x40011000u)
while (!(UART_SR & TXE)) { }      // re-read every iteration
```
- **restrict** (C99): promises no other pointer accesses the same data in that scope; lets the compiler vectorise and reorder.
- **Alignment**: types must be at natural alignment on many CPUs; `_Alignas`, `alignof`; DMA buffers often need cache-line alignment.
- **Packing**: `__attribute__((packed))` removes padding to match wire formats; unaligned members then need byte-wise access (slow, or faults on some Cortex-M/R configurations). Prefer serialising field by field.
- **Endianness**: x86 and most Arm configs are little-endian; network order is big-endian. Use `htonl`/`ntohl`, `__builtin_bswap32`, or assemble from bytes:
```c
uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
```
- **Integer promotion**: `uint8_t a = 200, b = 100; a + b` is `int` 300; `(uint8_t)(a + b)` is 44. `~u8` gives a negative `int`. Signed/unsigned comparison converts the signed value (`-1 < 1u` is false).
- **Shifts**: shifting by ≥ width or shifting negative values is UB/implementation-defined; use unsigned and `1u << n`.
- **Bitfields**: order, packing and signedness are implementation-defined; don't map them onto hardware registers in portable code; use masks and shifts.
- **Strict aliasing**: reading a `float` through a `uint32_t*` is UB; use `memcpy` (optimised away) or a union in C.
- **Fixed-width types**: `<stdint.h>` everywhere; `size_t` for sizes.

## In my work
Host-side NPU code (drivers, runtime, firmware interfaces) deals with packed command structures, register maps and little-endian descriptors. AIE kernel code faces the same promotion and alignment issues with vector types: loads must respect vector alignment, and int8 arithmetic promotes unless done in vector/accumulator types.

## Across the industry
| Issue | Classic consequence |
|---|---|
| missing volatile | polling loop optimised into an infinite loop |
| packed + unaligned | HardFault on Cortex-M0, slow access elsewhere |
| endianness | wrong values when parsing network or file formats |
| promotion | checksum or overflow bugs with uint8/uint16 arithmetic |

## Gotchas
- `volatile` doesn't order normal memory accesses around it; use barriers (`__DMB()`, `atomic_thread_fence`).
- `sizeof` of a struct includes padding; never assume it equals the sum of fields.
- `char` signedness is implementation-defined; use `uint8_t` for bytes.

## Recall
- Q:: What does restrict promise? ;; A:: The pointer is the only way to access that object in its scope.
- Q:: Little vs big endian? ;; A:: Little-endian stores the least significant byte first; big-endian the most significant.
- Q:: What is integer promotion? ;; A:: Small integer types are converted to int before arithmetic.
- Q:: Why can packed structs be slow? ;; A:: Members may be unaligned, needing multiple accesses or faulting on some CPUs.
- Q:: Safe way to read a 32-bit big-endian value from a byte buffer? ;; A:: Assemble it with shifts from individual bytes (or memcpy then byte-swap).

## You can now…
- [ ] Use volatile correctly and say what it doesn't do
- [ ] Parse big-endian fields portably and avoid packed-struct pitfalls
- [ ] Predict results of integer promotion and signed/unsigned comparisons

## References
- Barr Group Embedded C Coding Standard
- SEI CERT C Coding Standard: INT and EXP rules
- John Regehr, Nine ways to break your systems code using volatile (blog, 2010)

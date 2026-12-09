---
title: "The C language"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The C language

> **Prereqs:** [number systems](01-number-systems.md) · **Home of:** C fundamentals · **Used by:** [C for embedded](../05-embedded-software/01-c-for-embedded.md), [compile and link](04-compile-and-link.md), [C++ language core](../06-cpp/01-language-core.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- C exposes memory directly: **pointers** hold addresses, `*p` reads the pointee, `&x` takes an address, and pointer arithmetic moves in units of the pointed-to type.
- Arrays **decay** to a pointer to their first element when passed to functions, so size information is lost.
- **Structs** lay members out in order with **padding** for alignment; `sizeof` includes padding.
- Storage duration: **automatic** (stack, ends at scope exit), **static** (whole program), **allocated** (`malloc`/`free`, you manage it).
- The **preprocessor** runs first: `#include` pastes files, `#define` substitutes text, `#if` selects code.

**Must-know numbers and formulas**
- sizeof(char) = 1 by definition; pointers are 8 bytes on 64-bit systems.
- struct {char c; int i;} is usually 8 bytes: 3 bytes of padding after c.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does `p + 1` mean for `int *p`?* — The address sizeof(int) bytes further on: the next int, not the next byte.
2. *Why does sizeof(arr) differ inside a function?* — Inside the function the parameter is a pointer, so sizeof gives the pointer size, not the array size.
3. *Why is struct padding added?* — So each member sits at an address aligned to its type's requirement, which the hardware needs for efficient (or legal) access.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
C is the language of kernels, drivers, firmware, runtimes and ABIs; C++ inherits its memory model. Reading and writing correct C (pointers, layout, lifetimes) is a baseline requirement for systems roles.

## Mental model
Memory is a big byte array; every object occupies a range of it; a pointer is an address plus a type that says how to interpret what's there and how far `p + 1` moves.
```c
int a[4] = {1,2,3,4};
int *p = a;          // a decays to &a[0]
*(p + 2) == a[2];    // pointer arithmetic in units of sizeof(int)
```

## Core concepts
- **Types**: `char` (1 byte, signedness implementation-defined), `short`, `int`, `long` (sizes vary by platform: `long` is 8 bytes on Linux x86-64, 4 on Windows), `float`, `double`; use `<stdint.h>` (`int32_t`, `uint8_t`) and `size_t`.
- **Pointers**: `&x`, `*p`, `p->field`, `NULL`; `void*` for generic memory; function pointers `int (*f)(int)`. Valid arithmetic only within an array (and one past the end).
- **Arrays**: contiguous; decay to pointers in most expressions and in function parameters (`void f(int a[])` is `int *a`): pass the length separately. Multi-dimensional arrays are row-major.
- **Strings**: `char` arrays ending in `'\0'`; `strlen` is O(n); buffer overflows come from missing terminators or bounds.
- **Structs**: members in declaration order with padding for alignment; `sizeof` includes trailing padding; `offsetof` gives member offsets.
- **Storage duration and scope**: automatic (stack), static (globals and `static` locals, zero-initialised), allocated (`malloc`/`calloc`/`realloc`/`free`). `static` at file scope also means internal linkage.
- **const and volatile** qualifiers; read declarations right to left.
- **Preprocessor**: `#include`, `#define` (parenthesise macro args and bodies), `#if/#ifdef`, include guards or `#pragma once`, `__FILE__`, `__LINE__`.
- **Undefined behaviour**: out-of-bounds access, use-after-free, double free, signed overflow, uninitialised reads, strict-aliasing violations, null dereference: the compiler may assume none happen.

## In my work
Driver interfaces, XRT's C API and firmware structures are C; AIE kernel code is C++ but its buffers are raw pointers into local memory with explicit sizes, so pointer arithmetic, alignment and bounds discipline from C apply directly.

## Across the industry
| Where C dominates | Why |
|---|---|
| Linux kernel, drivers | control over memory and layout |
| Embedded firmware, RTOS | small runtime, predictable code |
| Stable ABIs (CUDA driver API, Vulkan, OpenCL) | every language can call C |

## Gotchas
- `sizeof(arr)` inside a function taking `int arr[]` gives the pointer size.
- Macros evaluate arguments multiple times (`MAX(i++, j)`).
- `realloc` may move the block; keep the returned pointer, and don't lose the original on failure.

## Recall
- Q:: What is a dangling pointer? ;; A:: A pointer to memory that has been freed or gone out of scope.
- Q:: Stack vs heap allocation in C? ;; A:: Stack: automatic, freed at scope exit, fast. Heap: malloc/free, lives until freed.
- Q:: How do you reduce struct padding? ;; A:: Order members from largest to smallest alignment (or pack explicitly, at a performance cost).
- Q:: What does `const int *p` vs `int *const p` mean? ;; A:: Pointer to const int (can't change the value) vs const pointer to int (can't change the address).
- Q:: What does the preprocessor do? ;; A:: Text substitution before compilation: includes, macros and conditional compilation.
- Q:: What is undefined about reading an uninitialised local? ;; A:: Its value is indeterminate; reading it is undefined behaviour in most cases.

## You can now…
- [ ] Explain pointer arithmetic, array decay and struct padding with examples
- [ ] Name the storage durations and what initialises each
- [ ] List common UB in C and how to avoid it

## References
- Kernighan and Ritchie, *The C Programming Language* (2nd ed.)
- Jens Gustedt, *Modern C*
- SEI CERT C Coding Standard

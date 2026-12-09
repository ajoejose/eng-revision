---
title: "Object model and ABI"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Object model and ABI

> **Prereqs:** [classes and RAII](03-classes-and-raii.md), [compiling and linking](../01-foundations/04-compile-and-link.md), [C language (layout)](../01-foundations/03-c-language.md) · **Home of:** object layout, vtables, ABI · **Used by:** [UB and performance](13-undefined-behaviour-and-performance.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- An object's **layout**: members in declaration order with padding for alignment; `sizeof` is a multiple of the alignment.
- A class with virtual functions holds a hidden **vptr** to its class's **vtable** (array of function pointers); a virtual call loads the vptr, then the slot, then calls indirectly.
- **Empty base optimisation (EBO)** gives empty base classes zero size; C++20 `[[no_unique_address]]` does the same for members.
- The **ABI** fixes layout, calling convention, name mangling and exception handling so separately compiled code works together; Linux uses the **Itanium C++ ABI**.
- Changing a class's layout or virtual functions breaks ABI for code compiled against the old version.

**Must-know numbers and formulas**
- Typical sizes on x86-64: pointer 8, vptr 8; struct {char; double;} = 16.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does a virtual call cost?* — Two dependent loads (vptr, vtable slot) and an indirect call that blocks inlining; usually a few ns, more when mispredicted or cold.
2. *What breaks ABI compatibility?* — Changing member layout or order, adding or reordering virtual functions, changing inline function or template behaviour, or changing the standard library's ABI (e.g. libstdc++ dual ABI).
3. *What is EBO?* — An empty base class takes no space in the derived object, which policy-based and allocator-aware types rely on.

</details>
<!-- p0:end -->

---

## Why it exists

To reason about performance, interoperability and binary compatibility you need to know how C++ objects are laid out in memory, how virtual calls work, and what the ABI fixes. These questions come up in systems interviews ("what does a virtual call cost?", "why did this library update crash?") and in practice whenever host code talks to device code or C APIs.

## Mental model

A building with a standard floor plan agreed by all architects (the ABI). As long as everyone follows it, rooms built by different firms (separately compiled libraries) line up. A class's vtable is the building's directory in the lobby: to find the right office for a request, you look it up there.

```
 struct Base { virtual void f(); int a; };      object layout (x86-64 Itanium ABI)
 struct Derived : Base { void f() override; double d; };

 Derived object:  [ vptr → Derived vtable ][ a (4) ][ pad (4) ][ d (8) ]   sizeof = 24
 Derived vtable:  [ offset-to-top ][ RTTI ][ &Derived::f ] ...
 call b->f():     load vptr → load slot → indirect call
```

**Where the analogy breaks:** compilers can skip the directory when they can prove the dynamic type (devirtualisation), and multiple inheritance gives one object several directories.

## Core concepts

### 1. Layout, alignment and padding
Non-static members are laid out in declaration order (within an access level), each at an offset aligned to its type; the object's size is a multiple of its alignment. Reordering members from largest to smallest alignment reduces padding. `alignas` raises alignment (e.g. 64 bytes to avoid false sharing).

### 2. Standard-layout and trivial types
Standard-layout types have C-compatible layout (shareable with C and with device structs). Trivially copyable types can be copied with `memcpy`. These properties matter for DMA buffers and host/device structs.

### 3. Empty base optimisation
Empty base classes take no space; `[[no_unique_address]]` (C++20) does the same for members. Allocators, policies and comparators rely on it.

### 4. Virtual dispatch
Each polymorphic object holds a **vptr** to its class's **vtable**. A virtual call loads the vptr, loads the function pointer and calls it indirectly, which also blocks inlining. Cost: a few nanoseconds when cached and predicted; much more when cold or mispredicted. Multiple inheritance adds extra vptrs and `this`-adjusting thunks.

### 5. Name mangling and the ABI
Functions' symbols encode namespaces, classes and parameter types (`_ZN3foo3barEi`). The Itanium C++ ABI (used on Linux and most non-Windows platforms) fixes layout, vtables, mangling, exception handling and RTTI. Breaking changes: member layout, virtual function order, inline function or template behaviour, and standard-library ABI (libstdc++'s dual ABI for `std::string` in GCC 5).

### Running example
A host-side descriptor shared with an accelerator runtime should be standard-layout and trivially copyable, with fixed-width types and explicit alignment:
```cpp
struct alignas(16) TileDesc {   // standard-layout, trivially copyable
  uint64_t addr;
  uint32_t rows, cols;
  uint32_t ld;                  // leading dimension
  uint32_t flags;
};
static_assert(std::is_trivially_copyable_v<TileDesc> && sizeof(TileDesc) == 32);
```

### 🔬 P2: Deeper ABI topics
Calling conventions for vectors and structs, ABI tags, `std::launder`, pointer-interconvertibility, `start_lifetime_as` (C++23), devirtualisation and whole-program optimisation, and how C++ exceptions unwind using tables.

## In my work

Prompts:
- Which structs cross the host/device or user/kernel boundary in an accelerator stack, and what layout rules must they follow?
- Why are stable C APIs often wrapped around C++ runtimes?

## Across the industry

| | Itanium C++ ABI | MSVC ABI | C ABI |
|---|---|---|---|
| Platforms | Linux, macOS, most Unix | Windows | everywhere (lingua franca) |
| Mangling | `_Z...` | `?...` | none |

## Gotchas

- **Assuming `sizeof` is the sum of members** (padding).
- **memcpy of non-trivially-copyable types** is undefined behaviour.
- **Changing class layout in a shared library** without rebuilding clients.
- **Virtual calls in hot inner loops** that the compiler can't devirtualise.

## Recall
- Q:: Where is the vptr stored? ;; A:: Usually at the start of the object.
- Q:: What is name mangling? ;; A:: Encoding a function's namespace, class and parameter types into its symbol name.
- Q:: What does [[no_unique_address]] allow? ;; A:: An empty member to take no storage.
- Q:: Which ABI does Linux use for C++? ;; A:: The Itanium C++ ABI.
- Q:: Why may multiple inheritance adjust 'this'? ;; A:: Each base subobject sits at a different offset, so converting pointers adds an offset (thunks in vtables).

## You can now…
- [ ] Compute the layout and size of a struct with padding and alignment.
- [ ] Explain vptr/vtable dispatch and its cost.
- [ ] Explain standard-layout and trivially copyable types and why they matter for devices.
- [ ] List changes that break ABI.

## References
- Itanium C++ ABI specification (itanium-cxx-abi.github.io).
- S. Lippman, *Inside the C++ Object Model*.
- cppreference.com: object, alignment, standard-layout types.

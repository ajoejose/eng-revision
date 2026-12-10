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

> **Prereqs:** [classes and RAII](03-classes-and-raii.md), [reading assembly](../01-foundations/05-reading-assembly.md), [compiling and linking](../01-foundations/04-compile-and-link.md) · **Home of:** object layout, alignment and padding, EBO and `[[no_unique_address]]`, trivial/standard-layout/trivially copyable types, vtables and vptrs, multiple-inheritance thunks, name mangling, the Itanium C++ ABI and calling conventions · **Used by:** [UB and performance](14-undefined-behaviour-and-performance.md), [idioms](15-idioms.md), [memory model](10-memory-model-and-atomics.md) (false sharing), host/device descriptor design

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Members are laid out in **declaration order**, each at an offset that's a multiple of its alignment; the struct's size is a multiple of its largest alignment. **Order members from largest to smallest alignment** to minimise padding (`{char, double, char, int}` = 24 bytes; `{double, int, char, char}` = 16).
- A polymorphic object starts with a **vptr** pointing to its class's **vtable** (array of function pointers plus offset-to-top and RTTI). A virtual call is two dependent loads and an indirect call, and it **blocks inlining** unless the compiler can devirtualise (`final`, LTO, PGO).
- With multiple inheritance each base with virtuals has its own vptr; converting `Derived*` to the second base **adjusts the pointer**, and calls through it go via **thunks** that adjust `this` back.
- **Trivially copyable** types can be `memcpy`'d; **standard-layout** types have C-compatible layout. Structs shared with C, files, the network or a device must be both, with fixed-width types and explicit alignment, checked by `static_assert`.
- The **ABI** (on Linux: the Itanium C++ ABI + the System V calling convention) fixes layout, vtables, name mangling, exceptions and RTTI. Changing a class's layout, a virtual function's order or an inline function in a shipped header breaks binary compatibility.

**Must-know numbers**
- Empty class: `sizeof == 1`; as a base or `[[no_unique_address]]` member: 0.
- vptr = 8 bytes; pointer to member function = 16 bytes (Itanium); `std::string` = 32 bytes (libstdc++); `std::vector` = 24.
- System V x86-64: first 6 integer/pointer arguments in `rdi, rsi, rdx, rcx, r8, r9`, first 8 floating in `xmm0–7`; a class with a non-trivial destructor or copy constructor (e.g. `unique_ptr`) is passed **in memory**, not in a register.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does a virtual call work, and what does it cost?* — Load the vptr from the object, load the function pointer at a fixed slot in the vtable, call indirectly with `this`. Cost: ~1–3 ns when the vtable is in cache and the branch predictor guesses right, much more on a miss; the bigger cost is that the call can't be inlined, which blocks vectorisation and constant propagation across it.
2. *What's the size of `struct { char a; double b; char c; int d; }` and how do you shrink it?* — 24: `a` at 0, 7 bytes padding, `b` at 8, `c` at 16, 3 padding, `d` at 20, total 24 (multiple of 8). Reordering to `double, int, char, char` gives 16.
3. *Why do libraries expose C APIs around C++ implementations?* — The C ABI is stable and identical across compilers and standard-library versions; C++ ABIs differ (MSVC vs Itanium) and break when layouts, inline functions, templates or `std::string`'s representation change. An `extern "C"` API with opaque handles hides all of that.

</details>
<!-- p0:end -->

---

## Why it exists

The C++ standard describes behaviour, not bits. But a compiler must decide exactly where each member lives, how a virtual call finds its function, what a function's symbol is called and which registers carry its arguments. Those decisions form the **ABI** (application binary interface), and every object file that links together must agree on it. Knowing the object model lets you predict `sizeof`, design structs shared with hardware or other languages, reason about the real cost of virtual functions and polymorphism, read assembly and crash dumps, and understand why a library upgrade can break a program that wasn't even recompiled.

## Mental model

An object is a block of bytes; the type is a map of what lives at which offset.

```
 struct Bad { char a; double b; char c; int d; };          struct Good { double b; int d; char a; char c; };
 offset 0      8                16    20   24               offset 0       8      12 13 14  16
        [a|.......][bbbbbbbb][c|...][dddd]                         [bbbbbbbb][dddd][a][c][..]
        24 bytes, 10 of them padding                               16 bytes, 2 of them padding

 polymorphic:  [ vptr ─────────► vtable for Derived  ] [ members ... ]
                                 ├ offset-to-top (0)
                                 ├ typeinfo*  ───────► type_info for Derived (RTTI)
                     vptr points ├ &Derived::~Derived (complete)
                     here ─────► ├ &Derived::~Derived (deleting)
                                 └ &Derived::run  ... one slot per virtual, in declaration order
```

**Where the model breaks:** the standard allows a lot of freedom (it barely mandates vtables at all), and Windows (MSVC ABI) differs from Linux/macOS (Itanium) in layout of multiple and virtual inheritance, mangling and exception handling. Everything below is Itanium unless stated.

## Core concepts

### 1. Size, alignment and padding

Every type has an **alignment** (`alignof(T)`): its address must be a multiple of it. Scalars are usually aligned to their size (`double`: 8, `int`: 4, `char`: 1). Layout rules:

1. Members appear in declaration order (mandated regardless of access specifiers since C++23).
2. Each member is placed at the next offset that's a multiple of its alignment, inserting padding.
3. The struct's alignment is the largest member alignment, and its size is rounded up to a multiple of it, so arrays of it stay aligned (**tail padding**).

So: sort members by decreasing alignment, group bools and small fields together, and check with `sizeof`/`offsetof` or `pahole` (reads DWARF and prints holes).

Other tools:
- `alignas(64)` raises a type's or variable's alignment (to own a cache line and avoid [false sharing](10-memory-model-and-atomics.md), or to satisfy SIMD/DMA requirements). Since C++17, `new` respects over-alignment.
- `#pragma pack(1)` / `__attribute__((packed))` removes padding for wire formats, but members may become misaligned: slower on x86, a fault or a silent split access on some ARM/DSP cores, and taking a pointer to a packed member is a trap. Prefer explicit padding fields.
- **Bit-fields** (`uint32_t kind : 6;`) pack small fields, but bit order and straddling rules are implementation-defined. Don't use them to model hardware registers you share with another compiler; use masks and shifts.

### 2. Empty types and the empty base optimisation

Every complete object has a distinct address, so an empty class has `sizeof == 1`, and an empty *member* costs a byte plus padding. But an empty **base class** subobject may occupy zero bytes (**EBO**), and C++20's `[[no_unique_address]]` gives members the same right:

```cpp
struct WithEmptyMember { Empty e; int x; };                     // 8 bytes
struct WithNoUnique { [[no_unique_address]] Empty e; int x; };  // 4 bytes
```

This is how `std::unique_ptr` with a stateless deleter stays 8 bytes and how allocators, comparators and hashers in containers cost nothing ([smart pointers](05-smart-pointers-and-ownership.md)).

### 3. Type properties that matter

| Property | Means | Lets you | Broken by |
|---|---|---|---|
| **trivially copyable** | copy/move/destructor are trivial (compiler-generated, do nothing special) | `memcpy`, `std::bit_cast`, DMA the bytes, `vector` uses `memmove` | user-provided copy/move/destructor, virtual functions |
| **trivial** | trivially copyable + trivial default constructor | leave uninitialised cheaply, `malloc` storage | user-provided default constructor (`T() {}`) |
| **standard-layout** | C-compatible layout: one access level for data, no virtuals, no virtual bases, data in one class of the hierarchy | `offsetof`, sharing with C, first member at offset 0 | virtuals, mixed public/private data, data in base and derived |
| **aggregate** | no user-declared constructors, no private data, no virtuals | brace init, designated initialisers | any constructor (C++20) |
| **implicit-lifetime** | aggregates, trivial-destructor types with a trivial constructor | objects "appear" in `malloc`/`mmap`/`memcpy` storage (C++20) | non-trivial constructors and destructors |

Check them with `std::is_trivially_copyable_v<T>`, `std::is_standard_layout_v<T>`, etc., in a `static_assert` next to the type.

### 4. Virtual dispatch

A class with at least one virtual function is **polymorphic**. Each such class gets one **vtable** (emitted in the TU that defines its first non-inline virtual function, the "key function"); each object stores a **vptr** to it, set by the constructor of each class in turn (which is why virtual calls in constructors see the current class, [classes](03-classes-and-raii.md)).

```cpp
k->run(s);
```
```asm
mov  rax, [rdi]        ; load vptr from the object
call [rax + 16]        ; load the slot for run() and call it indirectly (this still in rdi)
```

Costs, in order of importance:
1. **No inlining.** The compiler doesn't know which function runs, so it can't inline it, propagate constants into it or vectorise across it. A virtual call inside an element-wise loop can make it 10× slower than a template version for this reason alone.
2. **Indirect branch prediction.** Cheap when the same target repeats (monomorphic call sites), expensive when targets alternate unpredictably.
3. **Memory.** Two dependent loads; a cold vtable or object costs cache misses. 8 bytes per object for the vptr.

**Devirtualisation:** the compiler can turn a virtual call into a direct (inlinable) one when it knows the dynamic type: the class or function is `final`, the object was created locally, whole-program/LTO analysis sees one implementation (`-fwhole-program-vtables`, `-fstrict-vtable-pointers`), or PGO adds a speculative `if (vptr == expected) direct_call(); else indirect_call();`.

Alternatives when dispatch is in a hot path: templates/CRTP (static polymorphism, [templates](08-templates-and-generic-code.md)), `std::variant` + `std::visit` (closed set of types, no heap), or hoisting the dispatch out of the loop (dispatch once per tensor, not once per element).

### 5. Multiple and virtual inheritance in memory

```
 struct A { virtual ~A(); int a; };  struct B { virtual ~B(); int b; };  struct AB : A, B { int c; };

 AB object (32 bytes):
 0  [ vptr (AB-in-A) ][ a ][pad]     ← A* and AB* point here
 16 [ vptr (AB-in-B) ][ b ][ c ]     ← B* points here (pointer adjusted by +16); c reuses B's tail padding
```

- Converting `AB*` → `B*` adds 16 (the lab prints the addresses); converting back subtracts. A `nullptr` stays `nullptr` (the compiler emits a null check).
- Calling a virtual through `B*` that `AB` overrides needs `this` to point at the `AB` start: the secondary vtable's slot points to a **thunk** that subtracts 16 and jumps to the real function.
- `dynamic_cast<void*>(p)` uses **offset-to-top** from the vtable to find the most-derived object's start.
- **Virtual bases** are found at run time: the vtable stores a **vbase offset**, so accessing a member of a virtual base is an extra load.
- A **pointer to member function** is 16 bytes in Itanium: a function pointer or vtable offset, plus a `this` adjustment for multiple inheritance.

### 6. RTTI

For each polymorphic class the vtable points to a `std::type_info` object. `typeid(*p)` reads it; `dynamic_cast` walks the inheritance graph stored in it. `type_info` equality is a pointer compare when type_info objects are uniqued at link time, a string compare otherwise (across shared libraries with hidden visibility, a known source of `dynamic_cast` failures in plugin systems). `-fno-rtti` removes all of this; LLVM and many embedded codebases use it with hand-rolled `isa<>`/`dyn_cast<>` ([classes](03-classes-and-raii.md)).

### 7. Name mangling

The linker only knows flat symbol names, so C++ encodes scope, parameter types and template arguments into the symbol:

| Source | Itanium symbol |
|---|---|
| `int foo::bar(int)` | `_ZN3foo3barEi` (`_Z` prefix, `N…E` nested name, `3foo` length-prefixed, `i` = int) |
| `void f(const char*)` | `_Z1fPKc` (`P` pointer, `K` const, `c` char) |
| `int max<int>(int, int)` | `_Z3maxIiET_S0_S0_` (template args in `I…E`) |
| `extern "C" int f(int)` | `f` |

`c++filt`, `nm -C` and `abi::__cxa_demangle` decode them (the lab demangles three). Return types aren't mangled for ordinary functions, which is why you can't overload on return type. "Undefined reference to `foo(int)`" with a demangled signature that looks right usually means a mismatch you can see only in the mangled name: `const`, `long` vs `long long`, or a different `std::string` ABI.

### 8. The ABI and calling conventions

The **Itanium C++ ABI** (Linux, macOS, Android, most non-Windows platforms on all architectures) specifies layout, vtables, mangling, RTTI, exception handling and guard variables for statics. The **platform calling convention** (System V AMD64, AAPCS64 on ARM) specifies registers:

| x86-64 System V | |
|---|---|
| integer/pointer args | `rdi, rsi, rdx, rcx, r8, r9`, then stack |
| float/vector args | `xmm0–xmm7` |
| return | `rax` (+`rdx`), `xmm0` |
| small trivially copyable structs (≤ 16 B) | split across registers |
| non-trivially-copyable class types | passed in memory via a hidden pointer, even if 8 bytes (`unique_ptr`) |
| callee-saved | `rbx, rbp, r12–r15` |

The last row is why passing `std::unique_ptr` by value isn't quite free compared with a raw pointer: it goes through the stack, and the caller still runs the destructor of the moved-from object.

**What breaks ABI** (a program that links against a newer library without recompiling crashes or misbehaves):
- adding/removing/reordering data members or bases of a class used across the boundary;
- adding or reordering virtual functions;
- changing inline functions, templates or default arguments in headers (old code keeps the old inlined copy);
- changing a standard-library type's representation: GCC 5 changed `std::string` (no more copy-on-write) and `std::list` (O(1) `size()`), so libstdc++ ships both, selected by `_GLIBCXX_USE_CXX11_ABI`. Linking objects built with different settings gives "undefined reference to `std::__cxx11::basic_string…`".

Ways to keep an ABI stable: a C API with opaque handles; the **pimpl** idiom (public class holds only a pointer, [idioms](15-idioms.md)); never changing virtual order (append only); **inline namespaces** for versioning (`namespace lib { inline namespace v2 { ... } }` mangles `v2` into every symbol so mixed versions fail at link time instead of at run time).

### Running example: a descriptor shared with an accelerator

```cpp
struct alignas(16) TileDesc {   // read by the device's DMA engine
  uint64_t addr;                // fixed-width types only
  uint32_t rows, cols;
  uint32_t ld;                  // leading dimension
  uint32_t flags;               // explicit: no bit-fields
};
static_assert(std::is_standard_layout_v<TileDesc> && std::is_trivially_copyable_v<TileDesc>);
static_assert(sizeof(TileDesc) == 32 && alignof(TileDesc) == 16);
static_assert(offsetof(TileDesc, flags) == 20);    // pin the layout the firmware expects
```

The `static_assert`s turn a layout change (someone adds a field or reorders) into a compile error instead of a device hang. No virtuals, no `std::string`, no pointers that mean something only in the host address space (`addr` is a device address).

### 🔬 P2: Deeper ABI topics

**Tail-padding reuse.** In Itanium, a derived class may place its members in a non-POD base's tail padding (the lab's `AB::c` sits at offset 28 inside `B`'s 16 bytes). That's why `memcpy`ing a base subobject (`memcpy(&base_ref, src, sizeof(Base))`) can overwrite a derived member, and why the standard restricts `memcpy` to complete trivially copyable objects.

**Object lifetime and raw storage.** `new (buf) T(args)` (placement new) starts an object's lifetime in existing storage. If you replace an object that has `const` or reference members, old pointers can't be used to reach the new object without `std::launder`. C++20 made objects of implicit-lifetime types appear automatically in storage from `malloc`, `memcpy` or `mmap`, and C++23's `std::start_lifetime_as<T>(p)` does it explicitly, legalising the "cast a DMA buffer to a struct" pattern that was technically UB before ([UB](14-undefined-behaviour-and-performance.md)).

**Constructor and destructor variants.** Itanium emits several symbols per constructor and destructor: `C1`/`D1` (complete object), `C2`/`D2` (base object, which skips virtual bases), and `D0` (deleting destructor: destroy then `operator delete`). Seeing `_ZN6WidgetD0Ev` in a stack trace tells you it came from a `delete`.

**ABI tags and versioning.** GCC's `[[gnu::abi_tag("cxx11")]]` is how the new `std::string` got a different mangled name (`std::__cxx11::basic_string`). Library authors use the same trick, or inline namespaces, to make incompatible changes link-time errors.

**Trivially relocatable types.** Moving a `std::string` or `unique_ptr` to a new address and forgetting the old one could be a plain `memcpy`, which would let `vector` reallocation become one `memmove`. Folly, BSL and Qt already exploit this with type traits; standardisation has been proposed (P1144, P2786) *(verify current status)*.

**Calling-convention costs in kernels.** Passing many small arguments to a non-inlined function in a hot loop costs register shuffling and spills; on accelerators with VLIW cores the compiler's ability to inline everything into one loop body is what makes software pipelining possible. Mark small helpers `inline`/`always_inline` and check the assembly.

## In my work

- **Host/device structs** (DMA buffer descriptors, kernel argument blocks, NPU instruction headers, control packets) must have one layout that both the host compiler (x86-64 GCC/Clang) and the device toolchain agree on. Standard-layout, fixed-width, explicit alignment and `static_assert`s on `sizeof`/`offsetof` are the defence; bit-fields and `bool` (size is implementation-defined) are avoided.
- **Kernel argument packing:** runtime APIs (XRT `set_arg`, CUDA `cudaLaunchKernel`) copy the bytes of each argument into an argument buffer whose layout matches the kernel's signature; a trivially copyable struct passed by value is the safe shape.
- **Plugin/driver boundaries** (an NPU plugin loaded by an inference runtime, a device library loaded with `dlopen`) are C APIs or versioned C++ interfaces so that the runtime and the plugin can be built by different compilers and standard libraries.
- **Virtual dispatch in compilers:** MLIR avoids C++ virtuals for op behaviour; ops are thin value handles and interfaces dispatch through tables looked up by type ID, which is cheaper and lets dialects register behaviour without a common base class.

Prompts:
- Which structs cross the host/device or user/kernel boundary in an accelerator stack, and what layout rules must they follow?
- What would you check first if a kernel reads garbage arguments after a toolchain upgrade?

## Across the industry

| | Itanium (Linux, macOS, Android) | MSVC (Windows) |
|---|---|---|
| Multiple inheritance | thunks, offset-to-top in vtable | `this`-adjust in vtable entries/thunks, different vbase tables |
| Mangling | `_ZN3foo3barEi` | `?bar@foo@@YAHH@Z` |
| Exceptions | table-based (`.eh_frame`, LSDA) | table-based on x64 (`.pdata`/`.xdata`) |
| Empty-base / `[[no_unique_address]]` | applied | EBO limited with multiple bases; `[[msvc::no_unique_address]]` |
| Pointer to member function | 16 bytes | 8–24 bytes depending on inheritance |

Other languages: Rust has no stable ABI (use `#[repr(C)]` and `extern "C"` at boundaries); Swift has a stable ABI on Apple platforms with resilience (layout can change behind an indirection); C is the universal FFI.

## Gotchas

- Assuming `sizeof(struct)` is the sum of its members.
- `#pragma pack` and taking the address of a misaligned member.
- `bool`, `enum` without a fixed underlying type, `long` (4 bytes on Windows, 8 on Linux), and bit-fields in structs shared across compilers.
- `memcpy` of non-trivially-copyable types (`std::string`, anything with virtuals): copies the vptr/pointers, then double-frees.
- Calling a virtual function in a hot inner loop.
- A class's vtable is emitted in the TU defining its first non-inline virtual function (the "key function"); if that's never defined you get "undefined reference to vtable for X".
- Mixing objects built with different `_GLIBCXX_USE_CXX11_ABI` values.
- Exceptions or RTTI comparisons across shared-library boundaries with hidden symbol visibility.

## Lab

[`labs/cpp/06_object_model_and_abi.cpp`](../labs/cpp/06_object_model_and_abi.cpp) checks the padding of `Bad` and `Good`, EBO and `[[no_unique_address]]`, vptr sizes, the +16 pointer adjustment for the second base, pointer-to-member sizes, the type properties of the `TileDesc` descriptor, cache-line alignment on the heap, and demangles three symbols.

Try:
1. Compile `struct Bad` with `-g` and run `pahole` on the binary (or `clang -Xclang -fdump-record-layouts`).
2. Put `k->run(s)` behind a `final` class and compare the assembly on Compiler Explorer with and without `final`.
3. `nm -C build/cpp/cpp_06_object_model_and_abi | grep vtable` — which classes have vtables, and how many entries does `AB`'s have?

## Recall
- Q:: sizeof `struct { char a; double b; char c; int d; }` on x86-64? ;; A:: 24 (a, 7 pad, b, c, 3 pad, d); reordering to double, int, char, char gives 16.
- Q:: What three rules decide struct layout? ;; A:: Members in declaration order; each at an offset that's a multiple of its alignment; total size rounded up to the largest alignment.
- Q:: Why is sizeof of an empty class 1, and when is it 0? ;; A:: Distinct objects need distinct addresses; as a base class (EBO) or a [[no_unique_address]] member it can take no space.
- Q:: What does a virtual call compile to? ;; A:: Load the vptr from the object, load the function pointer from a fixed vtable slot, call indirectly with this.
- Q:: Biggest performance cost of a virtual call? ;; A:: It can't be inlined (no constant propagation or vectorisation across it); second, indirect branch mispredictions.
- Q:: Name three ways a compiler can devirtualise a call. ;; A:: final classes/functions, knowing the dynamic type locally, whole-program/LTO analysis, or PGO speculative devirtualisation.
- Q:: What happens to the pointer when converting Derived* to its second base class? ;; A:: It's adjusted by the base's offset inside Derived; virtual calls through it go via thunks that adjust this back.
- Q:: Size of a pointer to member function in the Itanium ABI, and why? ;; A:: 16 bytes: a function pointer or vtable offset, plus a this-adjustment for multiple inheritance.
- Q:: What do trivially copyable and standard-layout each guarantee? ;; A:: Trivially copyable: safe to memcpy/bit_cast. Standard-layout: C-compatible layout (offsetof works, first member at offset 0).
- Q:: Demangle `_ZN3foo3barEi`. ;; A:: foo::bar(int).
- Q:: How is a std::unique_ptr argument passed under the System V ABI? ;; A:: In memory via a hidden pointer, because it has a non-trivial destructor, not in a register like a raw pointer.
- Q:: Name four changes that break a C++ library's ABI. ;; A:: Changing class data members or bases, adding/reordering virtual functions, changing inline functions/templates in headers, changing a std type's layout (e.g. GCC 5 std::string).
- Q:: What causes "undefined reference to vtable for X"? ;; A:: The key function (first non-inline virtual function) of X is declared but never defined, so no TU emits the vtable.
- Q:: What does _GLIBCXX_USE_CXX11_ABI select? ;; A:: libstdc++'s new (C++11-conforming, no COW) std::string and std::list ABI vs the old one; mixing them causes link errors.

## You can now…
- [ ] Compute sizeof/offsetof for any struct and reorder it to remove padding
- [ ] Use alignas, EBO and [[no_unique_address]] deliberately
- [ ] Explain trivially copyable, standard-layout, aggregate and implicit-lifetime, and check them with static_assert
- [ ] Draw a vtable and explain the cost of virtual calls and how devirtualisation works
- [ ] Explain pointer adjustment and thunks with multiple inheritance
- [ ] Read a mangled name and explain what breaks a C++ ABI
- [ ] Design a host/device descriptor that can't silently change layout

## References
- Itanium C++ ABI specification (itanium-cxx-abi.github.io/cxx-abi)
- S. Lippman, *Inside the C++ Object Model*
- System V AMD64 psABI; cppreference: Object, Classes (standard-layout), Type traits

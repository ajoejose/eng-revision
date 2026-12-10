---
title: "C++ question bank"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# C++ question bank

> **Prereqs:** the [C++ section](../06-cpp/README.md) · **Home of:** C++ interview question bank · **Used by:** [coding rounds](01-coding-rounds.md), [systems coding bank](04-systems-coding-bank.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Expect a C++ deep dive: move semantics, RAII and lifetime, the memory model, UB, templates, the object model, STL internals.
- Answer with a definition, a tiny example and a pitfall; the topic pages have the details.
- Common prompts: implement a smart pointer, a thread-safe queue, a vector, an LRU cache; explain vtables; find the bug in a snippet.
- Be ready to discuss performance: copies, allocations, cache-friendliness, inlining.
- Know which standard added what ([06/17](../06-cpp/17-standards-cpp11-to-cpp26.md)).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Implement a minimal unique_ptr: what must it have?* — Owning raw pointer, destructor that deletes, deleted copy operations, move constructor and move assignment that transfer and null the source, get/release/reset, operator* and ->.
2. *Why is shared_ptr slower than unique_ptr?* — It has a separately allocated control block (unless make_shared) and atomic reference-count updates on every copy and destruction.
3. *How would you implement a thread-safe queue?* — A deque protected by a mutex with a condition variable for 'not empty'; pop waits in a predicate loop; bounded versions add a 'not full' condition.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Compiler, kernel and runtime roles almost always include a C++ deep dive. Questions repeat across companies; this page groups them by topic and points to the page that answers each in depth.

## Mental model
Answer every C++ question in three beats: **definition → tiny example → pitfall or cost.** Then stop and let them probe.

## Core concepts
**Object lifetime, RAII and ownership** ([03](../06-cpp/03-classes-and-raii.md), [05](../06-cpp/05-smart-pointers-and-ownership.md))
- Rule of 0/3/5? When do you write a destructor?
- Implement `unique_ptr` (move-only, deleter) and a simple `shared_ptr` (control block, atomic count).
- What happens if a constructor throws?

**Move semantics** ([04](../06-cpp/04-value-categories-and-move.md))
- lvalue vs xvalue vs prvalue; what `std::move` actually does (a cast).
- Why mark move constructors `noexcept`? (vector reallocation uses move only if it can't throw.)
- Guaranteed copy elision (C++17).

**Object model and ABI** ([06](../06-cpp/06-object-model-and-abi.md))
- How virtual dispatch works (vptr, vtable); cost; object size with/without virtuals.
- Why virtual destructors; object slicing; multiple inheritance layout.

**Templates** ([08](../06-cpp/08-templates-and-generic-code.md), [09](../06-cpp/09-compile-time-programming.md))
- SFINAE vs concepts; CRTP; variadic templates and fold expressions; `if constexpr`.

**Concurrency** ([10](../06-cpp/10-memory-model-and-atomics.md), [11](../06-cpp/11-concurrency-library.md))
- Thread-safe queue with mutex and condition variable.
- acquire/release vs seq_cst; what a data race is; false sharing.

**STL** ([12](../06-cpp/12-stl-internals.md))
- vector growth and iterator invalidation; `unordered_map` internals; `map` as red-black tree; `emplace_back` vs `push_back`.

**UB and performance** ([14](../06-cpp/14-undefined-behaviour-and-performance.md))
- Find the bug: signed overflow in a loop, strict aliasing via casts, dangling `string_view`, uninitialised reads.
- Why UB lets the compiler optimise; `-fsanitize=address,undefined`.

**Live-coding favourites:** vector, `unique_ptr`, LRU cache, thread-safe queue / thread pool, ring buffer, string split, small matrix class with operator overloading, memory pool allocator.

## In my work
Expect probes that connect C++ to the job: "How would you write a kernel-launch API that's type-safe over dtypes?" (templates, concepts, tag dispatch), "How does MLIR avoid RTTI?" (LLVM-style `isa`/`dyn_cast` with `classof`), "Why are MLIR types compared by pointer?" (uniquing in a context).

## Across the industry
| Company type | C++ emphasis |
|---|---|
| Compilers (LLVM/MLIR teams) | templates, LLVM idioms, performance of data structures |
| GPU/NPU runtime | concurrency, memory ordering, ABI, RAII for device resources |
| HFT / low latency | cache, allocation, UB, assembly |
| Big tech generalist | STL, RAII, smart pointers, design |

## Gotchas
- Don't recite the standard; give the mental model and one example.
- Say "I'd check cppreference" for edge details rather than guessing.
- In live coding, compile in your head: const-correctness, `noexcept`, includes.

## Recall
- Q:: What is the rule of zero? ;; A:: Let RAII members manage resources and declare no special members.
- Q:: Why prefer make_shared? ;; A:: One allocation for object and control block, and exception safety.
- Q:: What does virtual destructor prevent? ;; A:: UB when deleting a derived object through a base pointer.
- Q:: Difference between emplace_back and push_back? ;; A:: emplace_back constructs in place from arguments.
- Q:: What does std::weak_ptr solve? ;; A:: Reference cycles with shared_ptr.

## You can now…
- [ ] Answer each topic's core question in definition → example → pitfall form
- [ ] Write unique_ptr, vector and a thread-safe queue from memory
- [ ] Link a C++ question to NPU compiler or runtime work

## References
- cppreference.com
- Scott Meyers, *Effective Modern C++*
- LLVM Coding Standards and Programmer's Manual

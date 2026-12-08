---
title: "C++ question bank"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# C++ question bank

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** questions linked to section 06 pages

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Expect a C++ deep dive: move semantics, RAII and lifetime, the memory model, UB, templates, the object model, STL internals.
- Answer with a definition, a tiny example and a pitfall; the topic pages have the details.
- Common prompts: implement a smart pointer, a thread-safe queue, a vector, an LRU cache; explain vtables; find the bug in a snippet.
- Be ready to discuss performance: copies, allocations, cache-friendliness, inlining.
- Know which standard added what ([06/16](../06-cpp/16-standards-cpp11-to-cpp26.md)).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Implement a minimal unique_ptr: what must it have?* — Owning raw pointer, destructor that deletes, deleted copy operations, move constructor and move assignment that transfer and null the source, get/release/reset, operator* and ->.
2. *Why is shared_ptr slower than unique_ptr?* — It has a separately allocated control block (unless make_shared) and atomic reference-count updates on every copy and destruction.
3. *How would you implement a thread-safe queue?* — A deque protected by a mutex with a condition variable for 'not empty'; pop waits in a predicate loop; bounded versions add a 'not full' condition.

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
- Q:: What is the rule of zero? ;; A:: Let RAII members manage resources and declare no special members.
- Q:: Why prefer make_shared? ;; A:: One allocation for object and control block, and exception safety.
- Q:: What does virtual destructor prevent? ;; A:: UB when deleting a derived object through a base pointer.
- Q:: Difference between emplace_back and push_back? ;; A:: emplace_back constructs in place from arguments.
- Q:: What does std::weak_ptr solve? ;; A:: Reference cycles with shared_ptr.

## You can now…
- [ ] TODO

## References
TODO

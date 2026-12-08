---
title: "STL internals"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# STL internals

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** vector growth, unordered_map buckets, iterator invalidation, SSO, allocators, PMR

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `vector` grows geometrically (×1.5 or ×2), so push_back is **amortised O(1)**; growth moves elements (if noexcept) and **invalidates** iterators and pointers.
- `unordered_map` is a hash table with buckets (usually chained); rehashing invalidates iterators; poor hashes cause collisions.
- `map`/`set` are red-black trees: ordered, O(log n), stable iterators.
- `std::string` uses **small string optimisation** (short strings live inside the object, no allocation).
- Allocators control memory; **PMR** (`std::pmr`) lets containers use a runtime memory resource such as an arena.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *When are vector iterators invalidated?* — On reallocation (all of them), and on insert/erase at or after the position.
2. *unordered_map vs map?* — Hash table, O(1) average, unordered, can rehash; vs red-black tree, O(log n), ordered, stable iterators.
3. *Why reserve() a vector?* — Avoids repeated reallocations and copies, and keeps pointers stable while you add up to the reserved size.

</details>
<!-- p0:end -->

---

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
- Q:: Amortised cost of vector::push_back? ;; A:: O(1).
- Q:: What is SSO? ;; A:: Small string optimisation: short strings stored inside the string object.
- Q:: What is a load factor? ;; A:: Elements ÷ buckets in a hash table.
- Q:: Data structure behind std::map? ;; A:: A red-black tree.
- Q:: What does PMR provide? ;; A:: Polymorphic memory resources so containers can use custom allocators at runtime.

## You can now…
- [ ] TODO

## References
TODO

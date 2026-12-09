---
title: "STL internals"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# STL internals

> **Prereqs:** [value categories and move](04-value-categories-and-move.md), [caches](../02-computer-architecture/05-caches.md), [hashing](../07-dsa/05-hashing.md) · **Home of:** how standard containers work · **Used by:** coding rounds, [systems coding bank](../18-interview/04-systems-coding-bank.md)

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

Using the standard library well means knowing its costs: when containers allocate, when iterators and pointers become invalid, how hash tables behave under load, and which container fits the access pattern. These details come up constantly in C++ interviews ("implement a vector", "why did my iterator crash?") and in performance work, where the wrong container can cost more than any algorithmic tweak.

## Mental model

Containers are different kinds of storage. A vector is a row of lockers that's replaced by a bigger row when full (everyone's locker number changes). A linked list is lockers scattered around the building with notes pointing to the next one. A hash map is a set of pigeonholes chosen by a formula. A tree map is a sorted filing cabinet.

```
 vector:  [size | capacity | data*] → heap: [e0 e1 e2 e3 _ _ _ _]   contiguous, cache-friendly
 grow:    allocate 2x (or 1.5x), move elements (if noexcept), free old → iterators invalidated
 unordered_map: buckets[] → chains of nodes (key, value)          load factor = size / buckets
 map:     red-black tree of nodes, ordered, O(log n), stable iterators
```

**Where the analogy breaks:** implementations differ (growth factors, small-buffer sizes, hash table layouts) between libstdc++, libc++ and MSVC.

## Core concepts

### 1. `std::vector`
Contiguous, amortised O(1) `push_back` via geometric growth (libstdc++ ×2, MSVC ×1.5). Reallocation invalidates all iterators, pointers and references; `insert`/`erase` invalidate from the position onward. `reserve` avoids reallocations; `shrink_to_fit` is a non-binding request. Elements move on growth only if their move constructor is `noexcept` (otherwise copy).

### 2. `std::deque`, `std::list`
deque: blocks of elements with a map of pointers; O(1) at both ends, not contiguous. list: doubly linked nodes; stable iterators, O(1) splice, poor cache behaviour.

### 3. `std::unordered_map`
Usually separate chaining (node-based); rehash when load factor exceeds `max_load_factor` (default 1.0), invalidating iterators. Node-based design keeps references stable across rehash but costs allocations and pointer chasing. Open-addressing tables (Abseil `flat_hash_map`, Boost `unordered_flat_map`) are often much faster.

### 4. `std::map` / `std::set`
Red-black trees: ordered iteration, O(log n) operations, stable iterators; node allocation per element. `std::flat_map` (C++23) uses sorted vectors: faster lookups and iteration, slower inserts.

### 5. `std::string` and small-string optimisation
Short strings (≈15 chars in libstdc++, 22 in libc++) live inside the object without heap allocation. Moving a short string copies its bytes.

### 6. Allocators and PMR
Containers take an allocator; `std::pmr` lets you choose a memory resource at runtime (monotonic arena, pool) without changing the container type: useful for per-frame or per-request allocation in latency-sensitive code.

### Running example
Storing tile descriptors for a GEMM schedule: `std::vector<TileDesc>` with `reserve(num_tiles)` gives one allocation and contiguous iteration; keeping pointers into it is safe only while no reallocation happens. A lookup of tile ID → descriptor with `std::unordered_map` costs a hash and pointer chase per lookup; since IDs are dense integers, a vector indexed by ID is faster.

### 🔬 P2: Implementation details
libstdc++ vs libc++ layouts, `std::function` small-buffer sizes, iterator debugging modes, heterogeneous lookup (`is_transparent`), and node handles (`extract`/`insert`) for moving map nodes without reallocation.

## In my work

Prompts:
- Which containers suit host-side runtime structures (buffer pools, kernel caches, command lists), and why?
- When would you use a PMR arena in a compiler pass or runtime?

## Across the industry

| Need | Standard | Faster alternatives |
|---|---|---|
| Hash map | unordered_map | absl::flat_hash_map, boost::unordered_flat_map |
| Small vector | vector | llvm::SmallVector, absl::InlinedVector |
| Sorted map, read-heavy | map | std::flat_map, sorted vector |
| String building | string | fmt / std::format |

## Gotchas

- **Holding pointers into a vector across push_back.**
- **Erasing while iterating** without using the returned iterator.
- **`operator[]` on a map inserting a default value** by accident.
- **unordered_map with a poor hash** (e.g. identity on clustered keys).

## Recall
- Q:: Amortised cost of vector::push_back? ;; A:: O(1).
- Q:: What is SSO? ;; A:: Small string optimisation: short strings stored inside the string object.
- Q:: What is a load factor? ;; A:: Elements ÷ buckets in a hash table.
- Q:: Data structure behind std::map? ;; A:: A red-black tree.
- Q:: What does PMR provide? ;; A:: Polymorphic memory resources so containers can use custom allocators at runtime.

## You can now…
- [ ] Explain vector growth, amortised cost and iterator invalidation rules.
- [ ] Compare unordered_map, map, flat_map and open-addressing tables.
- [ ] Explain SSO and when strings allocate.
- [ ] Choose a container for a given access pattern and justify it.

## References
- N. Josuttis, *The C++ Standard Library* (2nd ed.).
- cppreference.com: container iterator invalidation tables.
- Abseil: Swiss Tables design notes; LLVM Programmer's Manual: picking the right data structure.

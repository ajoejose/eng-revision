---
title: "Hashing"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Hashing

> **Prereqs:** [complexity](01-complexity.md), [arrays, strings, two pointers](04-arrays-strings-two-pointers.md) · **Home of:** hash maps and sets · **Used by:** [patterns and top problems](15-patterns-and-top-problems.md), [system data structures](14-system-data-structures.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Hash maps and sets give O(1) average lookup, insert and delete.
- Use them for counting frequencies, finding complements (two-sum), deduplication and grouping (anagrams by sorted key).
- Collisions are handled by chaining or open addressing; keep the load factor bounded by resizing.
- Custom keys need a hash function and equality; combine field hashes carefully.
- Worst case is O(n) with bad hashes or adversarial input.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Two-sum in O(n)?* — Iterate; for each x check whether target − x is in a hash map of seen values to indices; otherwise insert x.
2. *Group anagrams?* — Hash map from a canonical key (sorted string or 26-letter count tuple) to the list of words.
3. *Longest consecutive sequence in O(n)?* — Put numbers in a set; for each x with x − 1 absent, count up x, x+1, …

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Turning an O(n) search into O(1) average lookup is the single most common interview speed-up. Most "can you do better than O(n²)?" questions are answered by a hash map.

## Mental model
An array of buckets; `hash(key) % buckets` picks one. Collisions are fine as long as buckets stay short, which resizing guarantees.
```
key → hash → index → bucket: [k1,v1] → [k7,v7]     (chaining)
                     or probe next slots            (open addressing)
```

## Core concepts
- **Chaining** (`std::unordered_map`): each bucket is a linked list; node-based, stable references, poor cache locality.
- **Open addressing** (Abseil `flat_hash_map`, Python `dict`): keys stored in the array; linear or quadratic probing; cache-friendly, faster in practice.
- **Load factor** = elements / buckets; resize (rehash all) above a threshold (1.0 for `unordered_map` by default, ~0.875 for Swiss tables). Amortised O(1) insert.
- **Custom keys**: need hash and equality. In C++:
```cpp
struct PairHash { size_t operator()(const std::pair<int,int>& p) const {
  return std::hash<long long>{}(((long long)p.first << 32) ^ (unsigned)p.second); } };
std::unordered_map<std::pair<int,int>, int, PairHash> m;
```
- **Patterns**: frequency count (`Counter`), complement lookup (two-sum), canonical key grouping (anagrams), seen-set (cycle/duplicate detection), prefix-sum + map (subarray sum = k in O(n)).

**Subarray sum equals k:** keep `count[prefix]`; at each prefix p, add `count[p - k]`, then `count[p] += 1` (start with `count[0] = 1`).

## In my work
Compilers hash everywhere: MLIR uniques types and attributes in hash tables (so equality is pointer comparison), CSE hashes operations, and kernel caches key compiled binaries by a hash of shapes, dtypes and options. A bad hash or a missing field in the key gives wrong cache hits, which look like miscompiles.

## Across the industry
| Implementation | Strategy | Note |
|---|---|---|
| `std::unordered_map` | chaining | stable pointers, slower |
| Abseil / Folly F14 | open addressing, SIMD probing | fastest general-purpose |
| `llvm::DenseMap` | open addressing, quadratic probing | needs empty and tombstone keys |
| Python `dict` | open addressing, insertion-ordered | |

## Gotchas
- Iteration order of unordered containers is unspecified; never depend on it in output or tests.
- Rehashing invalidates iterators (and, for open addressing, references).
- Adversarial keys can force O(n) per op; some languages randomise hash seeds.
- In interviews, state the average vs worst case explicitly.

## Recall
- Q:: Average hash map lookup? ;; A:: O(1).
- Q:: Chaining vs open addressing? ;; A:: Chaining stores colliding keys in lists per bucket; open addressing probes for another slot in the array.
- Q:: What triggers a rehash? ;; A:: The load factor exceeding a threshold.
- Q:: Hashable key for a pair in C++? ;; A:: Write a hash functor combining both hashes (or use a map keyed by a struct with a custom hash).
- Q:: Worst-case hash lookup? ;; A:: O(n).

## You can now…
- [ ] Solve two-sum, group anagrams, longest consecutive and subarray-sum-k in O(n)
- [ ] Explain chaining vs open addressing and load factor
- [ ] Write a hash for a custom C++ key

## References
- CLRS chapter 11 (Hash tables)
- Abseil Swiss tables design notes
- LLVM Programmer's Manual: DenseMap

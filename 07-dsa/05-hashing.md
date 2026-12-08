---
title: "Hashing"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Hashing

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** hash maps and sets, collisions, load factor, frequency counting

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
- Q:: Average hash map lookup? ;; A:: O(1).
- Q:: Chaining vs open addressing? ;; A:: Chaining stores colliding keys in lists per bucket; open addressing probes for another slot in the array.
- Q:: What triggers a rehash? ;; A:: The load factor exceeding a threshold.
- Q:: Hashable key for a pair in C++? ;; A:: Write a hash functor combining both hashes (or use a map keyed by a struct with a custom hash).
- Q:: Worst-case hash lookup? ;; A:: O(n).

## You can now…
- [ ] TODO

## References
TODO

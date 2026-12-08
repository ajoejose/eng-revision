---
title: "Tries and union-find"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Tries and union-find

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** trie operations, DSU with path compression and union by rank

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **trie** stores strings by character paths: insert and lookup in O(length), prefix queries naturally.
- Uses: autocomplete, word search on boards, longest common prefix, XOR maximisation (bitwise trie).
- **Union-find (DSU)** tracks connected components: `find` with path compression, `union` by rank or size.
- With both optimisations, operations are nearly O(1) (inverse Ackermann).
- Uses: number of components, cycle detection in undirected graphs, Kruskal's MST, accounts merging.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Detect a cycle in an undirected graph with DSU?* — For each edge (u, v): if find(u) == find(v) there's a cycle; otherwise union them.
2. *Why a trie instead of a hash set for prefixes?* — Prefix queries and enumerating words with a prefix are direct walks in a trie; a hash set needs every prefix stored or a full scan.
3. *What do path compression and union by rank do?* — Compression points nodes directly at the root during find; union by rank attaches the shorter tree under the taller, keeping trees flat.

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
- Q:: Trie insert complexity? ;; A:: O(length of the word).
- Q:: DSU amortised complexity? ;; A:: O(α(n)), effectively constant.
- Q:: Kruskal's algorithm uses? ;; A:: Sorted edges plus union-find.
- Q:: Number of islands with DSU? ;; A:: Union adjacent land cells and count roots.
- Q:: Trie node children representation? ;; A:: Array of 26 pointers or a hash map.

## You can now…
- [ ] TODO

## References
TODO

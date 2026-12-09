---
title: "Tries and union-find"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Tries and union-find

> **Prereqs:** [trees and heaps](08-trees-and-heaps.md), [graphs](10-graphs.md) · **Home of:** tries and union-find · **Used by:** [patterns and top problems](15-patterns-and-top-problems.md)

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
Two specialised structures that turn hard-looking problems into easy ones: tries for anything about prefixes, union-find for "are these connected?" under merges. Both appear often in interviews and in real systems.

## Mental model
```
trie for {car, cat, do}:          union-find forest:
 root ─c─ a ─r*                    {1,2,5}: 1 ← 2, 1 ← 5      find(5) → 1
       │    └t*                    {3,4}:   3 ← 4             union(5,4): attach smaller root under larger
       └d─ o*      (* = end)
```

## Core concepts
**Trie**
```python
class Trie:
    def __init__(self): self.root = {}
    def insert(self, w):
        n = self.root
        for ch in w: n = n.setdefault(ch, {})
        n['$'] = True
    def starts_with(self, p):
        n = self.root
        for ch in p:
            if ch not in n: return False
            n = n[ch]
        return True
```
- O(L) insert/search; memory heavy (array of 26 per node or hash maps); compressed tries (radix trees) merge single-child chains.
- Uses: autocomplete, word search II (trie + DFS on the board, prune when no prefix), longest common prefix, **bitwise trie** for maximum XOR pair.

**Union-find (disjoint set union)**
```python
parent = list(range(n)); size = [1] * n
def find(x):
    while parent[x] != x:
        parent[x] = parent[parent[x]]    # path halving
        x = parent[x]
    return x
def union(a, b):
    a, b = find(a), find(b)
    if a == b: return False              # already connected (cycle if this was an edge)
    if size[a] < size[b]: a, b = b, a
    parent[b] = a; size[a] += size[b]
    return True
```
- With path compression + union by size/rank: O(α(n)) amortised (α ≤ 4 in practice).
- Uses: connected components, cycle detection in undirected graphs, **Kruskal's MST** (sort edges, union if different sets), accounts merge, redundant connection, percolation.
- Doesn't support splitting sets; for deletions, process offline in reverse.

## In my work
Union-find appears in compilers for equivalence classes: alias sets, merging buffers that must share memory (bufferization in-place analysis builds equivalence sets), and type inference unification. Radix trees index kernel caches and symbol tables.

## Across the industry
| Structure | Real use |
|---|---|
| Radix tree / trie | Linux page cache (xarray), IP routing tables, SGLang's RadixAttention prefix cache |
| Union-find | MLIR one-shot bufferization alias sets, image segmentation, Kruskal |

## Gotchas
- Forgetting `find` on both arguments before comparing roots.
- Trie end-of-word marker needed: "car" present doesn't mean "ca" is a word.
- Recursive `find` can hit recursion limits in Python; use the iterative version.

## Recall
- Q:: Trie insert complexity? ;; A:: O(length of the word).
- Q:: DSU amortised complexity? ;; A:: O(α(n)), effectively constant.
- Q:: Kruskal's algorithm uses? ;; A:: Sorted edges plus union-find.
- Q:: Number of islands with DSU? ;; A:: Union adjacent land cells and count roots.
- Q:: Trie node children representation? ;; A:: Array of 26 pointers or a hash map.

## You can now…
- [ ] Implement a trie with insert, search and prefix queries
- [ ] Implement union-find with path compression and union by size
- [ ] Use DSU for components, cycle detection and Kruskal

## References
- CLRS chapter 21 (Disjoint sets)
- Sedgewick and Wayne, *Algorithms*, section 5.2 (Tries)
- Zheng et al., SGLang (RadixAttention), 2024

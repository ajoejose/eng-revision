---
title: "Graphs"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Graphs

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** BFS, DFS, topological sort, Dijkstra, Bellman-Ford, MST, SCC

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Represent graphs with adjacency lists (sparse) or matrices (dense).
- **BFS**: shortest paths in unweighted graphs, levels. **DFS**: connectivity, cycles, topological order, components.
- **Topological sort** (Kahn's in-degree queue or DFS post-order) orders a DAG; a leftover node means a cycle.
- Shortest paths: **Dijkstra** (non-negative weights, O(E log V) with a heap), **Bellman-Ford** (negative weights, O(VE)), **Floyd-Warshall** (all pairs, O(V³)).
- MST: Kruskal (DSU) or Prim (heap). SCCs: Tarjan or Kosaraju.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Course schedule (can you finish all courses)?* — Topological sort with Kahn's algorithm; if processed count < n, there's a cycle.
2. *Why does Dijkstra fail with negative edges?* — It finalises a node when popped, assuming no later path can be shorter, which negative edges can violate.
3. *Shortest path in a grid with 0/1 weights?* — 0-1 BFS with a deque: push weight-0 edges to the front, weight-1 to the back.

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
- Q:: BFS vs DFS for shortest path in unweighted graphs? ;; A:: BFS.
- Q:: Dijkstra complexity with a binary heap? ;; A:: O((V + E) log V).
- Q:: How do you detect a cycle in a directed graph? ;; A:: DFS with three colours (a back edge to a gray node) or Kahn's leftover nodes.
- Q:: What is an SCC? ;; A:: A maximal set of nodes all reachable from each other.
- Q:: When use Floyd-Warshall? ;; A:: All-pairs shortest paths on small graphs.

## You can now…
- [ ] TODO

## References
TODO

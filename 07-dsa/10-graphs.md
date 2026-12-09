---
title: "Graphs"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Graphs

> **Prereqs:** [stacks and queues](07-stacks-and-queues.md), [trees and heaps](08-trees-and-heaps.md), [union-find](09-tries-and-union-find.md) · **Home of:** graph algorithms for interviews · **Used by:** [compiler graph algorithms](../13-compilers/06-graph-algorithms-for-compilers.md)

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

Many problems are graphs in disguise: grids, dependencies, networks, state spaces. A handful of algorithms (BFS, DFS, topological sort, Dijkstra, union-find, MST) solve most interview graph problems, and the same algorithms run inside compilers and schedulers.

## Mental model

BFS spreads like a ripple in a pond, reaching everything at distance 1, then 2, and so on. DFS is exploring a maze by always taking the next unexplored corridor and backtracking at dead ends. Dijkstra is a ripple where some corridors are longer, so you always expand the closest unvisited point next.

```
 topological sort (Kahn): in-degree counts, queue of 0-in-degree nodes
   A → B → D        queue: A, C
   C ↗              pop A → B in-degree 1→… ; pop C → B becomes 0 → push B; pop B → D …
 leftover nodes with in-degree > 0 → cycle
```

**Where the analogy breaks:** graphs can be implicit (states generated on the fly) and huge, so representation and visited-tracking matter.

## Core concepts

### 1. Representations
Adjacency lists (sparse, typical), adjacency matrices (dense, O(1) edge test), implicit graphs (grids: neighbours computed from coordinates).

### 2. BFS and DFS
BFS with a queue gives shortest paths in unweighted graphs and level orders; multi-source BFS starts from several nodes. DFS (recursive or with a stack) finds components, cycles, and post-order for topological sort. Track visited state; for directed cycle detection use three colours (unvisited, in progress, done).

### 3. Topological sort
Kahn's algorithm (queue of zero in-degree nodes) or DFS post-order reversed. Detects cycles (nodes left over). Used for build orders, course schedules and op scheduling.

### 4. Shortest paths
Dijkstra (non-negative weights, heap, O((V + E) log V)); Bellman-Ford (negative weights, detects negative cycles, O(VE)); 0-1 BFS with a deque; Floyd-Warshall (all pairs, O(V³)).

### 5. Connectivity and spanning trees
Union-find for dynamic connectivity and Kruskal's MST; Prim's MST with a heap; SCCs with Tarjan or Kosaraju; bipartite check by 2-colouring.

### Running example: scheduling GEMM tiles with dependencies
Each output tile depends on loads of A and B panels; a topological order of the dependency DAG gives a valid execution order, and the longest path (critical path) bounds the schedule length. The same Kahn's algorithm runs in kernel and compiler schedulers.
```cpp
std::vector<int> topoSort(int n, const std::vector<std::vector<int>>& adj) {
  std::vector<int> indeg(n), order; std::queue<int> q;
  for (auto& es : adj) for (int v : es) ++indeg[v];
  for (int i = 0; i < n; ++i) if (!indeg[i]) q.push(i);
  while (!q.empty()) { int u = q.front(); q.pop(); order.push_back(u);
    for (int v : adj[u]) if (--indeg[v] == 0) q.push(v); }
  return order.size() == (size_t)n ? order : std::vector<int>{};   // empty → cycle
}
```

### 🔬 P2: Harder graph topics
A* search, bidirectional BFS, max-flow / min-cut, bridges and articulation points, and Eulerian paths.

## In my work

Prompts:
- How is a dataflow graph of AIE kernels checked for deadlock-prone cycles?
- Which shortest-path or routing problem appears when routing streams across the AIE array?

## Across the industry

| Problem | Algorithm | Complexity |
|---|---|---|
| Unweighted shortest path | BFS | O(V + E) |
| Weighted, non-negative | Dijkstra | O((V + E) log V) |
| Order with dependencies | topological sort | O(V + E) |
| Dynamic connectivity | union-find | ~O(α(n)) per op |
| MST | Kruskal / Prim | O(E log E) |

## Gotchas

- **Marking visited on pop instead of push** in BFS (duplicates).
- **Dijkstra with negative edges.**
- **Recursion depth** in DFS on large graphs.

## Recall
- Q:: BFS vs DFS for shortest path in unweighted graphs? ;; A:: BFS.
- Q:: Dijkstra complexity with a binary heap? ;; A:: O((V + E) log V).
- Q:: How do you detect a cycle in a directed graph? ;; A:: DFS with three colours (a back edge to a gray node) or Kahn's leftover nodes.
- Q:: What is an SCC? ;; A:: A maximal set of nodes all reachable from each other.
- Q:: When use Floyd-Warshall? ;; A:: All-pairs shortest paths on small graphs.

## You can now…
- [ ] Choose BFS, DFS, Dijkstra, Bellman-Ford or union-find for a problem.
- [ ] Write topological sort and detect cycles.
- [ ] Model a grid or dependency problem as a graph.
- [ ] State the complexity of each core algorithm.

## References
- Cormen et al., *Introduction to Algorithms*, chapters 20–24.
- Sedgewick & Wayne, *Algorithms*, graphs chapter.
- cp-algorithms.com: graph section.

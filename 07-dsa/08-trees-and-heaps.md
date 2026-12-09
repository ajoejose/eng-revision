---
title: "Trees and heaps"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Trees and heaps

> **Prereqs:** [recursion and backtracking](03-recursion-and-backtracking.md), [stacks and queues](07-stacks-and-queues.md) · **Home of:** tree traversals, BSTs, heaps · **Used by:** [graphs](10-graphs.md), [patterns](15-patterns-and-top-problems.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Traversals: preorder, inorder (sorted order for a BST), postorder, level order (BFS).
- Most tree problems are recursion returning a value up (height, diameter, path sums, LCA).
- **BST**: left < node < right; O(h) operations, balanced trees keep h = O(log n).
- **Heaps** (priority queues): O(log n) push/pop, O(1) top; use for top-k, k-way merge, Dijkstra, running median (two heaps).
- Segment and Fenwick trees answer range queries with updates in O(log n) (P2).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Top-k largest of n elements?* — A min-heap of size k: push each element, pop when size exceeds k. O(n log k).
2. *Running median of a stream?* — A max-heap for the lower half and a min-heap for the upper half, kept balanced; the median comes from the tops.
3. *Lowest common ancestor in a binary tree?* — Recurse: if the node is p or q return it; if both subtrees return non-null, the node is the LCA; otherwise pass up the non-null one.

</details>
<!-- p0:end -->

---

## Why it exists

Trees model hierarchies (ASTs, scopes, dominator trees) and give O(log n) ordered operations; heaps give fast access to the smallest or largest item (schedulers, top-k, Dijkstra). Tree and heap problems are a large share of coding rounds, and most are solved by one recursive pattern or one priority queue.

## Mental model

A tree problem is a manager asking each team lead for a summary (height, sum, best path) and combining them; recursion returns information upward. A heap is a tournament bracket kept just sorted enough that the winner is always at the top.

```
 postorder "return info up":
        1          height(n) = 1 + max(height(left), height(right))
       / \         diameter  = max over nodes of height(left) + height(right)
      2   3
     / \
    4   5
 min-heap in an array: parent i, children 2i+1 and 2i+2; push = sift up, pop = sift down
```

**Where the analogy breaks:** some problems need information passed down as well as up (bounds for BST validation, path sums), so recursion carries parameters both ways.

## Core concepts

### 1. Traversals
Preorder (node, left, right), inorder (left, node, right: sorted for BSTs), postorder (left, right, node: combine children), level order (BFS with a queue). Iterative versions use an explicit stack.

### 2. The recursive template
Define what the function returns for a subtree, handle null, combine children's results; keep a global or reference for answers that span both children (diameter, max path sum).

### 3. Binary search trees
Left < node < right. Search, insert and delete in O(h); balanced trees (red-black, AVL) keep h = O(log n) (std::map). Validate with (min, max) bounds or increasing inorder.

### 4. Heaps and priority queues
Complete binary tree in an array; push and pop O(log n), top O(1), heapify O(n). Uses: top-k (min-heap of size k), k-way merge, scheduling, Dijkstra, running median (two heaps). C++: `std::priority_queue` (max-heap by default; use `std::greater` for min).

### 5. Lowest common ancestor
In a binary tree: recurse; if the node is p or q return it; if both sides return non-null, this node is the LCA. In a BST: walk down comparing values. Many queries: binary lifting.

### Running example
Top-k largest tile times from a profiling run:
```cpp
std::vector<double> topK(const std::vector<double>& t, int k) {
  std::priority_queue<double, std::vector<double>, std::greater<double>> h;  // min-heap
  for (double x : t) { h.push(x); if ((int)h.size() > k) h.pop(); }
  std::vector<double> out;
  while (!h.empty()) { out.push_back(h.top()); h.pop(); }
  return out;   // ascending; O(n log k)
}
```

### 🔬 P2: Range-query trees
Segment trees (range sum/min with updates, lazy propagation), Fenwick trees (prefix sums with updates), tries and interval trees.

## In my work

Prompts:
- Where do trees appear in compilers (ASTs, dominator trees, loop nests) and what traversal does each analysis use?
- Where would a heap appear in a runtime (scheduling work, event queues)?

## Across the industry

| Structure | C++ | Python |
|---|---|---|
| Balanced BST | std::map / std::set | sortedcontainers (third-party) |
| Heap | std::priority_queue | heapq (min-heap) |

## Gotchas

- **Validating a BST by comparing only with direct children.**
- **Max-heap vs min-heap defaults** (C++ max, Python min).
- **Recursion depth** on degenerate (list-like) trees.

## Recall
- Q:: Which traversal of a BST is sorted? ;; A:: Inorder.
- Q:: Validate a BST? ;; A:: Recurse with (min, max) bounds, or check inorder is strictly increasing.
- Q:: Heap push and pop complexity? ;; A:: O(log n).
- Q:: Diameter of a binary tree? ;; A:: Max over nodes of left height + right height, computed in one postorder pass.
- Q:: Level-order traversal uses? ;; A:: A queue.

## You can now…
- [ ] Write all four traversals, recursively and iteratively.
- [ ] Solve 'return info up' problems (height, diameter, path sums).
- [ ] Use heaps for top-k, k-way merge and running median.
- [ ] Find the LCA in a binary tree and a BST.

## References
- Cormen et al., *Introduction to Algorithms*, chapters 6, 12–13.
- Sedgewick & Wayne, *Algorithms* (4th ed.), priority queues and BSTs.
- NeetCode roadmap: trees, heaps.

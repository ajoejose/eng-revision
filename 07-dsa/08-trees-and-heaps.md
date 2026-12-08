---
title: "Trees and heaps"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Trees and heaps

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** traversals, BST, heaps, top-K, segment and Fenwick trees (P2)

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
- Q:: Which traversal of a BST is sorted? ;; A:: Inorder.
- Q:: Validate a BST? ;; A:: Recurse with (min, max) bounds, or check inorder is strictly increasing.
- Q:: Heap push and pop complexity? ;; A:: O(log n).
- Q:: Diameter of a binary tree? ;; A:: Max over nodes of left height + right height, computed in one postorder pass.
- Q:: Level-order traversal uses? ;; A:: A queue.

## You can now…
- [ ] TODO

## References
TODO

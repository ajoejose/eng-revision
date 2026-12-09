---
title: "Linked lists"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Linked lists

> **Prereqs:** [complexity](01-complexity.md) · **Home of:** linked-list techniques · **Used by:** [system data structures](14-system-data-structures.md) (LRU), [trees and heaps](08-trees-and-heaps.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Linked lists give O(1) insert/delete at a known node but O(n) access and poor cache locality.
- **Reverse** in place with three pointers (prev, cur, next).
- **Fast/slow pointers** find the middle, detect cycles (Floyd) and find the cycle start.
- A **dummy head** node simplifies edge cases when the head may change.
- Merging sorted lists is the core of merge sort on lists and of k-way merges (with a heap).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Detect a cycle and find its start?* — Floyd: slow moves 1, fast moves 2; if they meet there's a cycle. Reset one pointer to head and move both by 1; they meet at the cycle start.
2. *Reverse a linked list iteratively?* — prev = null; while cur: next = cur.next; cur.next = prev; prev = cur; cur = next; return prev.
3. *Merge k sorted lists efficiently?* — A min-heap of the current heads: O(N log k).

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Linked lists are rare in performance code but common in interviews because they test pointer manipulation without off-by-one safety nets. They're also inside real systems: LRU caches, free lists, the Linux kernel's `list_head`, intrusive lists in LLVM.

## Mental model
Draw boxes and arrows, and change one arrow at a time. Before you overwrite `node.next`, save it.
```
prev   cur    nxt
None ← 1      2 → 3 → None      reverse: nxt = cur.next; cur.next = prev; prev = cur; cur = nxt
```

## Core concepts
**Reverse:**
```python
prev, cur = None, head
while cur:
    cur.next, prev, cur = prev, cur, cur.next
return prev
```
- **Dummy head**: `d = Node(0, head)`; work from `d`; return `d.next`. Removes special cases.
- **Fast/slow**: slow moves 1, fast 2. Middle when fast ends. Cycle if they meet. **Cycle start**: after meeting, reset one pointer to head; move both by 1; they meet at the start.
- **n-th from end**: lead pointer n ahead, then move both.
- **Merge two sorted**: dummy + tail pointer; O(m + n). **Merge k sorted**: min-heap of heads, O(N log k).
- **Reorder / palindrome**: find middle, reverse second half, then merge or compare.
- **Doubly linked + hash map** = LRU cache with O(1) get/put.
- **Intrusive lists**: the node links live inside the object (Linux `list_head`, LLVM `ilist`), so no separate allocation.

## In my work
LLVM and MLIR store a block's operations in an intrusive doubly linked list: inserting, erasing or moving ops is O(1), which is why passes can rewrite IR in place cheaply. The price is that random access ("the 500th op") is O(n).

## Across the industry
| Structure | Where | Why |
|---|---|---|
| Intrusive list | Linux kernel, LLVM/MLIR | O(1) splice, no extra alloc |
| Free list | allocators | reuse freed blocks |
| Skip list | Redis sorted sets, LevelDB memtable | ordered, simple concurrency |
| Array instead | most hot loops | cache locality beats O(1) insert |

## Gotchas
- Losing the rest of the list by overwriting `next` before saving it.
- Null checks: `fast and fast.next` before `fast.next.next`.
- In C++, deleting nodes while iterating; and who owns the nodes.
- Recursion on a 10⁵-node list overflows the stack.

## Recall
- Q:: How do you find the middle of a list? ;; A:: Fast/slow pointers: when fast reaches the end, slow is at the middle.
- Q:: Why use a dummy head? ;; A:: Uniform handling when the head is removed or inserted.
- Q:: Remove the n-th node from the end in one pass? ;; A:: Advance a lead pointer n steps, then move both until the lead reaches the end.
- Q:: Why are linked lists slow in practice? ;; A:: Pointer chasing defeats caches and prefetching.
- Q:: Time to merge two sorted lists? ;; A:: O(m + n).

## You can now…
- [ ] Reverse a list iteratively and recursively
- [ ] Find the middle, detect a cycle and find its start
- [ ] Build an LRU cache with a doubly linked list and a hash map

## References
- Floyd's cycle detection (CLRS problem 10-*/Knuth vol. 2)
- LLVM Programmer's Manual: ilist
- Linux kernel include/linux/list.h

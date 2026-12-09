---
title: "Greedy and intervals"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Greedy and intervals

> **Prereqs:** [sorting and searching](02-sorting-and-searching.md), [trees and heaps](08-trees-and-heaps.md) · **Home of:** greedy algorithms and intervals · **Used by:** [patterns and top problems](15-patterns-and-top-problems.md), [dynamic programming](11-dynamic-programming.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Greedy makes the locally best choice; correct only when an **exchange argument** shows a greedy choice can't hurt.
- Interval patterns: sort by start to **merge**; sort by end to pick the **maximum non-overlapping** set; sweep starts and ends to count **overlaps** (meeting rooms).
- Other greedy classics: jump game, gas station, task scheduling, Huffman coding.
- If greedy fails on a counter-example, try DP.
- Heaps often support greedy choices (min end time, max profit).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Minimum meeting rooms?* — Sort starts and ends (or use a min-heap of end times); the maximum number of overlapping intervals is the answer.
2. *Maximum non-overlapping intervals?* — Sort by end time and take each interval that starts after the last chosen end.
3. *How do you prove a greedy algorithm?* — Exchange argument: any optimal solution can be transformed into the greedy one without getting worse.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Greedy algorithms are short and fast (usually a sort plus a scan), and interval problems are a favourite interview family. The hard part is knowing when greedy is correct.

## Mental model
Greedy is correct when you can prove: **some optimal solution starts with the greedy choice** (exchange argument), and the rest is the same problem on what's left.
```
intervals sorted by end:  [1,3] [2,5] [4,6] [6,8]
pick [1,3] (earliest end leaves the most room) → skip [2,5] → pick [4,6] → pick [6,8]
```

## Core concepts
| Problem | Sort by | Scan rule |
|---|---|---|
| Merge overlapping | start | if next.start ≤ cur.end: cur.end = max(cur.end, next.end) else emit |
| Max non-overlapping / min removals | end | take if start ≥ last end |
| Min arrows to burst balloons | end | new arrow when start > arrow position |
| Meeting rooms (min rooms) | start | min-heap of end times; or sweep +1/−1 events |
| Insert interval | (already sorted) | copy before, merge overlaps, copy after |

```python
def merge(iv):
    iv.sort()
    out = [iv[0]]
    for s, e in iv[1:]:
        if s <= out[-1][1]: out[-1][1] = max(out[-1][1], e)
        else: out.append([s, e])
    return out
```
- **Sweep line**: turn intervals into events (start +1, end −1), sort, track the running count; max = rooms needed.
- **Other greedy classics**: jump game (farthest reach), gas station (reset start when tank < 0), task scheduler (most frequent task drives idle slots), Huffman coding (merge two smallest), activity selection, fractional knapsack (0/1 knapsack needs DP).
- **Exchange argument**: take an optimal solution, swap its first choice for the greedy one, show it's no worse.

## In my work
Compilers use greedy algorithms where optimal is too expensive: **linear-scan register allocation** works on live intervals sorted by start, and buffer allocation for tensors (assigning offsets so tensors with overlapping lifetimes don't share memory) is an interval-packing problem usually solved greedily by size or start time.

## Across the industry
| Use | Greedy algorithm |
|---|---|
| JIT register allocation | linear scan over live intervals |
| ML memory planners (TFLite, PyTorch) | greedy by size / first fit on lifetimes |
| Schedulers | list scheduling by priority |
| Compression | Huffman |

## Gotchas
- Closed vs half-open intervals: does [1,2] overlap [2,3]? Decide from the problem.
- Sorting by start for max-non-overlapping gives wrong answers; sort by end.
- 0/1 knapsack and coin change with arbitrary coins are not greedy-solvable.

## Recall
- Q:: Merge intervals approach? ;; A:: Sort by start; extend the current interval while the next overlaps.
- Q:: Jump game greedy? ;; A:: Track the farthest reachable index while scanning.
- Q:: Interval scheduling sorts by? ;; A:: End time.
- Q:: Insert an interval complexity? ;; A:: O(n).
- Q:: What signals greedy may fail? ;; A:: A small counter-example where the local choice blocks a better global one.

## You can now…
- [ ] Solve merge, insert, non-overlapping and meeting-rooms problems
- [ ] Prove a greedy choice with an exchange argument
- [ ] Recognise when greedy fails and DP is needed

## References
- CLRS chapter 16 (Greedy algorithms)
- Poletto and Sarkar, Linear Scan Register Allocation (TOPLAS 1999)

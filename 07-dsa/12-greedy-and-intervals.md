---
title: "Greedy and intervals"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Greedy and intervals

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** exchange argument, interval scheduling, merging intervals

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
- Q:: Merge intervals approach? ;; A:: Sort by start; extend the current interval while the next overlaps.
- Q:: Jump game greedy? ;; A:: Track the farthest reachable index while scanning.
- Q:: Interval scheduling sorts by? ;; A:: End time.
- Q:: Insert an interval complexity? ;; A:: O(n).
- Q:: What signals greedy may fail? ;; A:: A small counter-example where the local choice blocks a better global one.

## You can now…
- [ ] TODO

## References
TODO

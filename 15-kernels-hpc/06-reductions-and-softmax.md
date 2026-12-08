---
title: "Reductions and softmax"
tier: core
crash: 72h
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Reductions and softmax

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** tree reductions, warp shuffles, online softmax

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Parallel reduction uses a **tree**: O(n) work, O(log n) steps. On GPUs: per-thread partial sums → **warp shuffles** (`__shfl_down_sync`) → shared memory across warps → one result per block.
- Softmax must be **numerically stable**: softmax(x)ᵢ = e^(xᵢ − m) / Σⱼ e^(xⱼ − m) with m = max(x), so exponentials never overflow.
- **Online softmax** finds the max and the sum in one pass: when the running max rises from m to m′, rescale the running sum by e^(m − m′).
- Softmax is **memory-bound**: the best kernel reads the input once and writes the output once, so fuse passes.
- Online softmax is the key idea that lets FlashAttention process keys and values in tiles.

**Must-know numbers and formulas**
- Online update: m′ = max(m, x); d′ = d · e^(m − m′) + e^(x − m′).
- Minimum traffic for softmax over N FP32 values: 8N bytes (read + write).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why subtract the max in softmax?* — e^x overflows for large x (FP32 above ~88). Subtracting the max makes every exponent ≤ 0 and gives the same result mathematically.
2. *Derive online softmax.* — Keep a running max m and sum d of e^(xᵢ − m). For a new x, set m′ = max(m, x); the old sum was relative to m, so rescale it: d′ = d · e^(m − m′) + e^(x − m′). At the end, outputs are e^(xᵢ − m)/d.
3. *How do you reduce within a warp without shared memory?* — Warp shuffles: each step adds the value from the lane `offset` away (offset = 16, 8, 4, 2, 1), so after 5 steps lane 0 holds the warp's sum.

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
- Q:: Work and depth of a tree reduction? ;; A:: O(n) work, O(log n) depth.
- Q:: Stable softmax formula? ;; A:: e^(xᵢ − max(x)) / Σⱼ e^(xⱼ − max(x)).
- Q:: Online softmax update for the running sum? ;; A:: d′ = d · e^(m − m′) + e^(x − m′), where m′ = max(m, x).
- Q:: Is softmax compute- or memory-bound? ;; A:: Memory-bound: few FLOPs per byte, so minimise passes over memory.
- Q:: Which CUDA intrinsic does a warp-level reduction use? ;; A:: __shfl_down_sync (or __shfl_xor_sync for a butterfly).
- Q:: Why fuse softmax with neighbouring ops? ;; A:: Each separate kernel reads and writes the whole tensor; fusing keeps data on-chip and removes those round trips.

## You can now…
- [ ] TODO

## References
TODO

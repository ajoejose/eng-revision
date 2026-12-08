---
title: "Attention and FlashAttention"
tier: core
crash: 72h
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Attention and FlashAttention

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** tiling with online softmax, FA2/FA3 ideas, FlashDecoding (split-KV), paged attention kernels

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Naive attention writes the **n × n score matrix** to HBM, then reads it back for softmax and for the product with V: memory traffic grows as n².
- **FlashAttention** tiles Q into blocks and loops over K/V blocks in on-chip memory, using **online softmax** to rescale a running output, so scores never leave the chip. Same FLOPs, far fewer bytes: it's IO-aware.
- Extra memory is O(n) instead of O(n²); the backward pass recomputes scores instead of storing them.
- **FA2** parallelises across the sequence and trims non-matmul work; **FA3** targets Hopper with asynchrony (warp specialisation, TMA) and FP8.
- For decode (one query token), **FlashDecoding** splits the KV sequence across blocks and combines partial results; **paged attention** reads KV through a block table.

**Must-know numbers and formulas**
- Score matrix size = n² × bytes per element per head (n = 8192, FP16: 128 MB per head).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is FlashAttention faster if it does the same FLOPs?* — Naive attention is memory-bound on reading and writing the n×n scores. FlashAttention keeps tiles of scores on-chip and never writes them to HBM, cutting traffic so the kernel becomes compute-bound.
2. *How does the online softmax update the output?* — For each K/V block: compute scores, new row max m′, rescale the existing output and sum by e^(m − m′), add the new block's e^(s − m′)V and sum. Divide by the final sum at the end.
3. *Why does decode need FlashDecoding?* — With one query per sequence and small batch, a FlashAttention kernel has too few blocks to fill the GPU. Splitting the KV length across blocks adds parallelism; a final step merges partial maxes and sums.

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
- Q:: What does naive attention write to HBM that FlashAttention doesn't? ;; A:: The full n×n attention score (and probability) matrix.
- Q:: Extra memory of FlashAttention vs naive? ;; A:: O(n) (running max and sum per row) instead of O(n²).
- Q:: What does the FlashAttention backward pass do about the scores? ;; A:: Recomputes them block by block from Q and K instead of storing them.
- Q:: What hardware features does FA3 exploit? ;; A:: Hopper's TMA, warp specialisation with producer and consumer warps, wgmma, and FP8.
- Q:: What does paged attention change in the kernel? ;; A:: K and V are read from non-contiguous fixed-size blocks via a block table instead of one contiguous tensor.
- Q:: Is attention at long context compute- or memory-bound with FlashAttention? ;; A:: Prefill becomes compute-bound; decode attention stays memory-bound because it reads the whole KV cache for one query.

## You can now…
- [ ] TODO

## References
TODO

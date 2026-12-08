---
title: "Attention and FlashAttention"
tier: core
crash: 72h
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Attention and FlashAttention

> **Prereqs:** [transformers](../10-dl-fundamentals/04-transformers.md), [reductions and online softmax](06-reductions-and-softmax.md), [data movement](04-data-movement.md) · **Home of:** IO-aware attention kernels · **Used by:** [LLM inference](../10-dl-fundamentals/09-llm-inference.md), [LLM serving](../10-dl-fundamentals/10-llm-serving-systems.md)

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

Attention computes an n × n score matrix for a sequence of n tokens. Naively it is written to HBM, read back for softmax, written again, and read again to multiply by V. At long context that traffic dominates: for n = 8192 in FP16, the scores are 128 MB per head per layer. The math is fine; the memory traffic is the problem. FlashAttention reorganises the computation so the score matrix never leaves on-chip memory.

## Mental model

Grading a huge pile of exams against a rubric. The naive way photocopies every intermediate mark sheet to a filing cabinet across the building and fetches it back for each step. FlashAttention grades one bundle at a time at your desk, keeps a running tally, and when a new bundle changes the scale (a new maximum), adjusts the tally instead of re-fetching old sheets.

```
 For one block of queries Q_i (kept on-chip):
   O_i = 0, m_i = −∞, l_i = 0
   for each block (K_j, V_j):            ← streamed from HBM
       S = Q_i K_jᵀ / √d                  ← on-chip only
       m_new = max(m_i, rowmax(S))
       P = exp(S − m_new)
       l_i = l_i·exp(m_i − m_new) + rowsum(P)
       O_i = O_i·exp(m_i − m_new) + P V_j
       m_i = m_new
   O_i = O_i / l_i                        ← one write to HBM
```

**Where the analogy breaks:** on a GPU, many "desks" (thread blocks) grade different query blocks in parallel, and the sizes of the bundles are chosen to fit shared memory and registers exactly.

## Core concepts

### 1. Why naive attention is memory-bound
Scores S = QKᵀ (n×n), P = softmax(S), O = PV. Each of S and P is written and read through HBM. FLOPs are about 4·n²·d per head, but the n² intermediate traffic makes the kernel bandwidth-bound for typical head dimensions (64–128).

### 2. The FlashAttention algorithm
Tile Q into blocks that stay on-chip; loop over K/V blocks; compute partial scores, update running max and sum with the [online softmax](06-reductions-and-softmax.md) rule, rescale the running output, accumulate P·V. Only Q, K, V are read and O is written: memory traffic becomes O(n·d) per head instead of O(n²), and extra memory is O(n) (the running max and sum).

### 3. Backward pass
Instead of storing P (n²), the backward pass recomputes S and P block by block from Q, K and the saved row statistics. Recomputation costs FLOPs but saves far more memory traffic.

### 4. FA2 and FA3
- **FlashAttention-2:** parallelises over the sequence dimension as well as batch and heads, reduces non-matmul FLOPs, and splits work between warps better.
- **FlashAttention-3 (Hopper):** warp-specialised producers (TMA loads) and consumers (wgmma), overlapping softmax with matmuls, and FP8 support.

### 5. Decode: FlashDecoding and paged attention
In decode there is one query per sequence, so a FlashAttention kernel over query blocks has too little parallelism. **FlashDecoding** splits the KV sequence across thread blocks, each producing a partial (max, sum, output), merged in a final step. **Paged attention** reads K and V through a block table from non-contiguous fixed-size pages. Decode attention stays memory-bound: it must read the whole KV cache for each token.

### Running example
Llama-3-70B-style layer, n = 8192, d = 128, 64 query heads, FP16. Naive score matrices: 64 × 8192² × 2 B ≈ 8.6 GB written and read per layer. FlashAttention reads Q, K, V and writes O: a few hundred MB. Same FLOPs, an order of magnitude less traffic.

### 🔬 P2: Further variants
- **Causal masking:** skip K blocks entirely above the diagonal (about half the work).
- **GQA/MQA:** share K/V blocks across query heads in the same kernel to cut loads.
- **MLA** (DeepSeek): attention over a compressed latent KV; special kernels (FlashMLA).
- **Ring attention / context parallelism:** pass K/V blocks between devices for very long sequences.

## In my work

On a spatial array the same algorithm maps naturally: query blocks stay in tile memory, K/V blocks stream through memory tiles, and the running statistics live in accumulators. Prompts:
- Which parts of the inner loop (QKᵀ, exp, rescale, PV) map to the matrix unit and which to the vector unit on AIE-ML, and which is the bottleneck?
- How would you lay out K/V blocks in a memory tile to broadcast them to several compute tiles?

## Across the industry

| | FlashAttention (CUDA) | Triton FA | cuDNN / CK | TPU (XLA/Pallas) | NPUs |
|---|---|---|---|---|---|
| Implementation | hand-written CUDA/CUTLASS | Triton kernel (tutorial and libraries) | vendor fused attention | compiler fusion or Pallas kernels | vendor kernels or compiler mapping |
| Key hardware feature | tensor cores, TMA (FA3) | tensor cores via tl.dot | tensor/matrix cores | MXU + VMEM | matrix units + scratchpads |

## Gotchas

- **Forgetting to rescale O** when the running max changes gives silently wrong results.
- **Mask handling at block edges** (causal, padding, variable lengths) is the usual bug source.
- **FP16 overflow in S** for large values without the max subtraction.
- **Assuming FlashAttention helps decode the same way**: decode needs split-KV.

## Recall
- Q:: What does naive attention write to HBM that FlashAttention doesn't? ;; A:: The full n×n attention score (and probability) matrix.
- Q:: Extra memory of FlashAttention vs naive? ;; A:: O(n) (running max and sum per row) instead of O(n²).
- Q:: What does the FlashAttention backward pass do about the scores? ;; A:: Recomputes them block by block from Q and K instead of storing them.
- Q:: What hardware features does FA3 exploit? ;; A:: Hopper's TMA, warp specialisation with producer and consumer warps, wgmma, and FP8.
- Q:: What does paged attention change in the kernel? ;; A:: K and V are read from non-contiguous fixed-size blocks via a block table instead of one contiguous tensor.
- Q:: Is attention at long context compute- or memory-bound with FlashAttention? ;; A:: Prefill becomes compute-bound; decode attention stays memory-bound because it reads the whole KV cache for one query.

## You can now…
- [ ] Explain why naive attention is memory-bound and quantify the score-matrix traffic.
- [ ] Write FlashAttention's inner loop with the online-softmax rescale.
- [ ] Explain the backward pass recomputation and what FA2 and FA3 changed.
- [ ] Explain FlashDecoding and paged attention for decode.

## References
- T. Dao et al., *FlashAttention: Fast and Memory-Efficient Exact Attention with IO-Awareness*, NeurIPS 2022.
- T. Dao, *FlashAttention-2*, 2023; J. Shah et al., *FlashAttention-3*, 2024.
- W. Kwon et al., *Efficient Memory Management for LLM Serving with PagedAttention* (vLLM), SOSP 2023.

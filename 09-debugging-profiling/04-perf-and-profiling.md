---
title: "perf and profiling"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# perf and profiling

> **Prereqs:** [roofline](../02-computer-architecture/10-performance-models.md), [caches](../02-computer-architecture/05-caches.md), [optimisation method](../15-kernels-hpc/01-optimization-method.md) · **Home of:** CPU profiling with perf · **Used by:** [slow kernel runbook](../16-production-engineering/07-runbook-slow-kernel.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `perf stat` counts hardware events (cycles, instructions, cache misses, branch misses) for a whole run.
- `perf record -g` samples where time goes; `perf report` or **flame graphs** show hot call stacks.
- IPC (instructions per cycle) hints at the bottleneck: low IPC with many cache misses → memory-bound; high IPC → compute-bound.
- Top-down analysis (TMA, `perf stat --topdown`) splits cycles into front-end bound, bad speculation, back-end bound (memory/core) and retiring.
- Link counter data to the roofline: measured bytes and FLOPs give achieved arithmetic intensity.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you find a program's hot spots?* — perf record -g ./prog, then perf report or a flame graph to see the functions and call paths taking most samples.
2. *What does low IPC suggest?* — Stalls: often memory latency (check cache and TLB misses), branch mispredictions or dependency chains.
3. *Explain top-down analysis.* — It classifies pipeline slots as retiring (useful work), bad speculation, front-end bound or back-end bound (memory or core), pointing to the bottleneck category first.

</details>
<!-- p0:end -->

---

## Why it exists

Guessing where time goes is usually wrong. Profilers measure it: which functions are hot, which hardware events (cache misses, branch mispredictions, stalls) explain the cost. Linux `perf` is the standard CPU tool and the model for accelerator profilers.

## Mental model

A stethoscope (counting: `perf stat`) and a time-lapse camera (sampling: `perf record`). Counting tells you overall vital signs; sampling tells you where the program spends its time and how it got there.

```
 $ perf stat -e cycles,instructions,cache-misses,branch-misses ./gemm_bench
   IPC = instructions / cycles  → low IPC + many cache misses → memory-bound
 $ perf record -g ./gemm_bench && perf report        # hot functions and call stacks
 $ perf stat --topdown ./gemm_bench                  # front-end / bad spec / back-end / retiring
```

**Where the analogy breaks:** sampling is statistical: short functions may be missed and inlined code is attributed to callers.

## Core concepts

### 1. Counting with perf stat
Hardware counters for cycles, instructions (IPC), cache references and misses at each level, branch misses, TLB misses. Compare runs before and after a change.

### 2. Sampling with perf record
Interrupts the program periodically (or every N events), records the instruction pointer and optionally the call stack (`-g`, needs frame pointers or DWARF/LBR unwinding). `perf report` and `perf annotate` show hot functions and instructions.

### 3. Flame graphs
Visualise sampled stacks: width = time. Quickly shows which call paths dominate.

### 4. Top-down microarchitecture analysis
Classifies pipeline slots: retiring (useful work), bad speculation, front-end bound, back-end bound (memory or core). Start at the top category and drill down.

### 5. Linking to the roofline
Measured FLOPs (or instruction mix) and bytes (from memory controller or cache counters) give achieved arithmetic intensity and throughput; place the kernel on the roofline.

### Running example
On the lab GEMM at N = 1024: the naive version shows a very high L1/LLC miss rate and low IPC (memory-bound by conflict misses); the tiled version shows far fewer misses and much higher IPC. `perf annotate` on the tiled version should show the hot loop dominated by vector FMAs.

### 🔬 P2: Advanced profiling
LBR and PEBS for precise sampling, `perf c2c` for false sharing, uncore memory bandwidth counters, eBPF-based profilers, and VTune / AMD uProf for deeper analysis.

## In my work

Prompts:
- What are the AIE equivalents of perf counters and sampling (event traces, performance counters per tile)?
- How would you profile host-side overhead of submitting many small NPU jobs?

## Across the industry

| Target | Tools |
|---|---|
| CPU (Linux) | perf, VTune, AMD uProf, flame graphs |
| NVIDIA GPU | Nsight Systems, Nsight Compute |
| AMD GPU | rocprof, Omniperf, Omnitrace |
| AIE / XDNA | event trace, performance counters, runtime traces |

## Gotchas

- **Profiling debug builds.**
- **Missing call stacks** without frame pointers.
- **Too-short runs** for meaningful sampling.
- **Optimising a hot function that's already at the roof.**

## Recall
- Q:: Count cache misses for a run? ;; A:: perf stat -e cache-misses,cache-references ./prog.
- Q:: What is a flame graph? ;; A:: A visualisation of sampled call stacks where width shows time spent.
- Q:: Why build with frame pointers for perf? ;; A:: Reliable stack unwinding for call graphs.
- Q:: What is IPC? ;; A:: Instructions retired per cycle.
- Q:: Top-down level-1 categories? ;; A:: Retiring, bad speculation, front-end bound, back-end bound.

## You can now…
- [ ] Use perf stat to count events and compute IPC.
- [ ] Use perf record/report and flame graphs to find hot paths.
- [ ] Apply top-down analysis.
- [ ] Connect counter data to the roofline.

## References
- B. Gregg, *Systems Performance* (2nd ed.) and brendangregg.com perf examples.
- A. Yasin, *A Top-Down Method for Performance Analysis and Counters Architecture*, ISPASS 2014.
- perf wiki (perf.wiki.kernel.org).

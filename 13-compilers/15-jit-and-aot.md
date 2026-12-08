---
title: "JIT and AOT compilation"
tier: brief
crash: none
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# JIT and AOT compilation

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** trade-offs, ORC JIT, when ML compilers JIT

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **AOT** (ahead-of-time) compiles before running: no runtime compile cost, but must handle all inputs generically.
- **JIT** compiles at runtime: can specialise on actual shapes, types and hardware, at the cost of compile latency and memory.
- LLVM's **ORC** JIT, PyTorch's `torch.compile`, JAX/XLA and Triton all compile at runtime and cache results.
- ML often uses JIT for dynamic shapes or flexibility and AOT for deployment (export, mobile, NPUs).
- Caching and recompilation policy (guards) decide JIT overhead.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *When choose JIT over AOT for ML?* — When shapes or code vary at runtime and specialisation pays off, such as research and training; AOT suits deployment where start-up time, binary size and predictability matter.
2. *What is a guard in torch.compile?* — A runtime check (e.g. on shapes or types) deciding whether cached compiled code is still valid or needs recompiling.
3. *Why do NPUs usually compile ahead of time?* — Mapping and scheduling for a spatial array is expensive, and devices want fast, predictable start-up.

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
- Q:: What does LLVM provide for JIT? ;; A:: ORC.
- Q:: Main cost of JIT? ;; A:: Compile time at runtime.
- Q:: Main benefit of JIT? ;; A:: Specialisation to actual inputs and hardware.
- Q:: Does Triton JIT-compile kernels? ;; A:: Yes, on first use for each configuration, with caching.
- Q:: What causes recompilation in torch.compile? ;; A:: A guard failing, e.g. new shapes or dtypes.

## You can now…
- [ ] TODO

## References
TODO

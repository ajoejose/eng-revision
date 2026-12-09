---
title: "Getting hardware access"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Getting hardware access

> **Prereqs:** [Linux shell](../01-foundations/10-linux-shell.md) · **Home of:** getting hardware for practice · **Used by:** [CUDA basics](../12-parallel-programming/03-cuda-basics.md), [AIE programming](../12-parallel-programming/07-aie-programming.md), [GEMM: naive to peak](../15-kernels-hpc/12-gemm-naive-to-peak.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- CUDA and Triton practice needs an NVIDIA GPU: **Google Colab** (free or paid tiers), cloud spot instances, or a consumer card.
- Pick architectures that match what you're learning: Ampere or newer for cp.async and BF16; Hopper for TMA and wgmma.
- AMD GPUs: ROCm on supported Instinct and Radeon cards, or cloud instances.
- AIE / XDNA: a **Ryzen AI** laptop runs the public mlir-aie flow; Versal boards (VCK190, VEK280) for embedded AIE; simulators where available.
- Keep costs down: stop instances when idle, use spot pricing, and develop on CPU first.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Cheapest way to practise CUDA?* — Colab or a cloud spot instance by the hour; a modest consumer GPU if you'll practise a lot.
2. *What do you need for Hopper-specific features?* — An H100 or newer, usually rented in the cloud.
3. *How can you try AIE programming without a Versal board?* — A Ryzen AI (XDNA) laptop with the public mlir-aie / IRON flow (check supported devices).

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Kernel skills are only real once you've measured on hardware. Job moves from NPUs to GPUs (or the reverse) need practice on the target architecture, and the cheapest route depends on what you're learning.

## Mental model
Match the hardware to the skill, start cheapest:
```
CPU (your laptop) → free GPU notebooks → hourly cloud GPUs (spot) → own card / board
learn concepts      CUDA/Triton basics     Hopper/Blackwell features   long projects
```

## Core concepts
- **CPU first**: GEMM tiling, vectorisation, profiling with perf: all on a laptop ([GEMM lab](../labs/gemm/README.md)).
- **NVIDIA GPUs**:
  - Free/cheap: Google Colab (T4 on the free tier; paid tiers add L4/A100 depending on availability), Kaggle notebooks.
  - Hourly cloud: GPU-focused clouds (Lambda, RunPod, Vast.ai and others) and hyperscalers' spot instances; prices change constantly, so compare per-hour rates at the time.
  - Architecture matters: Turing (T4) lacks BF16 tensor cores; **Ampere** (A100, RTX 30) adds BF16 and `cp.async`; **Hopper** (H100) adds TMA, wgmma, thread-block clusters, FP8; **Blackwell** adds FP4, TMEM, tcgen05. Consumer RTX 40/50 cards cover much of Ampere/Ada/Blackwell features for learning.
- **AMD GPUs**: ROCm on supported Instinct (cloud) and recent Radeon cards; check the ROCm support matrix before buying.
- **AMD NPU**:
  - Ryzen AI laptops (Phoenix, Hawk Point, Strix and later) run the open mlir-aie/IRON flow on Linux with the `amdxdna` driver, and Ryzen AI Software on Windows/Linux.
  - Versal boards (VCK190, VEK280) for embedded AIE/AIE-ML with Vitis; AIE simulators (aiesimulator, x86sim) for kernel development without hardware.
- **TPUs**: Colab TPU runtimes, Kaggle, Google Cloud TPU (JAX/Pallas practice).
- **Cost control**: stop/delete instances when idle, budget alerts, spot instances with checkpointing, develop and debug on small instances, benchmark on big ones briefly.

## In my work
For moving from XDNA to GPU roles, a few hours on an H100-class instance to run CUTLASS/Triton examples and Nsight Compute on real Hopper features is worth more than weeks of reading; for showing AIE skills publicly, the open mlir-aie programming examples on a Ryzen AI laptop produce shareable results.

## Across the industry
| Skill to show | Minimum hardware |
|---|---|
| CUDA basics, Triton | any recent NVIDIA GPU (Colab) |
| Hopper-specific kernels | H100/H200 instance |
| ROCm/HIP | MI300X cloud or supported Radeon |
| AIE / IRON | Ryzen AI laptop or Versal board/simulator |

## Gotchas
- Free tiers are pre-emptible and rationed; keep work in git.
- Consumer GPUs have different FP64 rates, memory sizes and features from datacenter parts; don't generalise performance.
- Leaving an 8-GPU instance running overnight costs hundreds of dollars.

## Recall
- Q:: Minimum NVIDIA architecture for BF16 tensor cores? ;; A:: Ampere.
- Q:: Hopper-only features to practise? ;; A:: TMA, wgmma, thread-block clusters.
- Q:: How do you avoid surprise cloud bills? ;; A:: Stop or delete instances when idle and set budget alerts.
- Q:: AMD's GPU software stack? ;; A:: ROCm (HIP).
- Q:: Which consumer devices have an XDNA NPU? ;; A:: Ryzen AI laptops.

## You can now…
- [ ] Pick the cheapest hardware that exercises a given feature
- [ ] Set up a Ryzen AI laptop or simulator for AIE practice
- [ ] Control cloud GPU costs

## References
- NVIDIA CUDA GPUs compute capability list
- AMD ROCm system requirements and support matrix
- AMD mlir-aie getting started (Ryzen AI on Linux)
- Google Colab and Kaggle documentation

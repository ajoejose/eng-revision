---
title: "Trends"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Trends

> **Prereqs:** [hardware map](01-hardware-map.md), [software stacks](02-software-stacks.md) · **Home of:** industry trends · **Used by:** [behavioural and seniority](../18-interview/06-behavioural-and-seniority.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Lower precision**: FP8 is standard for training and inference; FP4/MX block-scaled formats are arriving.
- **Kernel DSLs**: Triton, CuTe DSL, TileLang, Mojo, ThunderKittens: higher-level ways to write near-peak kernels (these move quickly; check each project's current release).
- **MLIR adoption** across vendors for multi-level compilation and new hardware.
- **Inference dominates**: LLM serving optimisations (batching, KV management, speculative decoding, disaggregation) and on-device AI on NPUs.
- **Scale**: chiplets, rack-scale systems (NVL72-class), and communication-compute overlap. XDNA sits in the on-device segment, competing on performance per watt.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is inference the growth area?* — Models are trained once but served to many users continuously, so serving cost dominates spending and drives hardware and software work.
2. *What's driving new kernel DSLs?* — Hand-written CUDA is slow to develop; DSLs aim for near-peak performance with less effort and more portability across new hardware features.
3. *Where does XDNA fit?* — On-device AI in laptops: efficient sustained inference within a battery power budget, alongside CPU and GPU.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Senior interviews end with "where is the field going?" and "why do you want to work on this?". A clear view of five or six trends, each tied to what it means for compilers and kernels, shows judgment beyond your current job.

## Mental model
Each trend creates compiler and kernel work:
```
lower precision      → new formats, scaling, mixed-precision kernels
inference dominance  → serving systems, KV cache, decode kernels, on-device NPUs
kernel DSLs          → more people write kernels; compilers must make tiles fast
MLIR everywhere      → reusable infrastructure for new chips
scale (racks, chiplets) → communication-aware compilation, overlap
```

## Core concepts
- **Lower precision**: BF16 → FP8 (Hopper, MI300) → FP4/FP6 and block-scaled MX/NVFP4 (Blackwell, MI350, AIE-ML v2). Weight-only INT4 for LLM inference on edge. Work: scaling recipes, quantised kernels, accuracy validation.
- **Inference is the main workload**: continuous batching, paged KV cache, prefix caching, speculative decoding, prefill/decode disaggregation, long context. On-device: Copilot+ PCs require 40+ TOPS NPUs; phones run small LLMs locally.
- **Kernel DSLs**: Triton, CuTe DSL (Python), TileLang, ThunderKittens, Mojo, Pallas, Gluon; the trend is tile-level programming with explicit control where needed.
- **Attention and model architecture churn**: MQA/GQA, MLA, sliding-window, linear/state-space hybrids, MoE everywhere. Compilers must adapt quickly; fixed-function hardware risks being stranded.
- **MLIR as common infrastructure**: Triton, IREE, torch-mlir, mlir-aie, CIRCT, many vendor NPU stacks.
- **Scale**: rack-scale NVLink domains (NVL72), TPU pods with optical switches, chiplets (MI300's XCDs, Blackwell's two dies), co-packaged optics on the horizon.
- **AI-assisted engineering**: LLMs writing and tuning kernels and compiler passes, with verification as the bottleneck.

## In my work
XDNA sits where three trends meet: on-device inference, low-precision formats (AIE-ML v2 adds FP8 and MX types), and MLIR-based open compilers (mlir-aie, IRON). A good answer to "why this field" connects personal experience on the NPU to these.

## Across the industry
| Trend | Who leads | Skill in demand |
|---|---|---|
| FP4/MX | NVIDIA, AMD | quantised kernel writing, numerics |
| Serving | vLLM, SGLang, TensorRT-LLM teams | KV management, attention kernels |
| Kernel DSLs | OpenAI/Triton, NVIDIA CuTe, academia | compiler + GPU architecture |
| On-device | Apple, Qualcomm, AMD, Intel | NPU compilers, quantisation |

## Gotchas
- Don't predict winners in interviews; describe forces and what they demand from engineers.
- Specific project status changes monthly; check before naming versions or claims.

## Recall
- Q:: Precision trend after FP8? ;; A:: FP4 and MX block-scaled formats.
- Q:: Name two kernel DSLs besides Triton. ;; A:: CuTe DSL, TileLang (also Mojo, ThunderKittens).
- Q:: What is rack-scale computing? ;; A:: Treating a rack of tightly linked accelerators as one large system.
- Q:: Main metric for client NPUs? ;; A:: Performance per watt.
- Q:: Why chiplets? ;; A:: Yield, cost and mixing process nodes.

## You can now…
- [ ] Explain five trends and the compiler/kernel work each creates
- [ ] Connect NPU experience to the industry direction in a 2-minute answer

## References
- OCP Microscaling Formats (MX) specification
- Kwon et al., vLLM / PagedAttention (SOSP 2023)
- Microsoft Copilot+ PC requirements (40+ TOPS NPU)

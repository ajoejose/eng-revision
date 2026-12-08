---
title: "Software stacks"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Software stacks

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** CUDA, ROCm, OpenXLA, IREE, TVM, Triton, PyTorch 2, ONNX Runtime, ExecuTorch, TensorRT, OpenVINO

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **NVIDIA**: CUDA, cuBLAS/cuDNN, CUTLASS/CuTe, TensorRT and TensorRT-LLM, NCCL.
- **AMD**: ROCm/HIP, hipBLASLt, MIOpen, Composable Kernel, RCCL; XDNA via XRT and mlir-aie / Vitis AI.
- Compilers: **XLA/OpenXLA**, **IREE**, **TVM**, **Triton**, **PyTorch 2 (Dynamo + Inductor)**, MLIR everywhere underneath.
- Deployment runtimes: **ONNX Runtime** (with execution providers), **TensorRT**, **OpenVINO** (Intel), **ExecuTorch** (mobile/edge), llama.cpp/GGML.
- Serving: vLLM, SGLang, TensorRT-LLM, TGI.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is an ONNX Runtime execution provider?* — A plug-in backend (CUDA, TensorRT, OpenVINO, Vitis AI, etc.) that runs supported parts of the graph on specific hardware.
2. *Why is Triton strategically important?* — It gives a high-level, mostly vendor-portable way to write fast GPU kernels and is PyTorch Inductor's GPU code generator.
3. *Where does MLIR show up in industry stacks?* — IREE, Triton, torch-mlir, OpenXLA/StableHLO, mlir-aie, and many vendors' internal NPU compilers.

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
- Q:: NVIDIA's CUDA template library for GEMM? ;; A:: CUTLASS (with CuTe).
- Q:: Intel's inference toolkit? ;; A:: OpenVINO.
- Q:: PyTorch's on-device runtime? ;; A:: ExecuTorch.
- Q:: AMD's GPU kernel library like CUTLASS? ;; A:: Composable Kernel.
- Q:: Popular CPU/edge LLM runtime? ;; A:: llama.cpp.

## You can now…
- [ ] TODO

## References
TODO

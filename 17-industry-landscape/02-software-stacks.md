---
title: "Software stacks"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Software stacks

> **Prereqs:** [hardware map](01-hardware-map.md) · **Home of:** the software-stack map · **Used by:** [trends](03-trends.md), [IREE, XLA and TVM](../14-mlir-ml-compilers/12-iree-xla-tvm.md)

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
Hardware wins only with software. Interviewers ask where a project sits ("is Triton a compiler or a language?", "where does ONNX Runtime fit?"), and job descriptions name these stacks. One layered map keeps them straight.

## Mental model
```
frameworks      PyTorch, JAX, TensorFlow
capture/export  TorchDynamo + FX, torch.export, ONNX, StableHLO
compilers       Inductor (→ Triton/C++), XLA, IREE, TVM, TensorRT builder, vendor NPU compilers (MLIR)
kernel layer    Triton, CUTLASS/CuTe, Composable Kernel, cuBLAS/hipBLASLt, cuDNN/MIOpen, vendor kernel libs
runtimes        CUDA/ROCm/XRT drivers, ONNX Runtime + EPs, TensorRT, OpenVINO, ExecuTorch, llama.cpp
serving         vLLM, SGLang, TensorRT-LLM, TGI, Triton Inference Server
```

## Core concepts
- **NVIDIA**: CUDA, cuBLAS/cuBLASLt, cuDNN, CUTLASS + CuTe (C++ and Python CuTe DSL), TensorRT and TensorRT-LLM, NCCL, Nsight tools.
- **AMD GPU**: ROCm, HIP, hipBLASLt/rocBLAS, MIOpen, Composable Kernel, RCCL, rocprof.
- **AMD NPU (XDNA)**: amdxdna driver + XRT; Ryzen AI Software (ONNX Runtime with Vitis AI EP, Quark quantiser, OGA for LLMs); open mlir-aie / IRON and mlir-air; IREE-AMD-AIE.
- **Intel**: OpenVINO, oneDNN, oneAPI/SYCL, NPU plugin.
- **Google**: XLA, JAX, Pallas, Mosaic (TPU kernels), PJRT, LiteRT (TFLite).
- **Cross-vendor compilers**: Triton (NVIDIA, AMD, others via plugins), IREE, TVM, MLIR as shared infrastructure.
- **PyTorch 2**: Dynamo captures FX graphs → AOTAutograd → Inductor generates Triton (GPU) or C++ (CPU); `torch.export` for deployment; ExecuTorch for mobile/edge.
- **ONNX Runtime**: graph optimisations + **execution providers** (CUDA, TensorRT, ROCm/MIGraphX, OpenVINO, QNN, Vitis AI, DirectML, CPU) that claim subgraphs.
- **LLM-specific**: vLLM (PagedAttention), SGLang (RadixAttention), TensorRT-LLM, llama.cpp/GGML (CPU and edge, many quant formats).

## In my work
XDNA sits in the "runtime + vendor compiler" rows: models usually arrive through ONNX Runtime's Vitis AI EP, which hands NPU subgraphs to AMD's compiler stack; the open mlir-aie/IRON path is where custom kernels and research designs live. Being fluent across the map (how the same model would go through TensorRT or XLA) is what interviewers at other companies check.

## Across the industry
| Vendor | Compiler | Kernel library | Runtime |
|---|---|---|---|
| NVIDIA | TensorRT, (Inductor → Triton) | cuBLAS, cuDNN, CUTLASS | CUDA, TensorRT |
| AMD GPU | MIGraphX, (Inductor → Triton) | hipBLASLt, MIOpen, CK | ROCm |
| AMD NPU | MLIR-based (mlir-aie, IREE-AMD-AIE) | AIE kernels | XRT, ONNX Runtime EP |
| Google | XLA | Pallas/Mosaic kernels | PJRT |
| Intel | OpenVINO | oneDNN | OpenVINO runtime |

## Gotchas
- "Triton" can mean the kernel language (OpenAI/triton-lang) or NVIDIA's Triton Inference Server; disambiguate.
- Product names change often (Omniperf → ROCm Compute Profiler, TFLite → LiteRT); check before quoting.

## Recall
- Q:: NVIDIA's CUDA template library for GEMM? ;; A:: CUTLASS (with CuTe).
- Q:: Intel's inference toolkit? ;; A:: OpenVINO.
- Q:: PyTorch's on-device runtime? ;; A:: ExecuTorch.
- Q:: AMD's GPU kernel library like CUTLASS? ;; A:: Composable Kernel.
- Q:: Popular CPU/edge LLM runtime? ;; A:: llama.cpp.

## You can now…
- [ ] Place any ML software project in the six-layer map
- [ ] Name each vendor's compiler, kernel library and runtime
- [ ] Explain how ONNX Runtime execution providers split a graph

## References
- PyTorch 2 paper: Ansel et al., PyTorch 2 (ASPLOS 2024)
- ONNX Runtime documentation: execution providers
- AMD Ryzen AI Software documentation
- NVIDIA, AMD ROCm and OpenXLA documentation portals

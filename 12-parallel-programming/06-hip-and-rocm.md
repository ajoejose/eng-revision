---
title: "HIP and ROCm"
tier: brief
crash: 4w
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# HIP and ROCm

> **Prereqs:** [CUDA basics](03-cuda-basics.md), [CUDA patterns](04-cuda-patterns.md) · **Home of:** HIP and ROCm · **Used by:** [software stacks](../17-industry-landscape/02-software-stacks.md), [accelerator debugging](../09-debugging-profiling/08-accelerator-debugging.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **HIP** is AMD's CUDA-like C++ API; most CUDA code ports by renaming (`cuda*` → `hip*`), with `hipify` tools.
- AMD terms: wavefront (64 lanes on CDNA, 32 on RDNA) for warp, LDS for shared memory, CU for SM, MFMA instructions for matrix cores.
- Wave64 changes warp-level code: shuffles, ballots and reduction steps assume 64 lanes.
- ROCm libraries: rocBLAS/hipBLASLt, MIOpen, Composable Kernel, RCCL; Triton also targets AMD GPUs.
- Profiling: rocprof, Omniperf; debugging: rocgdb.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What breaks when porting warp-level CUDA code to AMD CDNA?* — Hard-coded 32-lane assumptions: shuffle offsets, ballot masks and reduction step counts must handle 64-lane wavefronts.
2. *How do you port CUDA to HIP?* — Run hipify, replace cuda* calls with hip*, fix warp-size assumptions and library calls, then tune for AMD.
3. *AMD's equivalent of CUTLASS?* — Composable Kernel (CK).

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
AMD Instinct GPUs (MI300X and later) are the main alternative to NVIDIA in the datacenter, and AMD hires heavily for ROCm kernels and compilers. HIP lets CUDA code and skills move over with mostly mechanical changes; the performance differences come from the hardware details.

## Mental model
Same programming model, different names and one big number: **64 lanes per wavefront** on CDNA.
| CUDA | HIP / AMD |
|---|---|
| warp (32) | wavefront (64 on CDNA, 32 or 64 on RDNA) |
| SM | CU (compute unit) |
| shared memory | LDS (local data share) |
| Tensor Cores, mma/wgmma | Matrix Cores, MFMA (WMMA on RDNA) |
| `cudaMalloc`, `<<<g, b>>>` | `hipMalloc`, `hipLaunchKernelGGL` or `<<<g, b>>>` |
| nvcc, PTX | hipcc / amdclang++, AMDGCN ISA |
| NCCL, cuBLAS, cuDNN, CUTLASS | RCCL, hipBLASLt/rocBLAS, MIOpen, Composable Kernel |

## Core concepts
- **Porting**: `hipify-perl` / `hipify-clang` rename API calls; HIP code also compiles for NVIDIA through a thin layer.
- **Wave64 consequences**: warp-level code with hard-coded 32 (shuffles, `__ballot` returning 64-bit masks, reduction steps `for (o = 16; …)`) is wrong; use `warpSize`. Divergence costs more with wider waves.
- **LDS**: 64 KB per CU on MI300X-class parts, banked; bank conflicts work like on NVIDIA.
- **MFMA**: matrix fused multiply-add instructions per wavefront (e.g. 32×32×8 tiles); accumulators live in a separate register file (AccVGPRs) on CDNA.
- **MI300X**: 304 CUs, 192 GB HBM3, 5.3 TB/s; chiplets (XCDs) with Infinity Cache; 8 GPUs fully connected by Infinity Fabric in a node.
- **Libraries**: hipBLASLt (GEMM with epilogues), Composable Kernel (CK, templated kernel library like CUTLASS), MIOpen, RCCL; Triton and PyTorch support ROCm natively.
- **Tools**: `rocprof` / ROCm Compute Profiler (Omniperf) and Systems Profiler, `rocgdb`, `amd-smi`; AddressSanitizer for HIP with `xnack+`.

## In my work
XDNA and Instinct are different architectures, but both are AMD's AI story; ROCm teams and the NPU teams share compiler infrastructure (LLVM, MLIR, Triton). For a job move inside or outside AMD, HIP + MFMA knowledge is the bridge from NPU kernels to GPU kernels.

## Across the industry
| | NVIDIA H100 | AMD MI300X |
|---|---|---|
| Lanes per warp/wave | 32 | 64 |
| Units | 132 SMs | 304 CUs |
| On-chip shared | up to 228 KB per SM | 64 KB LDS per CU |
| Memory | 80 GB, 3.35 TB/s | 192 GB, 5.3 TB/s |

## Gotchas
- `__shfl_*` and `__ballot` semantics depend on wave size; test on both.
- Occupancy is limited by VGPRs and LDS differently than on NVIDIA; check the CU resource limits.
- Some CUDA libraries have no direct HIP equivalent; check feature parity (e.g. epilogue types, FP8 formats) before porting.

## Recall
- Q:: Wavefront size on CDNA? ;; A:: 64.
- Q:: AMD name for shared memory? ;; A:: LDS (local data share).
- Q:: Matrix instructions on AMD GPUs? ;; A:: MFMA.
- Q:: Collective library on AMD? ;; A:: RCCL.
- Q:: AMD GPU profiler? ;; A:: rocprof (Omniperf).

## You can now…
- [ ] Translate CUDA terms and APIs to HIP
- [ ] Spot wave64 bugs in warp-level code
- [ ] Name the ROCm library and tool for each CUDA one

## References
- AMD ROCm documentation: HIP programming guide
- AMD CDNA 3 instruction set architecture guide
- AMD Instinct MI300X datasheet
- Composable Kernel repository

# The 20 most likely questions

For ML compiler, kernel and performance roles. Practise each as a **90-second spoken answer**: say it out loud or record it, then compare with the outline. Each outline links to the page that goes deeper.

### Kernels and performance
1. **Walk me through optimising a GEMM from naive to near peak.**
   <details><summary>Outline</summary>Roofline first (AI = N/6, compute-bound when tiled) → loop order for unit stride → cache tiling (AI ≈ T/4) → register micro-kernel → vectorisation / tensor units → packing for contiguous loads → parallelise across cores/SMs → double-buffer data movement. Measure GFLOP/s at each step against peak. → [15/12](../15-kernels-hpc/12-gemm-naive-to-peak.md)</details>
2. **Explain FlashAttention. Why is it faster when it does the same FLOPs?**
   <details><summary>Outline</summary>Naive attention writes the N×N score matrix to HBM and reads it back (memory-bound). FlashAttention tiles Q, K, V into on-chip memory and uses online softmax (running max and sum, rescaling) so scores never leave the chip: same FLOPs, far fewer bytes. → [15/09](../15-kernels-hpc/09-attention-and-flashattention.md)</details>
3. **Is LLM decode compute- or memory-bound? How do serving systems cope?**
   <details><summary>Outline</summary>Memory-bound at small batch (AI ≈ batch). Prefill is compute-bound. Cope with batching (continuous batching), paged KV cache, quantised weights and KV, speculative decoding, disaggregating prefill and decode. → [10/09](../10-dl-fundamentals/09-llm-inference.md)</details>
4. **Your kernel hits 30% of peak. How do you debug it?**
   <details><summary>Outline</summary>Place it on the roofline. On the bandwidth slope → raise AI. Under both roofs → profile: occupancy/parallelism, memory coalescing, bank conflicts, stalls, launch overhead. Change one thing, re-measure. → [15/01](../15-kernels-hpc/01-optimization-method.md)</details>
5. **Write a parallel reduction (or softmax) in CUDA / Triton.** Practise in [12/04](../12-parallel-programming/04-cuda-patterns.md) and [12/05](../12-parallel-programming/05-triton.md).

### Compilers and MLIR
6. **What is SSA and why do compilers use it?**
   <details><summary>Outline</summary>Each variable assigned once; phi nodes merge values at control-flow joins. Makes def-use chains explicit, so constant propagation, DCE and GVN become simple and fast. Built with dominance frontiers. → [13/04](../13-compilers/04-cfg-and-ssa.md)</details>
7. **Why MLIR instead of plain LLVM for ML?**
   <details><summary>Outline</summary>LLVM IR is too low-level: loops, tensors and layouts are lost. MLIR keeps multiple abstraction levels (dialects) and lowers progressively, so each optimisation runs where the information it needs still exists (fusion on linalg, tiling on loops, vectorisation on vector). → [14/01](../14-mlir-ml-compilers/01-mlir-core.md)</details>
8. **Trace a matmul through an MLIR pipeline to hardware.** → [14/05](../14-mlir-ml-compilers/05-lowering-pipeline.md), [14/09](../14-mlir-ml-compilers/09-mlir-aie-iron-air.md)
9. **How would you design a compiler for a new NPU?** Design round → [18/05](../18-interview/05-design-rounds.md)
10. **How does operator fusion work, and when is it illegal or unprofitable?**
   <details><summary>Outline</summary>Merge producer into consumer to keep intermediates on-chip. Illegal when it breaks a dependence or needs a global reduction first; unprofitable when it causes recomputation, register/scratchpad overflow, or kills parallelism. → [14/08](../14-mlir-ml-compilers/08-graph-level-optimizations.md)</details>

### Accelerators
11. **Compare a GPU, a TPU and an NPU like XDNA.** → [11/03](../11-accelerators/03-gpu-architecture.md), [11/04](../11-accelerators/04-aie-architecture.md), [11/06](../11-accelerators/06-tpu-and-systolic-arrays.md)
12. **What is double buffering and why does it matter on accelerators?**
   <details><summary>Outline</summary>Two buffers per operand: compute on one while DMA fills the other, so data movement hides behind compute. Without it you pay transfer + compute serially. → [15/04](../15-kernels-hpc/04-data-movement.md)</details>
13. **How does quantisation affect accuracy, performance and the compiler?** → [10/07](../10-dl-fundamentals/07-quantization.md)

### C++ and systems
14. **Explain move semantics. When does `std::move` not move?**
   <details><summary>Outline</summary>`std::move` is a cast to an rvalue; the move happens only if a move constructor/assignment is chosen. It copies for const objects, for types without move operations, and the moved-from object stays valid but unspecified. → [06/04](../06-cpp/04-value-categories-and-move.md)</details>
15. **Explain the C++ memory model: acquire/release vs seq_cst.** → [06/10](../06-cpp/10-memory-model-and-atomics.md)
16. **Name common undefined behaviour and why compilers exploit it.** → [06/14](../06-cpp/14-undefined-behaviour-and-performance.md)
17. **What happens on a cache miss? On a page fault?** → [02/05](../02-computer-architecture/05-caches.md), [03/07](../03-os/07-virtual-memory.md)
18. **How does a user-space runtime get data to an accelerator?**
   <details><summary>Outline</summary>Allocate pinned or device-visible buffers, map them via the driver (ioctl/mmap), program DMA descriptors, submit a command, wait on a fence or interrupt. IOMMU translates device addresses. → [03/11](../03-os/11-device-drivers.md)</details>

### You
19. **Tell me about the hardest technical problem you solved.** Story in the private repo; structure in [18/06](../18-interview/06-behavioural-and-seniority.md).
20. **Why do you want to leave, and why us?** Prepare per company in the private repo.

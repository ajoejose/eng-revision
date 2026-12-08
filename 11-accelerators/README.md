# Accelerators and NPUs

Part C — The ML domain · home of: scratchpads, dataflow taxonomy, GPU architecture, AIE architecture

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [Why accelerators](01-why-accelerators.md) | brief | 1w | efficiency, data reuse, specialisation, what CPUs waste |
| 02 | [Dataflow taxonomy](02-dataflow-taxonomy.md) | core | 1w | weight-, output- and row-stationary, spatial vs temporal architectures |
| 03 | [GPU architecture](03-gpu-architecture.md) | core | 72h | SMs, warps, SIMT, register file, shared memory, tensor cores, occupancy; AMD CUs, wave64, LDS, MFMA |
| 04 | [AI Engine architecture](04-aie-architecture.md) | core | 72h | AIE vs AIE-ML/AIE2: VLIW vector core, local memory (32 vs 64 KB), locks (binary vs counting semaphores), streams, cascade, memory tiles (AIE-ML and later), shim tiles |
| 05 | [The XDNA NPU](05-xdna-npu.md) | core | 1w | XDNA/XDNA2 in client SoCs, spatial vs temporal partitioning, runtime stack (public sources only) |
| 06 | [TPUs and systolic arrays](06-tpu-and-systolic-arrays.md) | core | 1w | systolic matrix units, a TPU TensorCore (whole core) vs an NVIDIA Tensor Core (unit inside an SM), VMEM, ICI |
| 07 | [Scratchpads vs caches](07-scratchpads-vs-caches.md) | brief | 4w | software-managed vs hardware-managed memory, explicit data movement |
| 08 | [Scale-up and scale-out](08-scale-up-and-scale-out.md) | brief | 4w | NVLink domains vs networks, compute/communication overlap (links 10/12) |

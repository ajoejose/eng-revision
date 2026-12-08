# Glossary and Rosetta stone

One concept, every vendor's name for it. Mappings are **loose analogies**: the scale and details differ, so follow the link before relying on one. Draft; rows marked *(verify)* need checking.

## Same idea, different names

| Concept | AMD AI Engine / XDNA | NVIDIA GPU | AMD GPU | Google TPU | CPU |
|---|---|---|---|---|---|
| Unit that runs a kernel instance | AIE tile (one VLIW vector core) | SM (many warps) | CU | TensorCore (a whole core with MXUs) *(verify)* | core |
| Matrix hardware | AIE vector/matrix unit | Tensor Core (a unit inside an SM) | Matrix core (MFMA) | MXU (systolic array) | AMX, SME |
| Fast software-managed memory | tile local data memory (32 KB AIE, 64 KB AIE-ML) | shared memory | LDS | VMEM | — (caches are hardware-managed) |
| Shared on-chip buffer between units | memory tile (AIE-ML and later) | L2, distributed shared memory in clusters *(verify)* | L2 / Infinity Cache | CMEM on some generations *(verify)* | L3 |
| Moving data asynchronously | DMA + buffer descriptors | cp.async, TMA | async copies | DMA, compiler-scheduled | prefetch |
| Synchronising producer and consumer | locks (binary on AIE, counting semaphores on AIE-ML) | mbarriers, `__syncthreads` | barriers | compiler-scheduled | atomics, fences |
| Unit of SIMD execution | VLIW slot with vector lanes | warp (32 threads) | wavefront (64, or 32) | vector unit lanes | SIMD register lanes |
| Runtime / driver | XRT, amdxdna | CUDA runtime, nvidia driver | ROCm (HIP), amdgpu | libtpu | — |

## Terms that mean two things

| Term | Meaning 1 | Meaning 2 |
|---|---|---|
| Kernel | a compute kernel (one function run on the accelerator) | the operating-system kernel |
| TMA | Hopper's Tensor Memory Accelerator | Intel's Top-down Microarchitecture Analysis |
| MPU | microprocessor unit | memory protection unit |
| TensorCore | Google TPU: a whole core | NVIDIA "Tensor Core": a matrix unit inside an SM |
| Tile | a block of a matrix (tiling) | an AIE tile (a compute core) |
| Shim | AIE shim tile (array ↔ system interface) | a generic compatibility layer |

## Acronyms

AI — arithmetic intensity · AIE — AI Engine · BD — buffer descriptor · CU — compute unit · DMA — direct memory access · GQA — grouped-query attention · HBM — high-bandwidth memory · ICI — TPU inter-chip interconnect · II — initiation interval · KV — key/value (cache) · LDS — local data share · MXU — matrix multiply unit · NoC — network on chip · PL — programmable logic · PS — processing system · SM — streaming multiprocessor · SSA — static single assignment · ULP — unit in the last place · VLIW — very long instruction word

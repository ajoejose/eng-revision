# Computer architecture

Part A — The machine · home of: roofline, caches, HBM and memory hierarchy, hardware memory model, TLB and huge pages, interrupts and DMA basics, SIMD

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [Instruction set architectures](01-isa.md) | brief | 4w | RISC vs CISC, x86-64, AArch64, RISC-V, what an ISA promises |
| 02 | [Pipelining](02-pipelining.md) | brief | 4w | stages, structural/data/control hazards, forwarding, stalls, CPI |
| 03 | [Branch prediction](03-branch-prediction.md) | brief | 4w | static vs dynamic prediction, BTB, misprediction cost, branchless code |
| 04 | [ILP, out-of-order and VLIW](04-ilp-ooo-vliw.md) | core | 1w | superscalar, register renaming, reorder buffer, OoO vs VLIW (compiler does the scheduling — AIE), SMT |
| 05 | [Caches](05-caches.md) | core | 72h | lines, mapping, associativity, replacement and write policies, 3C misses, cache-friendly loops |
| 06 | [Memory hierarchy](06-memory-hierarchy.md) | core | 72h | SRAM vs DRAM vs HBM, bandwidth vs latency, prefetching, memory-level parallelism, NUMA |
| 07 | [Coherence and memory consistency](07-coherence-and-consistency.md) | core | 4w | MESI/MOESI, directories, store buffers, x86-TSO vs ARMv8 vs RISC-V RVWMO, litmus tests, fences |
| 08 | [Virtual memory hardware](08-virtual-memory-hardware.md) | brief | 4w | MMU, page tables, TLB, page walks, TLB reach, huge pages |
| 09 | [SIMD and vector ISAs](09-simd-and-vector.md) | core | 1w | SSE/AVX/AVX-512/AMX, NEON/SVE/SME, RVV, masking, gather/scatter, intrinsics |
| 10 | [Performance models and the roofline](10-performance-models.md) | core | 72h | roofline, arithmetic intensity, compute- vs memory-bound, Amdahl, Gustafson, Little's law |
| 11 | [I/O, interrupts and DMA](11-io-interrupts-dma.md) | core | 1w | memory-mapped I/O, polling vs interrupts, what an interrupt is, DMA engines, descriptors, cache coherence of DMA |
| 12 | [Interconnects](12-interconnects.md) | brief | 4w | PCIe, CXL, NVLink, AXI, network-on-chip, chiplets |
| 13 | [Energy and power](13-energy-and-power.md) | brief | none | energy per operation vs per data movement, why data movement dominates, DVFS, thermal limits |

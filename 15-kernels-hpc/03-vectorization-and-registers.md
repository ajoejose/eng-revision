---
title: "Vectorisation and register blocking"
tier: core
crash: 1w
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Vectorisation and register blocking

> **Prereqs:** [SIMD and vector ISAs](../02-computer-architecture/09-simd-and-vector.md), [ILP and VLIW](../02-computer-architecture/04-ilp-ooo-vliw.md), [tiling](02-tiling-and-blocking.md) · **Home of:** micro-kernels and register blocking · **Used by:** [GEMM capstone](12-gemm-naive-to-peak.md), [quantised kernels](10-quantized-kernels.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- The inner **micro-kernel** holds a block of C in registers and does outer-product updates from vectors of A and B.
- Size the register block so all accumulators plus A/B operands fit the register file (e.g. 16 AVX-512 zmm registers for C plus a few for inputs).
- Enough independent accumulators hide FMA latency: latency × units = accumulators needed.
- On GPUs, the trade-off is registers per thread vs **occupancy**; spills to local memory are expensive.
- Use intrinsics or matrix APIs (WMMA/MMA, AIE `aie::mmul`) when the compiler won't produce the best code.

**Must-know numbers and formulas**
- Accumulators needed ≈ FMA latency × FMA units (e.g. 4 cycles × 2 units = 8 vector accumulators).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why a 6×16 (or similar) register block for AVX2 GEMM?* — It fills most of the 16 ymm registers with C accumulators while leaving room for A broadcasts and B loads, and gives enough independent FMAs to hide latency.
2. *How do you hide FMA latency?* — Keep at least latency × number of FMA units independent accumulators in flight.
3. *Registers vs occupancy on GPUs?* — More registers per thread enable bigger register tiles and more reuse but fewer resident warps; tune for the best throughput, not maximum occupancy.

</details>
<!-- p0:end -->

---

## Why it exists

Cache tiling stops DRAM from being the bottleneck, but the core still has to feed its vector or matrix units from L1 or shared memory. Each load is an instruction and uses bandwidth; if every FMA needs its own loads, load ports become the limit long before the FMA units are busy. Register blocking keeps a block of results in registers and reuses each loaded value across many FMAs, which is what gets a kernel the last 2–5× to near peak.

## Mental model

A chef at a single station with a few small bowls (registers). If they walk to the fridge (L1) for every ingredient for every dish, they're always walking. If they hold the current set of dishes in front of them (the C block) and bring one ingredient at a time that goes into every dish, each trip feeds many dishes.

```
 Register block of C (e.g. 6 rows × 2 vectors of 8 floats = 12 accumulators, AVX2)

   b vector (8 floats)  b vector (8 floats)     ← loaded once per k step
 a0 ─► [ C00 ] [ C01 ]
 a1 ─► [ C10 ] [ C11 ]                          ← each a_i broadcast once per k step
 ...
 a5 ─► [ C50 ] [ C51 ]
 per k step: 2 vector loads + 6 broadcasts feed 12 FMAs (= 192 FLOPs)
```

**Where the analogy breaks:** real cores issue several instructions per cycle and FMAs have multi-cycle latency, so you also need enough independent dishes to keep every burner going while each one cooks.

## Core concepts

### 1. The micro-kernel
Computes an mr × nr block of C over the full k range of packed A (mr × kc) and B (kc × nr) panels, using outer-product updates: for each k, broadcast mr values of A, load nr/width vectors of B, do mr × (nr/width) FMAs. Packing ([data movement](04-data-movement.md)) makes these loads contiguous.

### 2. Sizing the register block
Constraints:
- **Registers:** mr × (nr/width) accumulators + nr/width B vectors + 1–2 A broadcasts ≤ register count. AVX2 has 16 ymm registers: a 6×16 FP32 block uses 12 accumulators + 2 B vectors + 1 broadcast = 15.
- **Latency hiding:** independent accumulators ≥ FMA latency × FMA units (e.g. 4 cycles × 2 units = 8).
- **Load/compute balance:** FMAs per k step (mr × nr/width) should be large relative to loads (nr/width + mr broadcasts) so load ports aren't the limit.

### 3. Getting the compiler to do it (or not)
Compilers vectorise simple inner loops but rarely produce an optimal register-blocked micro-kernel. Options in increasing control: compiler hints (`restrict`, alignment, `#pragma unroll`), C++ vector types or `std::simd`, intrinsics, matrix APIs (WMMA/MMA, AMX tiles, `aie::mmul`), or assembly. Check the result in the assembly: the inner loop should be almost all FMAs.

### 4. GPUs: registers vs occupancy
Each thread holds a small register tile (e.g. 8×8 outputs) fed from shared memory, and warps feed tensor cores with fragments. More registers per thread mean more reuse but fewer resident warps (lower occupancy) and a risk of spilling to slow local memory. The best point is found by measurement; spills show up as local-memory traffic in the profiler.

### 5. VLIW (AIE): fill the slots
On a VLIW core the compiler packs loads, vector math and stores into the same instruction each cycle. A good inner loop is **software-pipelined** with initiation interval (II) close to the resource limit: loads for iteration i+1 overlap math for iteration i. Accumulators live in wide accumulator registers, and the matrix-multiply intrinsics consume vectors directly.

### 🔬 P2: Deeper register-level work
- **Fragment layouts** (ldmatrix, MMA operand layouts) decide which thread holds which elements; mismatched layouts need shuffles.
- **Register-file bank conflicts** and port pressure (uops tables) can cap throughput on CPUs.
- **Instruction scheduling by hand** (or with compiler pragmas) when the compiler interleaves loads poorly.

## In my work

AIE kernels live or die by the inner loop's II. Prompts:
- With two load units and one vector MAC per cycle, what limits II for an int8 matrix micro-kernel, and how does the accumulator count interact with it?
- How do you confirm from the compiler output that the loop was pipelined as expected?

## Across the industry

| | x86 (AVX-512 / AMX) | Arm (NEON/SVE/SME) | NVIDIA GPU | AIE |
|---|---|---|---|---|
| Accumulators live in | zmm registers / AMX tiles | vector regs / ZA tile | thread registers (fragments) | accumulator registers |
| Matrix instruction | `vfmadd231ps`, AMX `tdpbf16ps` | `fmla`, SME `fmopa` | `mma` / `wgmma` | `aie::mmul` intrinsics |
| Who schedules | out-of-order hardware | out-of-order hardware | warp scheduler + compiler | compiler (VLIW) |

## Gotchas

- **One accumulator per vector of output** serialises on FMA latency; use several.
- **Too large a register block** spills, and the spills cost more than the reuse gained.
- **Unaligned or strided operand loads** in the micro-kernel; pack first.
- **Trusting `-O3`** without reading the inner loop's assembly.

## Recall
- Q:: What does a micro-kernel keep in registers? ;; A:: A block of the output C.
- Q:: Symptom of register spills on GPUs? ;; A:: Local memory traffic in the profiler.
- Q:: AVX-512 vector registers count? ;; A:: 32 zmm registers.
- Q:: What is an outer-product update? ;; A:: C_block += a_column × b_row for one k step.
- Q:: AIE API type for matrix multiply blocks? ;; A:: aie::mmul.

## You can now…
- [ ] Explain what a micro-kernel does and why outer-product updates give reuse.
- [ ] Size a register block from register count, FMA latency and load balance.
- [ ] Explain the registers-vs-occupancy trade-off on GPUs.
- [ ] Explain what a good VLIW inner loop looks like (pipelined, low II).

## References
- F. Van Zee, R. van de Geijn, *BLIS: A Framework for Rapidly Instantiating BLAS Functionality*, ACM TOMS 2015.
- Intel and Arm optimisation manuals (FMA latency and throughput); uops.info tables.
- AMD AIE API reference (aie::mmul) in the Vitis/AIE documentation.

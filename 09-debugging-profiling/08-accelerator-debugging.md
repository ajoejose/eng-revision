---
title: "Debugging accelerators"
tier: core
crash: 4w
roles: [kernel, runtime]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Debugging accelerators

> **Prereqs:** read after [11 Accelerators](../11-accelerators/README.md) and [12 Parallel programming](../12-parallel-programming/README.md); [gdb](01-gdb.md) · **Home of:** debugging and profiling accelerator code · **Used by:** [NPU hang runbook](../16-production-engineering/08-runbook-npu-hang.md), [slow kernel runbook](../16-production-engineering/07-runbook-slow-kernel.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Read after [11 Accelerators](../11-accelerators/README.md) and [12 Parallel programming](../12-parallel-programming/README.md).
- GPUs: `compute-sanitizer` for memory errors and races, `cuda-gdb` to step kernels, **Nsight Systems** for timelines (launches, copies, overlap), **Nsight Compute** for per-kernel metrics (throughput, stalls, occupancy).
- AMD GPUs: `rocgdb`, `rocprof` / Omniperf.
- AI Engine: simulators (functional and cycle-approximate), **event trace** of cores, DMAs and locks, and checking for lock deadlocks and DMA descriptor errors.
- Always compare against a CPU reference with tolerances to locate numerical bugs, tile by tile.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Nsight Systems vs Nsight Compute?* — Systems shows the whole application timeline (CPU, kernels, copies, gaps); Compute profiles individual kernels in depth (memory throughput, warp stalls, occupancy).
2. *A kernel gives wrong results only for some sizes. How do you debug?* — Compare against a reference per tile, test edge sizes (non-multiples of the block), check masking and bounds, and run compute-sanitizer for out-of-bounds or races.
3. *An AIE design hangs. What do you check?* — Lock acquire/release pairing between producers and consumers, DMA buffer descriptor lengths and chaining, and event traces showing which core or DMA is stalled.

</details>
<!-- p0:end -->

---

## Why it exists

Accelerator bugs are harder than CPU bugs: thousands of threads or many tiles run at once, errors are reported asynchronously, hangs look like silence, and wrong results can come from the compiler, kernel, runtime or data layout. Each platform has specialised tools; knowing what each tool answers saves days.

## Mental model

Investigating a factory with many workers from outside: a timeline camera (system profiler) shows when each job ran and where the gaps are; a detailed inspection of one worker (kernel profiler) shows why that job was slow; checkers (sanitizers) catch workers grabbing the wrong boxes; for a stalled line, you find which worker is waiting on whom.

```
 symptom                 first tool
 wrong results           compare per tile vs reference; compute-sanitizer
 crash / illegal access  compute-sanitizer, cuda-gdb, driver logs
 hang                    which unit is waiting on what (traces, lock/fence status)
 slow (whole app)        Nsight Systems / runtime traces (gaps, launches, copies)
 slow (one kernel)       Nsight Compute / Omniperf / AIE event trace + II
```

**Where the analogy breaks:** on spatial arrays, the "workers" never switch jobs; a stall in one tile can stall its neighbours through locks and streams.

## Core concepts

### 1. Correctness
Compare against a CPU reference with tolerances, tile by tile, to localise errors; test edge sizes; check layouts and strides at host/device boundaries. GPU: `compute-sanitizer` (memcheck, racecheck, initcheck, synccheck).

### 2. Crashes and illegal accesses
GPU: illegal memory access errors appear at the next synchronisation; run with `CUDA_LAUNCH_BLOCKING=1` to localise, then compute-sanitizer or `cuda-gdb`. NPU: driver logs (`dmesg`), runtime error codes, firmware logs.

### 3. Hangs
Find what each unit is waiting on: GPU deadlocks from mismatched barriers or spin-waits; AIE hangs from lock acquire/release mismatches, ObjectFIFO depth or DMA descriptor errors. Event traces show the last events per tile and DMA.

### 4. System-level performance
Timeline tools show kernel launches, copies, CPU activity and idle gaps: launch overhead, serialisation, missing overlap of copies and compute.

### 5. Kernel-level performance
GPU: Nsight Compute (memory throughput, warp stall reasons, occupancy, roofline). AMD: Omniperf. AIE: simulator/hardware traces of core activity, stalls on locks and streams, and the compiled loop's II.

### Running example
An AIE GEMM design returns correct results for small sizes but hangs for large ones. Traces show the compute tile waiting on an input lock while the memory tile's DMA finished early: the BD chain length was computed for a smaller K, so the last tile is never delivered. Fix the runtime sequence's transfer size, add a test at the failing size.

### 🔬 P2: Deeper accelerator tooling
CUPTI and custom instrumentation, GPU core dumps, AMD rocgdb wave inspection, AIE hardware performance counters, and simulation-based debugging with cycle-accurate models.

## In my work

Prompts:
- Write your checklist for an NPU design that hangs only on hardware but passes in simulation.
- How would you instrument a design to find which DMA channel is the bandwidth bottleneck?

## Across the industry

| | NVIDIA | AMD GPU | AMD AIE / XDNA |
|---|---|---|---|
| Debugger | cuda-gdb | rocgdb | simulator, hardware debug, host gdb |
| Correctness checker | compute-sanitizer | AddressSanitizer for HIP (ROCm): `-fsanitize=address -shared-libsan -g`, an `xnack+` offload arch, `HSA_XNACK=1` at run time | reference comparison, simulator |
| Timeline | Nsight Systems | Omnitrace / rocprof | runtime traces |
| Kernel analysis | Nsight Compute | Omniperf | event trace, II reports |

## Gotchas

- **Errors reported at a later sync point** than where they happened.
- **Debugging only in simulation** (timing and DMA behaviour differ on hardware).
- **Timing without warm-up and synchronisation.**

## Recall
- Q:: Tool for CUDA memory errors? ;; A:: compute-sanitizer.
- Q:: What does Nsight Systems show? ;; A:: A timeline of CPU activity, kernel launches and memory copies.
- Q:: AMD GPU debugger? ;; A:: rocgdb.
- Q:: Common cause of AIE hangs? ;; A:: Mismatched lock acquire/release or DMA descriptor errors.
- Q:: How do you find a numerically wrong tile? ;; A:: Compare each output tile against a reference with tolerances.

## You can now…
- [ ] Pick the right tool for wrong results, crashes, hangs and slowness.
- [ ] Localise asynchronous GPU errors.
- [ ] Diagnose AIE hangs from lock and DMA evidence.
- [ ] Use timeline and kernel profilers together.

## References
- NVIDIA Compute Sanitizer, Nsight Systems and Nsight Compute documentation.
- AMD ROCm tools documentation (rocgdb, rocprof, Omniperf).
- github.com/Xilinx/mlir-aie: tracing and debugging guides.

# Syllabus

Generated from `curriculum.yaml` by `tools/scaffold.py`. Edit the YAML, not this file.

**190 pages:** 82 core (full depth) · 108 brief (2-minute box + basics)

## Part A — The machine

### [Foundations](01-foundations/README.md) — 3 core, 7 brief

- [Number systems](01-foundations/01-number-systems.md) · brief · crash 4w
- [Digital logic](01-foundations/02-digital-logic.md) · brief
- [The C language](01-foundations/03-c-language.md) · brief · crash 4w
- [Compiling and linking](01-foundations/04-compile-and-link.md) · brief · crash 4w
- [Reading assembly](01-foundations/05-reading-assembly.md) · brief · crash 4w
- [Linear algebra and calculus](01-foundations/06-linear-algebra-and-calculus.md) · **core** · crash 1w
- [Tensors and memory layouts](01-foundations/07-tensors-and-layouts.md) · **core** · crash 1w
- [Numerics and floating point](01-foundations/08-numerics.md) · **core** · crash 1w
- [Probability and statistics](01-foundations/09-probability-and-stats.md) · brief
- [Linux shell and environment](01-foundations/10-linux-shell.md) · brief · crash 4w

### [Computer architecture](02-computer-architecture/README.md) — 7 core, 6 brief

- [Instruction set architectures](02-computer-architecture/01-isa.md) · brief · crash 4w
- [Pipelining](02-computer-architecture/02-pipelining.md) · brief · crash 4w
- [Branch prediction](02-computer-architecture/03-branch-prediction.md) · brief · crash 4w
- [ILP, out-of-order and VLIW](02-computer-architecture/04-ilp-ooo-vliw.md) · **core** · crash 1w
- [Caches](02-computer-architecture/05-caches.md) · **core** · crash 72h
- [Memory hierarchy](02-computer-architecture/06-memory-hierarchy.md) · **core** · crash 72h
- [Coherence and memory consistency](02-computer-architecture/07-coherence-and-consistency.md) · **core** · crash 4w
- [Virtual memory hardware](02-computer-architecture/08-virtual-memory-hardware.md) · brief · crash 4w
- [SIMD and vector ISAs](02-computer-architecture/09-simd-and-vector.md) · **core** · crash 1w
- [Performance models and the roofline](02-computer-architecture/10-performance-models.md) · **core** · crash 72h
- [I/O, interrupts and DMA](02-computer-architecture/11-io-interrupts-dma.md) · **core** · crash 1w
- [Interconnects](02-computer-architecture/12-interconnects.md) · brief · crash 4w
- [Energy and power](02-computer-architecture/13-energy-and-power.md) · brief

### [Operating systems](03-os/README.md) — 3 core, 11 brief

- [OS basics](03-os/01-os-basics.md) · brief · crash 4w
- [Processes and threads](03-os/02-processes-and-threads.md) · brief · crash 4w
- [Scheduling](03-os/03-scheduling.md) · brief · crash 4w
- [Atomics and synchronisation](03-os/04-atomics-and-synchronization.md) · **core** · crash 1w
- [Deadlocks](03-os/05-deadlocks.md) · brief · crash 4w
- [Memory management](03-os/06-memory-management.md) · brief · crash 4w
- [Virtual memory](03-os/07-virtual-memory.md) · **core** · crash 1w
- [File systems and I/O](03-os/08-file-systems-and-io.md) · brief
- [Inter-process communication](03-os/09-ipc.md) · brief
- [Linux internals](03-os/10-linux-internals.md) · brief · crash 4w
- [Device drivers](03-os/11-device-drivers.md) · **core** · crash 1w
- [Real-time operating systems](03-os/12-rtos.md) · brief
- [Boot process](03-os/13-boot-process.md) · brief
- [Virtualisation](03-os/14-virtualization.md) · brief

### [Embedded architecture](04-embedded-architecture/README.md) — 0 core, 9 brief

- [MCUs, application processors and SoCs](04-embedded-architecture/01-mcu-mpu-soc.md) · brief
- [The Arm Cortex family](04-embedded-architecture/02-arm-cortex-family.md) · brief
- [Memory maps and on-chip buses](04-embedded-architecture/03-memory-map-and-buses.md) · brief
- [Interrupt controllers](04-embedded-architecture/04-interrupt-controllers.md) · brief
- [Memory protection and TrustZone](04-embedded-architecture/05-memory-protection-and-trustzone.md) · brief
- [Caches, DMA and coherence in SoCs](04-embedded-architecture/06-caches-dma-coherence.md) · brief · crash 4w
- [DSP extensions and fixed-point](04-embedded-architecture/07-dsp-and-fixed-point.md) · brief
- [Heterogeneous SoCs](04-embedded-architecture/08-heterogeneous-soc.md) · brief · crash 4w
- [FPGA fabric and embedded RISC-V](04-embedded-architecture/09-fpga-and-riscv.md) · brief

### [Embedded software](05-embedded-software/README.md) — 0 core, 5 brief

- [C for embedded](05-embedded-software/01-c-for-embedded.md) · brief · crash 4w
- [Register access and interrupt handlers](05-embedded-software/02-mmio-and-isrs.md) · brief
- [Startup code and linker scripts](05-embedded-software/03-startup-and-linker-scripts.md) · brief
- [Peripherals and protocols](05-embedded-software/04-peripherals-and-protocols.md) · brief
- [High-level synthesis](05-embedded-software/05-hls-programming.md) · brief

## Part B — Programming

### [C++](06-cpp/README.md) — 8 core, 9 brief

- [Language core](06-cpp/01-language-core.md) · brief · crash 4w
- [Error handling](06-cpp/02-error-handling.md) · brief · crash 4w
- [Classes and RAII](06-cpp/03-classes-and-raii.md) · **core** · crash 72h
- [Value categories and move semantics](06-cpp/04-value-categories-and-move.md) · **core** · crash 72h
- [Smart pointers and ownership](06-cpp/05-smart-pointers-and-ownership.md) · **core** · crash 72h
- [Object model and ABI](06-cpp/06-object-model-and-abi.md) · **core** · crash 1w
- [Lambdas and functional style](06-cpp/07-lambdas.md) · brief · crash 1w
- [Templates and generic code](06-cpp/08-templates-and-generic-code.md) · **core** · crash 1w
- [Compile-time programming](06-cpp/09-compile-time-programming.md) · brief · crash 4w
- [Memory model and atomics](06-cpp/10-memory-model-and-atomics.md) · **core** · crash 72h
- [Concurrency library](06-cpp/11-concurrency-library.md) · brief · crash 1w
- [STL internals](06-cpp/12-stl-internals.md) · **core** · crash 1w
- [Modern library types](06-cpp/13-modern-library.md) · brief · crash 4w
- [Undefined behaviour and performance](06-cpp/14-undefined-behaviour-and-performance.md) · **core** · crash 72h
- [Idioms](06-cpp/15-idioms.md) · brief · crash 4w
- [Coroutines and modules](06-cpp/16-coroutines-and-modules.md) · brief
- [What each standard added (C++11 → C++26)](06-cpp/17-standards-cpp11-to-cpp26.md) · brief · crash 4w

### [Data structures and algorithms](07-dsa/README.md) — 6 core, 9 brief

- [Complexity](07-dsa/01-complexity.md) · brief · crash 1w
- [Sorting and searching](07-dsa/02-sorting-and-searching.md) · brief · crash 1w
- [Recursion and backtracking](07-dsa/03-recursion-and-backtracking.md) · brief · crash 1w
- [Arrays, strings, two pointers and sliding window](07-dsa/04-arrays-strings-two-pointers.md) · **core** · crash 72h
- [Hashing](07-dsa/05-hashing.md) · brief · crash 1w
- [Linked lists](07-dsa/06-linked-lists.md) · brief · crash 1w
- [Stacks, queues and monotonic structures](07-dsa/07-stacks-and-queues.md) · brief · crash 1w
- [Trees and heaps](07-dsa/08-trees-and-heaps.md) · **core** · crash 1w
- [Tries and union-find](07-dsa/09-tries-and-union-find.md) · brief · crash 4w
- [Graphs](07-dsa/10-graphs.md) · **core** · crash 1w
- [Dynamic programming](07-dsa/11-dynamic-programming.md) · **core** · crash 1w
- [Greedy and intervals](07-dsa/12-greedy-and-intervals.md) · brief · crash 4w
- [Bit manipulation](07-dsa/13-bit-manipulation.md) · brief · crash 4w
- [Systems data structures](07-dsa/14-system-data-structures.md) · **core** · crash 1w
- [Patterns and top problems](07-dsa/15-patterns-and-top-problems.md) · **core** · crash 72h

### [Build systems and large codebases](08-build-and-codebases/README.md) — 3 core, 5 brief

- [Modern CMake](08-build-and-codebases/01-cmake.md) · brief · crash 4w
- [Compiler flags](08-build-and-codebases/02-compiler-flags.md) · brief · crash 4w
- [Building LLVM and MLIR](08-build-and-codebases/03-building-llvm-and-mlir.md) · **core** · crash 4w
- [Navigating large codebases](08-build-and-codebases/04-navigating-large-codebases.md) · brief · crash 4w
- [Git](08-build-and-codebases/05-git.md) · brief · crash 4w
- [Contributing upstream](08-build-and-codebases/06-contributing-upstream.md) · **core** · crash 4w
- [Python for engineers](08-build-and-codebases/07-python-for-engineers.md) · **core** · crash 1w
- [Getting hardware access](08-build-and-codebases/08-getting-hardware.md) · brief

### [Debugging and profiling](09-debugging-profiling/README.md) — 4 core, 5 brief

- [gdb](09-debugging-profiling/01-gdb.md) · **core** · crash 1w
- [Sanitizers](09-debugging-profiling/02-sanitizers.md) · brief · crash 1w
- [Valgrind](09-debugging-profiling/03-valgrind.md) · brief
- [perf and profiling](09-debugging-profiling/04-perf-and-profiling.md) · **core** · crash 1w
- [Core dumps](09-debugging-profiling/05-core-dumps.md) · brief · crash 4w
- [Embedded debugging](09-debugging-profiling/06-embedded-debugging.md) · brief
- [Debugging compilers](09-debugging-profiling/07-compiler-debugging.md) · **core** · crash 4w
- [Debugging accelerators](09-debugging-profiling/08-accelerator-debugging.md) · **core** · crash 4w
- [Other tools](09-debugging-profiling/09-other-tools.md) · brief · crash 4w

## Part C — The ML domain

### [Deep learning fundamentals](10-dl-fundamentals/README.md) — 7 core, 6 brief

- [How neural networks learn](10-dl-fundamentals/01-how-networks-learn.md) · **core** · crash 1w
- [Layers and operators](10-dl-fundamentals/02-layers-and-ops.md) · brief · crash 1w
- [Convolutional networks](10-dl-fundamentals/03-cnns.md) · brief · crash 4w
- [Transformers](10-dl-fundamentals/04-transformers.md) · **core** · crash 72h
- [Model graphs and export](10-dl-fundamentals/05-model-graphs-and-export.md) · brief · crash 4w
- [Number formats](10-dl-fundamentals/06-number-formats.md) · **core** · crash 72h
- [Quantisation](10-dl-fundamentals/07-quantization.md) · **core** · crash 1w
- [Training vs inference](10-dl-fundamentals/08-training-vs-inference.md) · brief · crash 4w
- [LLM inference](10-dl-fundamentals/09-llm-inference.md) · **core** · crash 72h
- [LLM serving systems](10-dl-fundamentals/10-llm-serving-systems.md) · **core** · crash 1w
- [Sparsity and mixture of experts](10-dl-fundamentals/11-sparsity-and-moe.md) · brief · crash 4w
- [Distributed execution and collectives](10-dl-fundamentals/12-distributed-and-collectives.md) · **core** · crash 1w
- [Networking for AI clusters](10-dl-fundamentals/13-networking-for-ai.md) · brief · crash 4w

### [Accelerators and NPUs](11-accelerators/README.md) — 5 core, 3 brief

- [Why accelerators](11-accelerators/01-why-accelerators.md) · brief · crash 1w
- [Dataflow taxonomy](11-accelerators/02-dataflow-taxonomy.md) · **core** · crash 1w
- [GPU architecture](11-accelerators/03-gpu-architecture.md) · **core** · crash 72h
- [AI Engine architecture](11-accelerators/04-aie-architecture.md) · **core** · crash 72h
- [The XDNA NPU](11-accelerators/05-xdna-npu.md) · **core** · crash 1w
- [TPUs and systolic arrays](11-accelerators/06-tpu-and-systolic-arrays.md) · **core** · crash 1w
- [Scratchpads vs caches](11-accelerators/07-scratchpads-vs-caches.md) · brief · crash 4w
- [Scale-up and scale-out](11-accelerators/08-scale-up-and-scale-out.md) · brief · crash 4w

### [Parallel programming](12-parallel-programming/README.md) — 4 core, 3 brief

- [Parallel programming models](12-parallel-programming/01-models-overview.md) · brief · crash 1w
- [CPU parallelism](12-parallel-programming/02-cpu-parallelism.md) · brief · crash 4w
- [CUDA basics](12-parallel-programming/03-cuda-basics.md) · **core** · crash 72h
- [CUDA patterns](12-parallel-programming/04-cuda-patterns.md) · **core** · crash 1w
- [Triton](12-parallel-programming/05-triton.md) · **core** · crash 72h
- [HIP and ROCm](12-parallel-programming/06-hip-and-rocm.md) · brief · crash 4w
- [Programming the AI Engine](12-parallel-programming/07-aie-programming.md) · **core** · crash 1w

### [Compilers](13-compilers/README.md) — 10 core, 5 brief

- [Compiler pipeline and LLVM IR](13-compilers/01-pipeline-and-llvm-ir.md) · **core** · crash 1w
- [Front ends](13-compilers/02-frontend.md) · brief
- [IR design](13-compilers/03-ir-design.md) · brief · crash 4w
- [Control flow graphs and SSA](13-compilers/04-cfg-and-ssa.md) · **core** · crash 72h
- [Dataflow analysis](13-compilers/05-dataflow-analysis.md) · **core** · crash 1w
- [Graph algorithms for compilers](13-compilers/06-graph-algorithms-for-compilers.md) · **core** · crash 1w
- [Scalar optimisations](13-compilers/07-scalar-optimizations.md) · **core** · crash 1w
- [Loop analysis and dependence](13-compilers/08-loop-analysis-and-dependence.md) · **core** · crash 1w
- [Loop transformations](13-compilers/09-loop-transformations.md) · **core** · crash 1w
- [Vectorisation](13-compilers/10-vectorization.md) · brief · crash 4w
- [Instruction selection](13-compilers/11-instruction-selection.md) · brief · crash 4w
- [Instruction scheduling](13-compilers/12-instruction-scheduling.md) · **core** · crash 1w
- [Register allocation](13-compilers/13-register-allocation.md) · **core** · crash 1w
- [LLVM in practice](13-compilers/14-llvm-in-practice.md) · **core** · crash 4w
- [JIT and AOT compilation](13-compilers/15-jit-and-aot.md) · brief

### [MLIR and ML compilers](14-mlir-ml-compilers/README.md) — 8 core, 7 brief

- [MLIR core concepts](14-mlir-ml-compilers/01-mlir-core.md) · **core** · crash 72h
- [A tour of dialects](14-mlir-ml-compilers/02-dialects-tour.md) · brief · crash 1w
- [ODS, interfaces and traits](14-mlir-ml-compilers/03-ods-interfaces-traits.md) · brief · crash 4w
- [Rewriting and dialect conversion](14-mlir-ml-compilers/04-rewriting-and-conversion.md) · **core** · crash 1w
- [The lowering pipeline](14-mlir-ml-compilers/05-lowering-pipeline.md) · **core** · crash 72h
- [Bufferization](14-mlir-ml-compilers/06-bufferization.md) · **core** · crash 1w
- [Tiling and fusion in MLIR](14-mlir-ml-compilers/07-tiling-and-fusion-in-mlir.md) · **core** · crash 1w
- [Graph-level optimisations](14-mlir-ml-compilers/08-graph-level-optimizations.md) · **core** · crash 1w
- [MLIR-AIE, IRON and AIR](14-mlir-ml-compilers/09-mlir-aie-iron-air.md) · **core** · crash 72h
- [PyTorch 2 compilation](14-mlir-ml-compilers/10-pytorch2-compile.md) · **core** · crash 1w
- [The Triton compiler](14-mlir-ml-compilers/11-triton-compiler.md) · brief · crash 4w
- [IREE, XLA and TVM](14-mlir-ml-compilers/12-iree-xla-tvm.md) · brief · crash 4w
- [Dynamic shapes](14-mlir-ml-compilers/13-dynamic-shapes.md) · brief · crash 4w
- [Lowering quantised models](14-mlir-ml-compilers/14-quantization-lowering.md) · brief · crash 4w
- [Data tiling and microkernels](14-mlir-ml-compilers/15-data-tiling-and-ukernels.md) · brief

### [Kernels and HPC](15-kernels-hpc/README.md) — 8 core, 4 brief

- [The optimisation method](15-kernels-hpc/01-optimization-method.md) · **core** · crash 72h
- [Tiling and blocking for kernels](15-kernels-hpc/02-tiling-and-blocking.md) · **core** · crash 1w
- [Vectorisation and register blocking](15-kernels-hpc/03-vectorization-and-registers.md) · **core** · crash 1w
- [Data movement and double buffering](15-kernels-hpc/04-data-movement.md) · **core** · crash 72h
- [Elementwise ops and fusion](15-kernels-hpc/05-elementwise-and-fusion.md) · brief · crash 4w
- [Reductions and softmax](15-kernels-hpc/06-reductions-and-softmax.md) · **core** · crash 72h
- [LayerNorm and RMSNorm](15-kernels-hpc/07-normalization.md) · brief · crash 4w
- [Convolution kernels](15-kernels-hpc/08-convolution.md) · brief · crash 4w
- [Attention and FlashAttention](15-kernels-hpc/09-attention-and-flashattention.md) · **core** · crash 72h
- [Quantised kernels](15-kernels-hpc/10-quantized-kernels.md) · **core** · crash 1w
- [Autotuning](15-kernels-hpc/11-autotuning.md) · brief · crash 4w
- [GEMM from naive to peak (capstone)](15-kernels-hpc/12-gemm-naive-to-peak.md) · **core** · crash 72h

### [Production engineering](16-production-engineering/README.md) — 2 core, 6 brief

- [Testing compilers](16-production-engineering/01-compiler-testing.md) · **core** · crash 4w
- [Numerical validation](16-production-engineering/02-numerical-validation.md) · **core** · crash 1w
- [Performance regression testing](16-production-engineering/03-performance-regression.md) · brief · crash 4w
- [Code review](16-production-engineering/04-code-review.md) · brief
- [Runbook: bringing up a new op](16-production-engineering/05-runbook-new-op.md) · brief · crash 4w
- [Runbook: triaging a miscompile](16-production-engineering/06-runbook-miscompile.md) · brief · crash 4w
- [Runbook: triaging a slow kernel](16-production-engineering/07-runbook-slow-kernel.md) · brief · crash 4w
- [Runbook: debugging an NPU hang](16-production-engineering/08-runbook-npu-hang.md) · brief · crash 4w

## Part D — Career

### [Industry landscape](17-industry-landscape/README.md) — 0 core, 3 brief

- [Hardware map](17-industry-landscape/01-hardware-map.md) · brief · crash 1w
- [Software stacks](17-industry-landscape/02-software-stacks.md) · brief · crash 4w
- [Trends](17-industry-landscape/03-trends.md) · brief · crash 4w

### [Interview preparation](18-interview/README.md) — 4 core, 4 brief

- [Coding rounds](18-interview/01-coding-rounds.md) · **core** · crash 72h
- [C++ question bank](18-interview/02-cpp-question-bank.md) · brief · crash 1w
- [Python question bank](18-interview/03-python-question-bank.md) · brief · crash 4w
- [Systems coding bank](18-interview/04-systems-coding-bank.md) · **core** · crash 1w
- [Design rounds with rubrics](18-interview/05-design-rounds.md) · **core** · crash 72h
- [Behavioural and seniority signals](18-interview/06-behavioural-and-seniority.md) · **core** · crash 72h
- [Leveling](18-interview/07-leveling.md) · brief · crash 4w
- [Questions to ask](18-interview/08-questions-to-ask.md) · brief · crash 72h

### [Effective prompting](19-effective-prompting/README.md) — 0 core, 1 brief

- [Effective prompting](19-effective-prompting/01-effective-prompting.md) · brief

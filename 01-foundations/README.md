# Foundations

Part A — The machine · home of: floating point, tensor layout, linear algebra, compile and link

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [Number systems](01-number-systems.md) | brief | 4w | binary, hex, two's complement, overflow, bit operations, fixed-point notation (Qm.n) |
| 02 | [Digital logic](02-digital-logic.md) | brief | none | gates, flip-flops, clocks, finite state machines, combinational vs sequential, timing basics |
| 03 | [The C language](03-c-language.md) | brief | 4w | types, pointers, arrays, structs, memory layout, storage duration, preprocessor |
| 04 | [Compiling and linking](04-compile-and-link.md) | brief | 4w | preprocess → compile → assemble → link, object files, symbols, relocations, static vs shared libraries, visibility, loader basics |
| 05 | [Reading assembly](05-reading-assembly.md) | brief | 4w | x86-64 and AArch64 registers and common instructions, calling conventions, stack frames, reading compiler output in Compiler Explorer |
| 06 | [Linear algebra and calculus](06-linear-algebra-and-calculus.md) | core | 1w | vectors, matrices, GEMM and its 2·M·N·K FLOPs, transpose, norms, derivatives, chain rule, gradients |
| 07 | [Tensors and memory layouts](07-tensors-and-layouts.md) | core | 1w | shape, rank, strides, row- vs column-major, NCHW vs NHWC, blocked layouts, views, broadcasting |
| 08 | [Numerics and floating point](08-numerics.md) | core | 1w | IEEE-754, rounding modes, denormals, NaN/Inf, FMA, catastrophic cancellation, why accumulation order matters, ULP |
| 09 | [Probability and statistics](09-probability-and-stats.md) | brief | none | mean and variance, distributions, softmax as a distribution, measurement noise and confidence intervals for benchmarks |
| 10 | [Linux shell and environment](10-linux-shell.md) | brief | 4w | bash, pipes and redirection, environment variables, ssh, tmux, Docker basics, remote development |

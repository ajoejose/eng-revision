# Production engineering

Part C — The ML domain · home of: testing, numerical validation, runbooks

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [Testing compilers](01-compiler-testing.md) | core | 4w | lit and FileCheck, differential testing, fuzzing, llvm-reduce, mlir-reduce, creduce |
| 02 | [Numerical validation](02-numerical-validation.md) | core | 1w | golden references, rtol/atol vs ULP, tolerance growth with K for bf16/fp8, NaN and denormal cases, bit-exact int8 |
| 03 | [Performance regression testing](03-performance-regression.md) | brief | 4w | warmup, variance, pinning, CI gates, comparing traces |
| 04 | [Code review](04-code-review.md) | brief | none | reviewer checklist, RFCs, PR norms |
| 05 | [Runbook: bringing up a new op](05-runbook-new-op.md) | brief | 4w | ONNX op → MLIR → AIE kernel → runtime → validation |
| 06 | [Runbook: triaging a miscompile](06-runbook-miscompile.md) | brief | 4w | reduce, bisect passes, bisect commits |
| 07 | [Runbook: triaging a slow kernel](07-runbook-slow-kernel.md) | brief | 4w | roofline position, counters, traces |
| 08 | [Runbook: debugging an NPU hang](08-runbook-npu-hang.md) | brief | 4w | lock deadlocks, DMA descriptor errors, traces |

# Lab: GEMM on the CPU

The start of the repo-wide GEMM thread ([plan, section 5](../../PLAN.md)).

```bash
cd labs && cmake -B build && cmake --build build && ctest --test-dir build
./build/gemm/gemm_bench          # N = 1024
```

Tasks:
1. Record naive and tiled GFLOP/s on your machine.
2. Look up (or measure) your machine's peak FP32 FLOP/s and DRAM bandwidth; compute the ridge point.
3. Place both versions on the roofline ([performance models](../../02-computer-architecture/10-performance-models.md)). Which is memory-bound?
4. Try tile sizes 16, 32, 64, 128. Explain the trend using AI ≈ T/4 and your cache sizes.

**Sample result** (cloud build machine, N = 1024): naive 0.25 GFLOP/s, tiled (T = 64) 19.8 GFLOP/s, a 78× speed-up for the same FLOPs.
The naive loop is far below even the bandwidth slope: walking B down a column with a power-of-two stride (4 KB) maps every access to the same few cache sets, so almost every load misses. Try N = 1000 and compare — then explain the difference.

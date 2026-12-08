# 4-week path (alongside a full-time job, ~1.5 h on weekdays, ~3 h on weekends)

Generate your book: `python3 tools/build_crash.py --path 4w --role <your role>`.

**Every weekday (≈ 1.5 h)**
1. 15 min — Anki due cards (`tools/to_anki.py` export).
2. 15 min — `python3 tools/quiz.py` (3 pages from 3 different sections, weakest first).
3. 45 min — the week's focus below: test yourself on a page first, then read it.
4. 15 min — one timed DSA problem (mixed patterns, not the topic of the day).

**Weekends (≈ 3 h):** one mock interview (coding or design), one GPU drill, one spoken project story recorded and replayed.

| Week | Focus |
|---|---|
| 1 | Interview section, project stories, C++ core, architecture (caches, roofline, SIMD) |
| 2 | Accelerators, parallel programming (CUDA, Triton), DL fundamentals, LLM inference and serving |
| 3 | Compilers (SSA, dataflow, loop transformations, scheduling, register allocation), MLIR pipeline |
| 4 | Kernels end to end, OS essentials (sync, virtual memory, drivers), production engineering; last 2 days = night-before mode |

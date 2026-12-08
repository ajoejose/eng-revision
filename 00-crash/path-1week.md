# 1-week path (7 days × 1–2 hours)

Generate your book first: `python3 tools/build_crash.py --path 1w --role <your role>`.
Every day: 10-minute quiz on yesterday's misses, then the day's block, then **one** timed DSA problem.

| Day | Focus |
|---|---|
| 1 | Project stories out loud + "explain XDNA end to end" · company track page |
| 2 | C++: move, RAII and lifetime, memory model, UB, templates · C++ questions from top-20 |
| 3 | Architecture + accelerators: caches, roofline, GPU vs TPU vs AIE · napkin math 1–4 |
| 4 | DL + LLM inference: transformers, number formats, quantisation, prefill vs decode, KV cache · napkin math 5–8 |
| 5 | Kernels: optimisation method, data movement, softmax, FlashAttention, GEMM ladder |
| 6 | Compilers + MLIR: SSA, passes, lowering pipeline, bufferisation, fusion, Triton/Inductor/XLA · one mock design round |
| 7 | numbers.md blank-recall, top-20 out loud, [night-before](night-before.md). No new material. |

Days 4 and 5 come in this order because FlashAttention needs both transformers and data movement.
**Swap for your role:** compiler roles swap day 5 and day 6 depth; runtime roles replace part of day 5 with [device drivers](../03-os/11-device-drivers.md) and [LLM serving](../10-dl-fundamentals/10-llm-serving-systems.md).

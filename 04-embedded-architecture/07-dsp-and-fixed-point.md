---
title: "DSP extensions and fixed-point"
tier: brief
crash: none
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# DSP extensions and fixed-point

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** Cortex-M DSP extension, Helium/MVE (Armv8.1-M only), fixed-point arithmetic, saturation, CMSIS-DSP/CMSIS-NN

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Cortex-M4/M7/M33 add a **DSP extension**: SIMD on packed 8/16-bit values, saturating arithmetic, single-cycle MAC.
- **Helium (MVE)**, only on Armv8.1-M cores (M55, M85, M52), adds 128-bit vectors for ML and DSP.
- Without an FPU (or for speed), use **fixed point**: integers with an implied binary point (Q15, Q31), with rounding and **saturation**.
- **CMSIS-DSP** and **CMSIS-NN** provide optimised kernels (filters, FFT, int8 conv and GEMM) for Cortex-M.
- int8 quantised networks on MCUs use the same scale and zero-point math as on NPUs.

**Must-know numbers and formulas**
- Q15 range −1 … 1 − 2⁻¹⁵; Q15 × Q15 = Q30, shift right 15 (with rounding) to return to Q15.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why saturate instead of wrap?* — In signal processing and ML, wrapping turns a large positive value into a large negative one; clamping gives a much smaller error.
2. *What does Helium add over the DSP extension?* — Real 128-bit vector registers and instructions (int8/16/32, fp16/32), giving several times the ML throughput on Cortex-M.
3. *How is int8 inference done on an MCU?* — CMSIS-NN int8 kernels with per-channel scales and requantisation, using DSP or Helium SIMD.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
TODO

## Mental model
TODO (one analogy + one diagram + where the analogy breaks)

## Core concepts
TODO

## In my work
TODO (public sources only. Prompts: why does XDNA do it this way? what breaks if…? why does NVIDIA differ?)

## Across the industry
TODO (one comparison table)

## Gotchas
TODO

## Recall
- Q:: What does SMLAD do? ;; A:: Dual 16-bit multiply with accumulate into 32 bits (DSP extension).
- Q:: Which architecture version introduced Helium? ;; A:: Armv8.1-M.
- Q:: What library gives int8 NN kernels for Cortex-M? ;; A:: CMSIS-NN.
- Q:: Q31 representation? ;; A:: 32-bit signed integer scaled by 2³¹.
- Q:: Why fixed point on MCUs? ;; A:: No or slow FPU, and integer math is cheaper in energy and cycles.

## You can now…
- [ ] TODO

## References
TODO

---
title: "DSP extensions and fixed-point"
tier: brief
crash: none
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# DSP extensions and fixed-point

> **Prereqs:** [number systems](../01-foundations/01-number-systems.md), [Arm Cortex family](02-arm-cortex-family.md) · **Home of:** DSP extensions and fixed-point arithmetic · **Used by:** [quantisation](../10-dl-fundamentals/07-quantization.md), [quantised kernels](../15-kernels-hpc/10-quantized-kernels.md)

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
Audio, sensor, motor-control and small ML workloads run on microcontrollers without big FPUs or accelerators. DSP instructions and fixed-point arithmetic deliver several times the throughput of plain C on the same core, using the same ideas as int8 NPUs.

## Mental model
```
Q15 × Q15 → Q30 (in 32-bit) → round → >> 15 → saturate → Q15
SIMD within a register: one 32-bit register = two int16 or four int8 lanes
SMLAD: acc += a.lo*b.lo + a.hi*b.hi   (dual 16-bit MAC in one cycle)
```

## Core concepts
- **Cortex-M DSP extension** (M4, M7, M33, M35P): packed SIMD (`SADD16`, `UADD8`), dual MACs (`SMLAD`, `SMUAD`), saturating ops (`QADD`, `SSAT`, `USAT`), single-cycle 32×32 MAC (`SMLAL`).
- **Helium / MVE** (Armv8.1-M: M55, M85, M52): 128-bit vectors (8×int16, 16×int8, 4×FP32, FP16) with beat-wise execution, predication and loop tails; several times faster ML/DSP than the DSP extension.
- **FPU**: single-precision on M4F/M33; double on some M7s; still, fixed point often wins on energy and determinism.
- **Fixed-point rules**: choose Q format from value range; widen before multiply; round (add half LSB) before shifting; saturate on narrowing; track scale through every operation (like quantisation scales).
- **CMSIS-DSP**: filters (FIR, IIR biquad), FFT, matrix ops, statistics, in Q7/Q15/Q31/F32 variants.
- **CMSIS-NN**: int8/int16 conv, depthwise conv, fully connected, pooling, softmax, following TFLite Micro's quantisation spec (per-channel scales, requant with multiplier + shift).
- **Micro NPUs**: Arm Ethos-U55/U65/U85 attached to Cortex-M, compiled with Vela from TFLite models.

## In my work
The int8 pipeline on an MCU with CMSIS-NN (int32 accumulate, multiplier + shift requantisation, saturation to int8) is exactly what AIE-ML kernels do with wider vectors and shift-round-saturate instructions. Fixed-point reasoning (ranges, shifts, overflow) carries over directly from embedded work to NPU kernels.

## Across the industry
| Platform | DSP/ML acceleration |
|---|---|
| Cortex-M4/M7/M33 | DSP extension + CMSIS-DSP/NN |
| Cortex-M55/M85 | Helium + Ethos-U |
| TI C6000, Cadence Tensilica, CEVA | VLIW DSPs for audio/vision/baseband |
| AMD AIE | VLIW SIMD tiles (DSP-style, scaled up) |

## Gotchas
- Q-format mismatch (adding Q15 to Q14 without alignment) gives silently wrong results.
- Saturation hides overflow: outputs look plausible but clipped; check ranges.
- Compilers rarely emit DSP-extension instructions from plain C; use CMSIS intrinsics or libraries.

## Recall
- Q:: What does SMLAD do? ;; A:: Dual 16-bit multiply with accumulate into 32 bits (DSP extension).
- Q:: Which architecture version introduced Helium? ;; A:: Armv8.1-M.
- Q:: What library gives int8 NN kernels for Cortex-M? ;; A:: CMSIS-NN.
- Q:: Q31 representation? ;; A:: 32-bit signed integer scaled by 2³¹.
- Q:: Why fixed point on MCUs? ;; A:: No or slow FPU, and integer math is cheaper in energy and cycles.

## You can now…
- [ ] Do Q15 multiply-accumulate with rounding and saturation
- [ ] Compare the DSP extension and Helium
- [ ] Map CMSIS-NN's int8 pipeline to an NPU's quantised kernel

## References
- Arm CMSIS-DSP and CMSIS-NN documentation
- Arm Helium (MVE) programmer's guide
- Arm Ethos-U and Vela compiler documentation

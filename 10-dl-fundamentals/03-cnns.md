---
title: "Convolutional networks"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Convolutional networks

> **Prereqs:** [layers and ops](02-layers-and-ops.md) · **Home of:** CNNs · **Used by:** [convolution kernels](../15-kernels-hpc/08-convolution.md), [sparsity and MoE](11-sparsity-and-moe.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **convolution** slides small filters over the input, sharing weights across positions; output channels = number of filters.
- Cost: 2 × N × H_out × W_out × C_out × C_in × K_h × K_w FLOPs.
- **Pooling** downsamples; **stride** and **padding** control output size.
- **Depthwise** (one filter per channel) + **pointwise** (1×1) convolutions cut FLOPs heavily (MobileNet) but are more memory-bound.
- The **receptive field** grows with depth; CNNs remain common in vision and on edge NPUs.

**Must-know numbers and formulas**
- Output size = (in + 2·pad − kernel) / stride + 1.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why are depthwise-separable convolutions efficient?* — They split spatial filtering (per channel) from channel mixing (1×1), cutting FLOPs and parameters by roughly the kernel area.
2. *How is a convolution turned into a GEMM?* — im2col unrolls each receptive-field patch into a column so the convolution becomes a matrix multiply with the filters.
3. *Why are depthwise convs hard on accelerators?* — Low arithmetic intensity and little reuse across channels, so they're memory-bound and underuse matrix units.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Convolutional networks made deep learning work for vision and still dominate on-device vision, audio front ends and many edge NPU workloads (detection, segmentation, super-resolution, camera pipelines). NPU benchmarks and customer models are full of them.

## Mental model
A small filter slides over the image; the same weights are reused at every position (weight sharing), so the layer detects a pattern anywhere. Stacking layers grows what each output "sees" (receptive field).
```
input H×W×C_in  ─ conv K×K, C_out filters ─▶  H_out×W_out×C_out
each output = dot product of a K×K×C_in patch with one filter
```

## Core concepts
- **Output size**: H_out = ⌊(H + 2·pad − dilation·(K − 1) − 1)/stride⌋ + 1 (without dilation: (H + 2·pad − K)/stride + 1).
- **FLOPs**: 2 · N · H_out · W_out · C_out · C_in · K_h · K_w. **Params**: C_out · C_in · K_h · K_w (+ C_out bias).
- **Pooling**: max/average over windows; global average pooling before the classifier.
- **Variants**:
  - **1×1 (pointwise)**: per-pixel linear layer across channels (a GEMM).
  - **Depthwise**: one K×K filter per channel (groups = C); FLOPs / C_out of a dense conv.
  - **Depthwise separable** (MobileNet): depthwise + pointwise ≈ 8–9× fewer FLOPs than dense 3×3, but lower arithmetic intensity.
  - **Grouped**, **dilated** (bigger receptive field, same params), **transposed** (upsampling).
- **Normalisation and activation**: Conv → BatchNorm → ReLU; at inference BN folds into the conv's weights and bias.
- **Architectures**: ResNet (residual connections), MobileNet/EfficientNet (efficient blocks), YOLO-family (detection), U-Net (segmentation); ConvNeXt shows modernised CNNs match ViTs on many tasks.
- **Receptive field**: grows by (K − 1)·(product of earlier strides) per layer.

## In my work
CNNs are the classic NPU workload: dense convolutions map well to the AIE-ML array, while depthwise layers, odd strides and small spatial sizes late in the network are where utilisation drops. Fusing Conv + folded BN + ReLU + requant into one kernel per layer is standard.

## Across the industry
| Model family | NPU behaviour |
|---|---|
| ResNet-50 | dense 3×3/1×1 convs; high utilisation; classic benchmark |
| MobileNet / EfficientNet | depthwise-heavy; memory-bound layers dominate |
| YOLO | mix of convs, upsampling, concat; post-processing on CPU |
| ViT | attention + MLP instead of conv |

## Gotchas
- PyTorch default layout is NCHW; most accelerators prefer NHWC; conversions cost time.
- "Same" padding with even kernel sizes is asymmetric; frameworks differ.
- FLOP counts in papers sometimes count MACs, not FLOPs (factor of 2).

## Recall
- Q:: Output size formula? ;; A:: (in + 2·pad − kernel) / stride + 1.
- Q:: What is a 1×1 convolution? ;; A:: A per-pixel linear layer across channels.
- Q:: What does pooling do? ;; A:: Downsamples by taking max or average over windows.
- Q:: What is weight sharing in CNNs? ;; A:: The same filter is applied at every position.
- Q:: What is the receptive field? ;; A:: The input region that influences one output value.

## You can now…
- [ ] Compute output size, FLOPs and params of a conv layer
- [ ] Explain depthwise separable convolutions and their efficiency trade-off
- [ ] Fold BatchNorm into a preceding convolution

## References
- Stanford CS231n notes: Convolutional Neural Networks
- Howard et al., MobileNets (2017)
- He et al., Deep Residual Learning (ResNet, 2015)

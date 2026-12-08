# Deep learning fundamentals

Part C — The ML domain · home of: number formats, quantization, collectives, LLM inference

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [How neural networks learn](01-how-networks-learn.md) | core | 1w | forward pass, loss, backpropagation as the chain rule, optimisers (SGD, Adam), autograd |
| 02 | [Layers and operators](02-layers-and-ops.md) | brief | 1w | linear, conv, norm, activation, attention ops and their FLOP and byte profiles |
| 03 | [Convolutional networks](03-cnns.md) | brief | 4w | convolution, pooling, depthwise and pointwise, receptive field |
| 04 | [Transformers](04-transformers.md) | core | 72h | attention, MHA/GQA/MQA/MLA, positional encodings, FFN, KV cache origin |
| 05 | [Model graphs and export](05-model-graphs-and-export.md) | brief | 4w | ONNX, FX graphs, torch.export and core ATen |
| 06 | [Number formats](06-number-formats.md) | core | 72h | FP32, TF32 (a compute mode), FP16, BF16, FP8 (E4M3/E5M2; OCP vs FNUZ), MX formats (E8M0 scale per 32), NVFP4 (E4M3 scale per 16), INT8, INT4; timeline |
| 07 | [Quantisation](07-quantization.md) | core | 1w | symmetric vs asymmetric, per-tensor/channel/group, scales and zero points, PTQ vs QAT, GPTQ, AWQ, SmoothQuant |
| 08 | [Training vs inference](08-training-vs-inference.md) | brief | 4w | memory for activations and optimiser state, mixed precision, why inference differs |
| 09 | [LLM inference](09-llm-inference.md) | core | 72h | prefill (compute-bound) vs decode (memory-bound at small batch), KV cache size, batching, speculative decoding |
| 10 | [LLM serving systems](10-llm-serving-systems.md) | core | 1w | continuous batching, paged attention, chunked prefill, prefix caching, prefill/decode disaggregation; vLLM, SGLang, TensorRT-LLM internals |
| 11 | [Sparsity and mixture of experts](11-sparsity-and-moe.md) | brief | 4w | structured vs unstructured sparsity, MoE routing, expert parallelism |
| 12 | [Distributed execution and collectives](12-distributed-and-collectives.md) | core | 1w | data/tensor/pipeline/expert/context parallelism, ZeRO/FSDP, all-reduce and friends, ring vs tree, overlap |
| 13 | [Networking for AI clusters](13-networking-for-ai.md) | brief | 4w | TCP vs RDMA, InfiniBand vs RoCE, NCCL topology awareness, scale-up vs scale-out fabrics |

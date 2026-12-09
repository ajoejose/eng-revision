---
title: "Probability and statistics"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Probability and statistics

> **Prereqs:** [linear algebra and calculus](06-linear-algebra-and-calculus.md) · **Home of:** probability and statistics essentials · **Used by:** [performance regression](../16-production-engineering/03-performance-regression.md), [LLM inference](../10-dl-fundamentals/09-llm-inference.md), [numerics](08-numerics.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Mean** is the average; **variance** the average squared deviation; **standard deviation** its square root.
- Softmax turns scores into a **probability distribution**: non-negative and summing to 1.
- Common distributions: normal (weights init, noise), uniform, categorical (token sampling).
- Benchmarks are noisy: report **median** (robust to outliers), spread, and run count; use enough runs to separate real changes from noise.
- Sampling from a model: temperature scales logits before softmax; top-k / top-p restrict the candidate set.

**Must-know numbers and formulas**
- 95% interval of the mean ≈ mean ± 1.96 × σ/√n (for large n).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why report the median for benchmark times?* — Timing distributions are skewed by outliers (interrupts, cache misses); the median is robust to them.
2. *What does temperature do in sampling?* — Divides logits before softmax: < 1 sharpens the distribution, > 1 flattens it.
3. *How do you tell if a 2% speed-up is real?* — Repeat runs, check that the difference exceeds the run-to-run variation (confidence intervals don't overlap), and control clocks and noise.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Two everyday uses: models output probability distributions (softmax, sampling), and every benchmark is a noisy measurement. Without basic statistics you can't tell a real 3% speed-up from noise, or explain temperature and top-p sampling.

## Mental model
A measurement = true value + noise. Repeat it n times: the **mean** estimates the true value, the **standard deviation** describes the noise, and the uncertainty of the mean shrinks as 1/√n.
```
runs (ms): 10.1 10.3 10.0 14.9 10.2      mean 11.1 (pulled by the outlier)   median 10.2 (robust)
```

## Core concepts
- **Mean** μ = Σx/n; **variance** σ² = Σ(x − μ)²/n (sample variance divides by n − 1); **standard deviation** σ; **median** and **percentiles** (p50, p90, p99) for skewed data such as latencies.
- **Standard error** of the mean = σ/√n; 95% confidence interval ≈ mean ± 1.96·σ/√n (large n; use the t-distribution for small n).
- **Comparing two versions**: if confidence intervals don't overlap, the difference is likely real; for skewed data use non-parametric tests (Mann–Whitney U) or bootstrap the median.
- **Distributions**: uniform, normal (CLT: means of many samples are ~normal), categorical (token choice), Bernoulli/binomial (pass/fail rates), log-normal (latencies often).
- **Expectation and variance rules**: E[aX + b] = aE[X] + b; Var(aX) = a²Var(X); variances of independent variables add (why summing many FP rounding errors grows like √n).
- **Softmax**: p_i = exp(z_i) / Σ exp(z_j); invariant to adding a constant to all z (subtract the max for stability); cross-entropy loss = −log p_correct.
- **Sampling**: temperature T divides logits (T → 0 approaches greedy argmax, T > 1 flattens); **top-k** keeps the k most likely tokens; **top-p** (nucleus) keeps the smallest set with cumulative probability ≥ p; then renormalise and sample.
- **Bayes' rule**: P(A|B) = P(B|A)·P(A)/P(B) (base rates, e.g. false alarms from a noisy regression detector).

## In my work
Benchmarking NPU kernels: run warm-ups, take ≥10 measurements, report median with p10/p90, and only claim a speed-up when it exceeds the run-to-run spread. Numerical validation also uses statistics: comparing NPU outputs to a reference by error distributions (max abs error, mean error, cosine similarity), not just a single max.

## Across the industry
| Use | Statistic |
|---|---|
| Latency SLOs | p50/p95/p99 |
| Benchmark regressions | median + spread, Mann–Whitney, bootstrap |
| A/B tests | confidence intervals, significance |
| LLM decoding | softmax, temperature, top-k/top-p |

## Gotchas
- Means of latencies hide tail behaviour; report percentiles.
- Two runs aren't enough to claim anything.
- Correlated runs (same thermal state, same cache) understate real variance.

## Recall
- Q:: Define variance. ;; A:: The mean of squared deviations from the mean.
- Q:: What does softmax output? ;; A:: A probability distribution over classes or tokens.
- Q:: Mean vs median robustness? ;; A:: The median is robust to outliers; the mean isn't.
- Q:: What is top-p (nucleus) sampling? ;; A:: Sampling from the smallest set of tokens whose probabilities sum to at least p.
- Q:: How does the standard error shrink with more runs? ;; A:: As 1/√n.

## You can now…
- [ ] Compute mean, median, standard deviation and a 95% CI for a benchmark
- [ ] Decide whether a performance change is significant
- [ ] Explain softmax, temperature, top-k and top-p sampling

## References
- Blitzstein and Hwang, *Introduction to Probability*
- Georges et al., Statistically Rigorous Java Performance Evaluation (OOPSLA 2007)
- Holtzman et al., The Curious Case of Neural Text Degeneration (nucleus sampling, 2020)

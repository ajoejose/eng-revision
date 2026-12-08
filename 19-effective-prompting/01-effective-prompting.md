---
title: "Effective prompting"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Effective prompting

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** 7 principles, copy-paste templates for engineering work, verifying AI output

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Be specific about the goal** and what 'done' looks like.
- **Give context**: code, errors, versions, hardware, constraints. The model only knows what you tell it.
- **State constraints** (C++ standard, no exceptions, performance target) and **show one example** when format matters.
- For hard problems ask for a **plan first**, then the implementation; **iterate** with specific feedback; one clear ask per prompt.
- **Verify everything**: compile, test, benchmark and check docs; AI can invent APIs, flags and MLIR ops. Never paste proprietary code into unapproved tools.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Weak vs strong prompt for a kernel question?* — Weak: 'make this faster'. Strong: 'This int8 GEMM (code below) runs at 30% of peak on [hardware]; profile shows memory stalls; suggest changes to tiling and data movement, keeping C++17 and no dynamic allocation.'
2. *How do you use AI to find gaps in your understanding?* — Ask it to quiz you on a topic at interview level, answer without notes, then ask it to explain what you missed.
3. *Biggest risk when using AI for compiler or kernel work?* — Plausible but wrong details (non-existent flags, APIs or ops, subtle UB); always verify by compiling, testing and checking docs.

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
- Q:: Seven prompting principles? ;; A:: Specific goal, context, constraints, an example, plan first, iterate, one ask per prompt.
- Q:: What context helps debugging prompts most? ;; A:: The code, the exact error, what you tried and the environment.
- Q:: How should you treat generated code? ;; A:: As a draft to compile, test and review.
- Q:: What must never go into an unapproved AI tool? ;; A:: Proprietary or confidential code and data.
- Q:: Good prompt for interview practice? ;; A:: 'Mock interview me on X at senior level; one question at a time; grade my answers.'

## You can now…
- [ ] TODO

## References
TODO

---
title: "Effective prompting"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Effective prompting

> **Prereqs:** none · **Home of:** effective prompting for engineering work · **Used by:** [interview prep section](../18-interview/README.md), daily work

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
AI assistants speed up reading unfamiliar code, drafting tests, explaining errors and interview practice, but only with good prompts and only if you verify the output. In compiler and kernel work, plausible-but-wrong answers (invented flags, non-existent MLIR ops, subtle UB) are the main risk.

## Mental model
Treat the model like a capable new colleague with no context: tell it the goal, give it the material, set the constraints, show the format, check its work.
```
goal + context + constraints + example  →  draft  →  verify (compile, test, docs)  →  specific feedback  →  better draft
```

## Core concepts
**Seven principles**
1. **Specific goal**: what you want and what "done" looks like.
2. **Context**: code, exact error, versions (LLVM commit, CUDA version), hardware, what you tried.
3. **Constraints**: language standard, no exceptions, performance target, style, files it may change.
4. **One example** when format matters (a test in your project's style).
5. **Plan first** for hard tasks: ask for an approach, correct it, then the implementation.
6. **Iterate** with precise feedback ("fails on K = 127 with this output", not "doesn't work").
7. **One clear ask per prompt**; split big tasks.

**Templates**
```text
Debug: I'm getting <exact error> when <action>. Environment: <versions, hardware>.
Code: <minimal snippet>. I tried <X, Y>. Explain the likely cause, then give a minimal fix.

Review: Review this <C++/MLIR> change for correctness first (edge cases, UB, concurrency), then tests,
then performance. List issues as must-fix / suggestion with line references.

Explain code: Explain what this pass does, step by step, which IR it matches and what it produces.
Point out assumptions about shapes or types. <code>

Tests: Write lit/FileCheck tests for this pattern: one positive, one negative (must not fire),
one with dynamic dims. Follow this example style: <example test>.

Interview practice: Mock interview me for a senior ML compiler engineer role. Ask one question at a time
on <topic>, wait for my answer, grade it (1–5) with what a strong answer would add, then go deeper.
```

**Verification rules**
- Compile and run everything; add a test that fails without the fix.
- Check APIs, flags and op names against official docs or the source (MLIR ops change between versions).
- Benchmark claims of speed-ups yourself.
- Never paste proprietary or confidential code/data into tools your employer hasn't approved; prefer public, minimal reproductions.

## In my work
Useful patterns for NPU compiler work: asking for an explanation of an unfamiliar upstream MLIR pass with the source pasted in, drafting lit tests in the project's existing style, and generating NumPy reference implementations for new ops, all followed by running the tests. Not useful: trusting generated DMA/lock configurations or hardware details without checking the architecture manuals.

## Across the industry
| Use | Value | Risk |
|---|---|---|
| Explaining code and errors | high | missing project context |
| Writing tests and references | high | tests that assert the bug |
| Kernel/pass implementation | medium | subtle correctness and performance bugs |
| Hardware facts and numbers | low without sources | outdated or invented figures |

## Gotchas
- Confident tone is not evidence; check.
- Long conversations drift; restart with a clean summary of the current state.
- Generated tests can encode the wrong behaviour; review expected outputs against the spec.

## Recall
- Q:: Seven prompting principles? ;; A:: Specific goal, context, constraints, an example, plan first, iterate, one ask per prompt.
- Q:: What context helps debugging prompts most? ;; A:: The code, the exact error, what you tried and the environment.
- Q:: How should you treat generated code? ;; A:: As a draft to compile, test and review.
- Q:: What must never go into an unapproved AI tool? ;; A:: Proprietary or confidential code and data.
- Q:: Good prompt for interview practice? ;; A:: 'Mock interview me on X at senior level; one question at a time; grade my answers.'

## You can now…
- [ ] Write prompts with goal, context, constraints and example
- [ ] Use the debug, review, explain, test and mock-interview templates
- [ ] Verify AI output with compilation, tests, docs and benchmarks

## References
- Anthropic prompt engineering guide (docs.claude.com)
- OpenAI and Google prompt engineering guides
- Your employer's policy on AI tools and confidential code

---
title: "Rewriting and dialect conversion"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Rewriting and dialect conversion

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** greedy pattern driver, dialect conversion and legality, type converters, PDLL

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Rewrite patterns** match an op (and context) and replace it; the **greedy driver** applies them until a fixpoint (canonicalisation).
- **Dialect conversion** lowers between dialects with a **conversion target** (which ops are legal), patterns, and **type converters** (e.g. tensor → memref).
- Partial conversion leaves unknown ops; full conversion fails if any illegal op remains.
- **PDL/PDLL** express patterns declaratively; DRR is the older TableGen pattern form.
- Patterns must be well-behaved: make progress, avoid infinite loops, keep IR valid.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Greedy rewriting vs dialect conversion?* — Greedy applies local simplifications repeatedly within a dialect; dialect conversion drives legalization from one set of ops and types to another with explicit legality and type conversion.
2. *What is a type converter for?* — Mapping types between dialects (e.g. index → i64, tensor → memref) and inserting materialisation casts where needed.
3. *How do you avoid infinite rewrite loops?* — Ensure each pattern makes progress toward a canonical form and don't have pairs of patterns that undo each other.

</details>
<!-- p0:end -->

---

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
- Q:: What does canonicalize do? ;; A:: Applies ops' canonicalisation patterns and folders greedily.
- Q:: What is a conversion target? ;; A:: A specification of which ops and dialects are legal after conversion.
- Q:: Partial vs full conversion? ;; A:: Partial allows unconverted ops to remain; full requires all to be legal.
- Q:: Declarative pattern language in MLIR? ;; A:: PDLL.
- Q:: What is a folder? ;; A:: An op hook that computes a constant or simpler value in place.

## You can now…
- [ ] TODO

## References
TODO

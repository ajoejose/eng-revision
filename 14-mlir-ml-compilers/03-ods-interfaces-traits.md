---
title: "ODS, interfaces and traits"
tier: brief
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# ODS, interfaces and traits

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** defining ops in TableGen, interfaces, traits

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **ODS** (Operation Definition Specification) defines ops in TableGen: arguments, results, attributes, traits, assembly format, verifiers.
- TableGen generates the C++ op classes, builders, accessors and parsers/printers.
- **Traits** are static properties (`Pure`, `SameOperandsAndResultType`, `Terminator`) that passes can query.
- **Interfaces** are virtual-like APIs ops implement (`TilingInterface`, `MemoryEffectOpInterface`, `DestinationStyleOpInterface`), so passes work on any op that implements them.
- Custom verifiers enforce invariants checked after every pass in debug runs.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Trait vs interface?* — A trait is a static marker with fixed behaviour (e.g. no side effects); an interface is a set of methods each op implements its own way (e.g. how to tile itself).
2. *What does ODS generate?* — C++ classes for ops with accessors, builders, verifiers and parse/print code from the TableGen description.
3. *Why are interfaces central to MLIR?* — They let generic passes (tiling, bufferization, side-effect analysis) work on ops from any dialect.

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
- Q:: Where are MLIR ops defined? ;; A:: TableGen .td files with ODS.
- Q:: What does the Pure trait mean? ;; A:: No side effects, so the op can be removed or moved freely.
- Q:: Interface that enables tiling? ;; A:: TilingInterface.
- Q:: What does assemblyFormat specify? ;; A:: The op's custom textual syntax.
- Q:: When do verifiers run? ;; A:: After parsing and (in debug) after passes.

## You can now…
- [ ] TODO

## References
TODO

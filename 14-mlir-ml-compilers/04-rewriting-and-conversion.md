---
title: "Rewriting and dialect conversion"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Rewriting and dialect conversion

> **Prereqs:** [MLIR core](01-mlir-core.md), [ODS, interfaces and traits](03-ods-interfaces-traits.md) · **Home of:** pattern rewriting and dialect conversion · **Used by:** [lowering pipeline](05-lowering-pipeline.md), [MLIR-AIE](09-mlir-aie-iron-air.md)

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

Almost every transformation in MLIR is expressed as rewrite patterns: small, local rules that match some IR and replace it. Two drivers apply them: a greedy driver for simplification (canonicalisation) and the dialect conversion framework for systematic lowering from one set of ops and types to another. Writing patterns and conversions is the day-to-day work of an MLIR compiler engineer, and interviewers often ask how you'd lower a new op.

## Mental model

Editing a document with find-and-replace rules. Greedy rewriting keeps applying rules anywhere they match until nothing changes. Dialect conversion is translating a document into another language with a dictionary and a checklist of which words are allowed in the final version: the job isn't done until no forbidden words remain.

```
 Greedy driver:      apply patterns until fixpoint  (canonicalize, simplifications)
 Dialect conversion: target = {legal ops/dialects}, patterns, type converter
                     → rewrite every illegal op → fail if any remain (full conversion)
```

**Where the analogy breaks:** conversion also changes types (tensor → memref, index → i64), so values crossing between converted and unconverted ops need temporary casts.

## Core concepts

### 1. Rewrite patterns
A pattern matches a root op and replaces it via a `PatternRewriter`. It must report success or failure and keep the IR valid.
```cpp
struct FoldAddZero : OpRewritePattern<arith::AddIOp> {
  using OpRewritePattern::OpRewritePattern;
  LogicalResult matchAndRewrite(arith::AddIOp op,
                                PatternRewriter &rewriter) const override {
    if (!matchPattern(op.getRhs(), m_Zero()))
      return failure();
    rewriter.replaceOp(op, op.getLhs());   // x + 0 → x
    return success();
  }
};
```
Patterns have a benefit (priority) and may generate ops; all IR changes must go through the rewriter so drivers can track them.

### 2. The greedy driver and canonicalisation
`applyPatternsGreedily` applies patterns until no more apply. Each op can define **canonicalisation patterns** and a **folder** (`fold` computes a simpler value or constant in place); `-canonicalize` runs them all. Patterns must converge: no pair should undo each other.

### 3. Dialect conversion
Inputs: a **ConversionTarget** (which ops and dialects are legal, illegal, or dynamically legal), a set of **conversion patterns**, and optionally a **TypeConverter**.
- **Partial conversion** converts what it can and leaves other ops.
- **Full conversion** fails if any illegal op remains.
- The framework records changes and can roll back if a pattern fails partway.
Conversion patterns receive already-converted operands (adaptors), and the type converter inserts **materialisations** (casts) where converted and unconverted values meet.

### 4. Declarative patterns
DRR (TableGen-based) and **PDLL** describe patterns declaratively, which is shorter for simple matches and can be compiled or interpreted.

### 5. Lowering a new op: the typical recipe
1. Define the op (ODS) with verifier and interfaces.
2. Write canonicalisations and folders.
3. Implement interfaces so generic passes (tiling, bufferization) handle it, or decompose it into existing ops.
4. Write a conversion pattern to the next dialect down, plus lit tests for each.

### Running example
Lowering the GEMM: a pattern converts `linalg.matmul` on memrefs into `scf.for` loops of `arith.mulf`/`arith.addf` (upstream `convert-linalg-to-loops`); a conversion to the `llvm` dialect then rewrites `scf`, `arith` and `memref` ops and converts `memref` types into LLVM structs (descriptors).

> Syntax note: MLIR's textual syntax and pass names change between releases; examples follow recent upstream and should be checked against the version you build.

### 🔬 P2: Driver internals and pitfalls
Worklist order and its effect on results, pattern benefit and cost, listener hooks, 1:N type conversions, and debugging with `--debug-only=greedy-rewriter` / `dialect-conversion` to see which patterns fired or failed.

## In my work

Prompts:
- What would a conversion target look like for lowering to the `aie` dialect: which ops are legal at the end?
- Describe a pattern you'd write to fuse a requantisation into a matmul at the right IR level.

## Across the industry

| | MLIR | LLVM | TVM | XLA |
|---|---|---|---|---|
| Local rewrites | patterns + greedy driver | InstCombine, DAG combines | Relax/TIR passes, pattern language | HLO passes, algebraic simplifier |
| Lowering | dialect conversion | SelectionDAG / GlobalISel legalization | lowering passes | HLO → LLO/LLVM |
| Declarative rules | DRR, PDLL | TableGen patterns | dataflow pattern language | — |

## Gotchas

- **Modifying IR without the rewriter** (direct calls) breaks the driver's bookkeeping.
- **Non-converging patterns** (A → B and B → A) loop forever.
- **Forgetting type materialisations** leaves unrealised casts and verification errors.
- **Returning success without changing anything** makes the greedy driver loop.

## Recall
- Q:: What does canonicalize do? ;; A:: Applies ops' canonicalisation patterns and folders greedily.
- Q:: What is a conversion target? ;; A:: A specification of which ops and dialects are legal after conversion.
- Q:: Partial vs full conversion? ;; A:: Partial allows unconverted ops to remain; full requires all to be legal.
- Q:: Declarative pattern language in MLIR? ;; A:: PDLL.
- Q:: What is a folder? ;; A:: An op hook that computes a constant or simpler value in place.

## You can now…
- [ ] Write a simple rewrite pattern with matchAndRewrite.
- [ ] Explain canonicalisation and folders.
- [ ] Set up a dialect conversion with target, patterns and type converter, and explain partial vs full conversion.
- [ ] Describe the recipe for supporting and lowering a new op.

## References
- mlir.llvm.org: Pattern Rewriting, Dialect Conversion, Canonicalization documentation.
- mlir.llvm.org: PDLL documentation.
- MLIR Toy tutorial chapters 3–6 (patterns and lowering).

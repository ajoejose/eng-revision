---
title: "Scalar optimisations"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Scalar optimisations

> **Prereqs:** [CFG and SSA](04-cfg-and-ssa.md), [dataflow analysis](05-dataflow-analysis.md) · **Home of:** classic scalar optimisations, alias analysis · **Used by:** [loop transformations](09-loop-transformations.md), [LLVM in practice](14-llvm-in-practice.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Constant propagation/folding** computes values at compile time; **DCE** deletes code whose results are unused.
- **CSE / GVN** removes redundant computations by recognising equal values.
- **LICM** hoists loop-invariant computations out of loops.
- **Inlining** removes call overhead and exposes more optimisation; **SROA** splits aggregates into scalars that live in registers.
- **Alias analysis** decides whether two pointers may refer to the same memory; precise aliasing enables reordering, LICM and vectorisation.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is inlining so important?* — It removes call overhead and, more importantly, exposes the callee's code to the caller's constants and context so other optimisations can fire.
2. *What does alias analysis enable?* — Proving loads and stores don't conflict lets the compiler reorder, hoist, keep values in registers and vectorise.
3. *GVN vs CSE?* — CSE removes identical expressions within a region; GVN numbers values globally and finds equivalences across blocks, even through different-looking expressions.

</details>
<!-- p0:end -->

---

## Why it exists

Most of a compiler's speed-up comes from a few classic optimisations applied repeatedly: folding constants, removing dead and redundant code, moving invariant work out of loops, and inlining. They also clean up after other transformations (tiling and lowering generate lots of redundant index arithmetic). Interviewers expect you to explain each and what blocks it, especially alias analysis.

## Mental model

Editing a long document: delete sentences no one reads (DCE), replace repeated paragraphs with references (CSE/GVN), pre-compute numbers you already know (constant folding), move instructions that don't change inside a loop to before it (LICM), and paste short helper texts where they're used so you can edit them in context (inlining).

```
 for (i = 0; i < n; i++)                      t = a * b;              // LICM
     c[i] = a * b + x[i] * 4;      ──►        for (i = 0; i < n; i++)
                                                  c[i] = t + (x[i] << 2);   // strength reduction
```

**Where the analogy breaks:** the compiler must prove each change is safe, and with pointers it often can't, which is where alias analysis comes in.

## Core concepts

### 1. Constant propagation and folding
Replace uses of values known to be constant and evaluate operations with constant inputs. **SCCP** combines this with unreachable-branch elimination.

### 2. Dead code elimination
Remove instructions whose results are unused and that have no side effects; aggressive DCE assumes code is dead until proven live.

### 3. CSE and GVN
Common subexpression elimination removes repeated identical computations; **global value numbering** assigns numbers to equivalent values across blocks (and through algebraic identities), finding more redundancy. **PRE** (partial redundancy elimination) also handles values computed on only some paths.

### 4. Loop-invariant code motion (LICM)
Hoist computations whose operands don't change in the loop into the preheader; sink stores when safe. Requires that the hoisted instruction is safe to execute speculatively or dominates the loop exits.

### 5. Inlining
Replace a call with the callee's body: removes call overhead and, more importantly, exposes constants and context for further optimisation. Cost models balance benefit against code growth.

### 6. SROA and mem2reg
Split stack aggregates into scalars and promote them to SSA registers.

### 7. Alias analysis
Determines whether two memory accesses may refer to the same location: type-based (TBAA, strict aliasing), `restrict`/`noalias`, provenance of allocations, and basic offset reasoning. Without "no alias" answers, loads can't be hoisted, stores can't be reordered and loops can't be vectorised.

### Running example
In the tiled GEMM, index expressions like `(ii + i) * N + (kk + k)` repeat across loads; GVN and LICM hoist the row offsets out of inner loops and strength-reduce multiplications into pointer increments. If `A`, `B` and `C` might alias, the compiler must reload `C` values each iteration; `restrict` (or `noalias`) lets it keep them in registers.

### 🔬 P2: More aggressive techniques
Partial inlining and function specialisation, loop unswitching, jump threading, instcombine-style peephole rewriting, and verifying transformations with Alive2.

## In my work

Prompts:
- Which of these optimisations matter most for AIE kernel code, where address generation and loop overhead compete with vector work for VLIW slots?
- How does missing `restrict` information show up in an AIE kernel's schedule?

## Across the industry

| Optimisation | LLVM pass | GCC | MLIR |
|---|---|---|---|
| Constant propagation | SCCP, IPSCCP | ccp | SCCP pass, folders |
| CSE / GVN | EarlyCSE, GVN, NewGVN | fre/pre | cse pass |
| LICM | LICM | lim | loop-invariant-code-motion |
| Inlining | inline | ipa-inline | inliner |

## Gotchas

- **Hoisting instructions that can trap** (division, loads) out of loops that may run zero times.
- **Over-inlining** grows code and instruction-cache misses.
- **Assuming the compiler knows pointers don't alias.**

## Recall
- Q:: What does LICM do? ;; A:: Moves loop-invariant code out of loops.
- Q:: What does SROA do? ;; A:: Splits structs and arrays on the stack into individual scalars.
- Q:: What is DCE? ;; A:: Dead code elimination.
- Q:: Downside of too much inlining? ;; A:: Code size growth and instruction-cache pressure.
- Q:: What does restrict help alias analysis with? ;; A:: It promises no aliasing through other pointers.

## You can now…
- [ ] Explain each classic scalar optimisation and give an example.
- [ ] Explain what alias analysis provides and what blocks it.
- [ ] Say when LICM is unsafe.
- [ ] Identify optimisation opportunities in a tiled loop's index arithmetic.

## References
- Cooper & Torczon, *Engineering a Compiler*, chapters 8–10.
- LLVM Passes documentation (llvm.org/docs/Passes.html).
- N. Lopes et al., *Alive2: Bounded Translation Validation for LLVM*, PLDI 2021.

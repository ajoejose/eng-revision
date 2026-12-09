---
title: "ODS, interfaces and traits"
tier: brief
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# ODS, interfaces and traits

> **Prereqs:** [MLIR core](01-mlir-core.md), [dialects tour](02-dialects-tour.md) · **Home of:** ODS, traits and interfaces · **Used by:** [rewriting and conversion](04-rewriting-and-conversion.md), [tiling and fusion in MLIR](07-tiling-and-fusion-in-mlir.md)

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
A dialect can have hundreds of ops. Writing C++ classes, parsers, printers and verifiers by hand would be huge and inconsistent. ODS declares ops once in TableGen and generates the code; traits and interfaces let generic passes work on ops they've never heard of.

## Mental model
- **Trait** = a static fact ("this op has no side effects", "operands and results have the same type").
- **Interface** = a contract with methods ("I can tell you my tiling loops and generate a tile of myself").
A pass asks "does this op have trait X / implement interface Y?" instead of "is this op `linalg.matmul`?".

## Core concepts
**An op in ODS:**
```tablegen
def MyD_AddOp : MyD_Op<"add", [Pure, SameOperandsAndResultType, Commutative]> {
  let summary = "elementwise add";
  let arguments = (ins AnyTensor:$lhs, AnyTensor:$rhs);
  let results   = (outs AnyTensor:$result);
  let assemblyFormat = "$lhs `,` $rhs attr-dict `:` type($result)";
  let hasVerifier = 1;   // write LogicalResult verify() in C++
  let hasFolder = 1;     // constant folding hook
}
```
Generates: the `AddOp` class, accessors (`getLhs()`), builders, parser/printer, verifier stub, documentation.

**Common traits:** `Pure` (no side effects + speculatable), `Terminator`, `IsolatedFromAbove`, `SameOperandsAndResultType`, `Commutative`, `NoTerminator`, `SingleBlock`.

**Key interfaces:**
| Interface | Lets passes… |
|---|---|
| `MemoryEffectOpInterface` | know reads/writes/allocs (for CSE, DCE, hoisting) |
| `TilingInterface` | tile and fuse any op generically |
| `DestinationStyleOpInterface` | find "init/out" operands for in-place bufferization |
| `BufferizableOpInterface` | bufferize custom ops |
| `InferTypeOpInterface` | infer result types |
| `LoopLikeOpInterface` | hoist invariants out of any loop op |
| `CallOpInterface` / `CallableOpInterface` | inline and analyse calls |

**Attributes and types** are defined in ODS too (`AttrDef`, `TypeDef`), and **external models** let you attach an interface to an op from another dialect without editing it.

## In my work
Custom NPU ops (a fused matmul+bias+requant, a DMA descriptor op) become first-class citizens by implementing `TilingInterface` and `BufferizableOpInterface`: upstream tiling, fusion and bufferization passes then handle them with no special cases. Verifiers catch malformed IR (wrong tile shapes, illegal memory spaces) right after the pass that produced it.

## Across the industry
| System | Op definition |
|---|---|
| MLIR (IREE, Triton, mlir-aie, torch-mlir) | ODS / TableGen |
| LLVM back ends | TableGen for instructions and patterns |
| XLA HLO (classic) | C++ classes + opcode enum |
| TVM Relax | registry in C++/Python |

## Gotchas
- Marking an op `Pure` when it isn't lets CSE/DCE delete or merge real side effects.
- Verifiers should check invariants, not optimise.
- Generated accessor names follow camel-cased argument names (`$input_tensor` → `getInputTensor()`).

## Recall
- Q:: Where are MLIR ops defined? ;; A:: TableGen .td files with ODS.
- Q:: What does the Pure trait mean? ;; A:: No side effects, so the op can be removed or moved freely.
- Q:: Interface that enables tiling? ;; A:: TilingInterface.
- Q:: What does assemblyFormat specify? ;; A:: The op's custom textual syntax.
- Q:: When do verifiers run? ;; A:: After parsing and (in debug) after passes.

## You can now…
- [ ] Write an ODS op definition with traits, assembly format and verifier
- [ ] Explain trait vs interface with examples
- [ ] Make a custom op tileable and bufferizable through interfaces

## References
- MLIR documentation: Operation Definition Specification (ODS)
- MLIR documentation: Interfaces and Traits
- MLIR Toy tutorial, chapters 2 and 4

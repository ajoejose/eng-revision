---
title: "Front ends"
tier: brief
crash: none
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Front ends

> **Prereqs:** [pipeline and LLVM IR](01-pipeline-and-llvm-ir.md) · **Home of:** compiler front ends · **Used by:** [IR design](03-ir-design.md), [model graphs and export](../10-dl-fundamentals/05-model-graphs-and-export.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Lexing** turns characters into tokens; **parsing** builds an abstract syntax tree (AST) from the grammar.
- **Semantic analysis** resolves names, checks types and fills in implicit conversions.
- The front end lowers the AST into IR (Clang → LLVM IR; ML frameworks → graph IR).
- Parsers: hand-written recursive descent (Clang, most production compilers) or generated (LR/LALR).
- C++ front ends are hard because parsing depends on semantics (templates, overloads).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What happens in each front-end phase?* — Lexing produces tokens, parsing builds an AST, semantic analysis checks names and types, then lowering produces IR.
2. *Why do most production compilers hand-write parsers?* — Better error messages and recovery, and easier handling of context-sensitive language rules.
3. *Why is C++ hard to parse?* — Whether an expression is a type or a value can depend on templates and declarations, so parsing needs semantic information.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
The front end turns source text into a checked, structured representation; every later stage depends on its correctness. For ML compilers the "front end" is graph capture (tracing Python), but the jobs are the same: recognise structure, resolve names and types, report errors well, lower to IR.

## Mental model
```
"int x = a + 1;" ─lexer─▶ [int][ident x][=][ident a][+][int 1][;]
                 ─parser─▶ AST: VarDecl(x, int, BinOp(+, Ref(a), Lit(1)))
                 ─sema───▶ types resolved, a found, implicit conversions inserted
                 ─codegen▶ IR (LLVM IR, MLIR)
```

## Core concepts
- **Lexing**: regular languages → tokens (keywords, identifiers, literals, operators); hand-written or generated (flex); tracks source locations for diagnostics.
- **Parsing**: context-free grammars; **recursive descent** (hand-written, one function per rule, easy error recovery: Clang, GCC, rustc, Go), **Pratt parsing** / precedence climbing for expressions, generated LR/LALR (yacc/bison) or LL (ANTLR) parsers.
- **AST**: tree of declarations, statements, expressions; Clang's AST (`-Xclang -ast-dump`) keeps full source fidelity.
- **Semantic analysis**: symbol tables and scopes, name lookup, type checking, overload resolution, template instantiation, constant evaluation, implicit conversions, diagnostics (errors, warnings, fix-its).
- **Why C++ is hard**: parsing depends on whether a name is a type or template (`a < b > c`), so parsing and semantic analysis are interleaved; templates are instantiated lazily; huge headers.
- **Lowering**: Clang CodeGen emits LLVM IR (ClangIR is an MLIR-based alternative being developed upstream); Flang lowers Fortran via MLIR (FIR, HLFIR).
- **ML front ends**: Python tracing/bytecode analysis (TorchDynamo), JAX tracing to jaxprs, ONNX import; same jobs (structure, types/shapes, errors) at graph level.

## In my work
MLIR's textual format has a generated parser per op (from ODS `assemblyFormat`), and DSLs like IRON are Python front ends that build MLIR through bindings. Writing a small parser (e.g. for a config or test format) or an MLIR dialect's custom syntax is the front-end work that typically lands on a compiler engineer.

## Across the industry
| Front end | Technique |
|---|---|
| Clang | hand-written recursive descent + Sema |
| GCC | hand-written recursive descent (C/C++) |
| rustc, Go | hand-written |
| TorchDynamo | CPython bytecode analysis |
| MLIR textual format | generated + hand-written parsers |

## Gotchas
- Left-recursive grammar rules loop forever in naive recursive descent; rewrite as loops.
- Good error recovery matters more to users than parser speed.
- Keep source locations on everything; debugging lowered IR without them is painful.

## Recall
- Q:: What is an AST? ;; A:: A tree representing the program's syntactic structure.
- Q:: What is a token? ;; A:: A lexical unit such as a keyword, identifier or literal.
- Q:: Parsing technique used by Clang? ;; A:: Hand-written recursive descent.
- Q:: Where are type errors found? ;; A:: Semantic analysis.
- Q:: What is lowering? ;; A:: Translating from a higher-level representation to a lower-level one.

## You can now…
- [ ] Write a recursive-descent parser for arithmetic expressions with precedence
- [ ] Explain what semantic analysis does and why C++ parsing needs it
- [ ] Relate classic front ends to ML graph capture

## References
- Robert Nystrom, *Crafting Interpreters* (free online)
- Aho, Lam, Sethi and Ullman, *Compilers* (Dragon Book), chapters 3–6
- Clang documentation: Internals Manual

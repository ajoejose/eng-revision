---
title: "Front ends"
tier: brief
crash: none
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Front ends

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** lexing, parsing, ASTs, semantic analysis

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
- Q:: What is an AST? ;; A:: A tree representing the program's syntactic structure.
- Q:: What is a token? ;; A:: A lexical unit such as a keyword, identifier or literal.
- Q:: Parsing technique used by Clang? ;; A:: Hand-written recursive descent.
- Q:: Where are type errors found? ;; A:: Semantic analysis.
- Q:: What is lowering? ;; A:: Translating from a higher-level representation to a lower-level one.

## You can now…
- [ ] TODO

## References
TODO

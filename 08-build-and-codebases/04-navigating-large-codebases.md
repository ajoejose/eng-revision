---
title: "Navigating large codebases"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Navigating large codebases

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** compile_commands.json and clangd, ripgrep, git log -S and blame, where passes and ops are registered, reading TableGen output

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Generate `compile_commands.json` and use **clangd** for go-to-definition, references and call hierarchies.
- Search fast with **ripgrep** (`rg`); `git log -S 'text'` finds when code appeared; `git blame` and the linked review explain why.
- In LLVM/MLIR, find where things are registered: pass registration, `.td` (TableGen) files for ops and patterns, generated `.inc` files in the build tree.
- Start from tests: `lit` tests show expected input and output for a pass.
- Trace one example end to end (a single op through one pass) before reading broadly.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you find where an MLIR op is defined?* — Search the dialect's .td file for the op name; the generated C++ is in the build directory's .inc files; behaviour lives in the dialect's .cpp files.
2. *How do you learn what a pass does quickly?* — Read its lit tests (input IR and CHECK lines), then run it with mlir-opt on a small example and compare.
3. *How do you find why a line exists?* — git blame to find the commit, then read the commit message and its review discussion.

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
- Q:: What file does clangd need? ;; A:: compile_commands.json.
- Q:: What does git log -S do? ;; A:: Finds commits that added or removed a string.
- Q:: Where are MLIR op definitions written? ;; A:: TableGen (.td) files using ODS.
- Q:: Fast code search tool? ;; A:: ripgrep (rg).
- Q:: Best first entry point to an unfamiliar pass? ;; A:: Its tests.

## You can now…
- [ ] TODO

## References
TODO

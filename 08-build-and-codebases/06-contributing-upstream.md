---
title: "Contributing upstream"
tier: core
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Contributing upstream

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** finding a first issue, small PRs, LLVM review etiquette, lit test first, clang-format, how long reviews take

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Start small: a test, a doc fix, a well-scoped bug from 'good first issue' labels.
- Read the project's contributor guide (coding style, commit format, CLA or DCO sign-off, review process).
- In LLVM/MLIR: write the **lit/FileCheck test first**, keep changes small and focused, run `clang-format` on the diff, open a GitHub PR, and request reviewers who own the area.
- Reviews can take days or weeks; respond to every comment, ping politely after a week.
- Bigger changes start with an RFC on the project forum (LLVM Discourse).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you pick a first upstream contribution?* — A small, well-defined issue or test or doc gap in an area you know, ideally one you hit in real use.
2. *What makes a PR easy to review?* — Small scope, a clear description of what and why, tests, formatting done, and no unrelated changes.
3. *When do you write an RFC?* — For changes to interfaces, new dialects or passes, or anything affecting many users, before writing lots of code.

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
- Q:: Where do LLVM RFCs go? ;; A:: discourse.llvm.org.
- Q:: What tool formats LLVM code? ;; A:: clang-format (git clang-format for the diff).
- Q:: What test framework does LLVM use? ;; A:: lit with FileCheck.
- Q:: What if a review stalls? ;; A:: Ping politely after about a week.
- Q:: Why one change per PR? ;; A:: Easier review, bisecting and reverting.

## You can now…
- [ ] TODO

## References
TODO

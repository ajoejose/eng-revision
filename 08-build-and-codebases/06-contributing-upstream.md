---
title: "Contributing upstream"
tier: core
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Contributing upstream

> **Prereqs:** [git](05-git.md), [navigating large codebases](04-navigating-large-codebases.md), [building LLVM and MLIR](03-building-llvm-and-mlir.md) · **Home of:** the upstream contribution workflow · **Used by:** portfolio plan, [code review](../16-production-engineering/04-code-review.md)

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

Merged upstream contributions (LLVM, MLIR, mlir-aie, IREE, Triton) are the most credible public evidence that you can work at a senior level in real codebases, especially when your day job is under NDA. They also teach how large compiler projects review and test changes.

## Mental model

Joining a well-run workshop as a visitor: read the house rules, start with a small useful job, do it exactly the way the regulars do, and listen to their feedback. Trust is earned by small, clean contributions before bigger ones.

```
 find issue → reproduce → write failing test → fix → format → local tests
   → open PR (clear description) → address review → merge → follow up on CI
```

**Where the analogy breaks:** reviews are asynchronous and can take weeks; persistence and politeness matter as much as code.

## Core concepts

### 1. Choosing a first contribution
"good first issue" labels, missing tests, documentation gaps, small bugs you hit yourself, crash reproducers from issue trackers. Prefer areas you understand (MLIR dialects, AIE examples).

### 2. Project rules
Read CONTRIBUTING and coding standards; LLVM uses GitHub PRs, clang-format, specific commit-message style, and requires tests for functional changes. Some projects need a CLA or DCO sign-off.

### 3. Test first
Write a lit/FileCheck test that fails before your fix and passes after; it documents the bug and prevents regressions.

### 4. A good PR
Small and focused; description says what, why and how it was tested; no unrelated formatting changes; links the issue. Ask code owners or recent authors of the file for review.

### 5. Review etiquette
Respond to every comment (change or explain), push follow-up commits as requested, ping politely after about a week, and don't take feedback personally.

### 6. Bigger changes
Discuss first: issue or RFC on the project forum (LLVM Discourse) before significant new features, dialects or API changes.

### 7. Check your employment agreement
Confirm the IP and side-project clauses allow contributions, and get written approval where needed, before contributing to projects related to your employer's work.

### Running example
A first MLIR contribution: you notice a canonicalisation missing for a trivial `arith` pattern. Add a failing test in the dialect's canonicalize test file, add the pattern, run `ninja check-mlir`, `git clang-format`, open a PR describing the case, and tag reviewers from `git log` of that file.

### 🔬 P2: Becoming a regular contributor
Commit access, code ownership, reviewing others' PRs, writing RFCs, and presenting at LLVM developer meetings.

## In my work

Prompts:
- Which public repositories near your work (mlir-aie, llvm-aie, IREE) have issues you could fix without touching confidential material?
- What approval do you need before contributing, and from whom?

## Across the industry

| Project | Contribution path |
|---|---|
| LLVM / MLIR | GitHub PRs, Discourse RFCs |
| mlir-aie, mlir-air | GitHub PRs |
| IREE, Triton, PyTorch | GitHub PRs (CLA for some) |

## Gotchas

- **Large first PRs** that sit unreviewed.
- **No test** with a functional change.
- **Contributing without checking your contract.**

## Recall
- Q:: Where do LLVM RFCs go? ;; A:: discourse.llvm.org.
- Q:: What tool formats LLVM code? ;; A:: clang-format (git clang-format for the diff).
- Q:: What test framework does LLVM use? ;; A:: lit with FileCheck.
- Q:: What if a review stalls? ;; A:: Ping politely after about a week.
- Q:: Why one change per PR? ;; A:: Easier review, bisecting and reverting.

## You can now…
- [ ] Choose a suitable first contribution.
- [ ] Prepare a PR the way LLVM/MLIR expects (test first, formatted, focused).
- [ ] Handle review feedback and stalled reviews.
- [ ] Know when an RFC is needed.

## References
- LLVM Developer Policy and Contributing guide (llvm.org/docs).
- MLIR contribution guidelines.
- LLVM Discourse (discourse.llvm.org).

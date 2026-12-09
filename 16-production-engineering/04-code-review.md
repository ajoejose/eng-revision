---
title: "Code review"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Code review

> **Prereqs:** [compiler testing](01-compiler-testing.md) · **Home of:** code review · **Used by:** [contributing upstream](../08-build-and-codebases/06-contributing-upstream.md), [behavioural and seniority](../18-interview/06-behavioural-and-seniority.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Review for **correctness** first (logic, edge cases, concurrency, UB), then tests, then performance, then style.
- Ask: does it have tests for the change and its edge cases? Is the design right? Is it maintainable?
- Keep reviews small and fast; comment on code, not people; separate must-fix from suggestions.
- As an author: small focused PRs, clear description (what, why, how tested), respond to all comments.
- Big design changes go through an RFC or design doc before code.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What do you look for first in a kernel or compiler PR?* — Correctness: edge cases (sizes, alignment, remainders), undefined behaviour, races, and whether tests cover them; then performance evidence.
2. *How do you give useful review feedback?* — Specific, explained, with severity (blocking vs nit), focused on the code, with suggestions where possible.
3. *What makes a PR description good?* — What changed, why, how it was tested, and any risks or follow-ups.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Review catches bugs before users do, spreads knowledge and keeps a codebase consistent. Senior interviews probe it ("tell me about a review where you pushed back") and upstream projects like LLVM run entirely on it.

## Mental model
Review in priority order and label severity:
```
1 correctness (logic, edge cases, UB, concurrency, numerics)
2 tests (does a test fail without the change? edge cases covered?)
3 design (right place, right abstraction, maintainable, performance)
4 style (naming, formatting — automate with clang-format/linters)
labels: must-fix · suggestion · nit · question
```

## Core concepts
**Reviewer checklist (compiler/kernel code)**
- Correctness: invariants preserved, all op/type/shape cases handled (dynamic dims, zero-size, odd sizes), integer overflow, alias/side-effect assumptions in transformations, thread safety, error paths.
- Tests: lit/FileCheck tests for new patterns, including negative tests (pattern must *not* fire); numerical tests with tolerances for kernels; a reduced test for every bug fix.
- Performance: no accidental O(n²) over the IR, no allocation in hot loops, benchmark numbers for kernel changes.
- API/design: does it belong upstream or in a downstream pass? Is the interface general? Is there a simpler way?
- Docs: pass/op descriptions, comments on non-obvious decisions.

**Author practice**
- Small, focused PRs (one logical change; separate refactors from behaviour changes).
- Description: what, why, how tested, performance impact, risks.
- Self-review the diff first; respond to every comment (fix or explain); don't force-push away review context without notice.

**Process**
- RFCs/design docs before large or cross-cutting changes (LLVM Discourse RFCs).
- CODEOWNERS / area experts review; CI must pass; reviewers approve, not just "looks fine".
- Tone: comment on code, ask questions ("what happens if K is dynamic here?"), explain the reason for requests.

## In my work
NPU compiler changes often touch lowering patterns and DMA/lock generation, where an unhandled case means a hang on hardware. Reviews therefore focus on "which shapes and configurations does this pattern assume?" and on requiring a lit test plus a hardware or simulator test for each new lowering.

## Across the industry
| Project | Review style |
|---|---|
| LLVM / MLIR | GitHub PRs, area reviewers, RFCs on Discourse, squash merge |
| Linux kernel | patches on mailing lists, maintainer trees |
| Google | Critique, readability approval, small CLs |
| PyTorch | GitHub PRs, ghstack for stacked diffs |

## Gotchas
- Approving a large PR you didn't fully read ("LGTM") is worse than asking to split it.
- Style debates in review waste time; automate formatting.
- Silence isn't agreement: confirm unresolved threads before merging.

## Recall
- Q:: Order of review priorities? ;; A:: Correctness, tests, design and performance, style.
- Q:: Why keep PRs small? ;; A:: Faster, more thorough reviews.
- Q:: What is a nit? ;; A:: A minor, non-blocking suggestion.
- Q:: When write an RFC? ;; A:: Before large or cross-cutting changes.
- Q:: Who should review? ;; A:: Owners or experts of the affected area.

## You can now…
- [ ] Review a compiler or kernel PR with a prioritised checklist
- [ ] Write a PR description and split changes for fast review
- [ ] Explain when an RFC is needed

## References
- LLVM Developer Policy and Code Review guide
- Google Engineering Practices: code review guide
- MLIR testing guide (lit/FileCheck)

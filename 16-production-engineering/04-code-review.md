---
title: "Code review"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Code review

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** reviewer checklist, RFCs, PR norms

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
- Q:: Order of review priorities? ;; A:: Correctness, tests, design and performance, style.
- Q:: Why keep PRs small? ;; A:: Faster, more thorough reviews.
- Q:: What is a nit? ;; A:: A minor, non-blocking suggestion.
- Q:: When write an RFC? ;; A:: Before large or cross-cutting changes.
- Q:: Who should review? ;; A:: Owners or experts of the affected area.

## You can now…
- [ ] TODO

## References
TODO

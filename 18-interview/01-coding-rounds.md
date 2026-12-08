---
title: "Coding rounds"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Coding rounds

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** choosing C++ or Python, the 45-minute structure, talking while coding, testing your code

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Use one language you can write without thinking: **C++ for systems and kernel roles**, Python where the team works in Python. Know its standard library cold.
- Structure 45 minutes: **clarify and examples (5) → approach and complexity (5–10) → code (20) → test and edge cases (5–10).**
- Think out loud: state the brute force first, then improve it, and say the complexity before coding.
- Test by hand on a small example, then edge cases: empty, one element, duplicates, negatives, overflow, very large n.
- If stuck, say what you're considering, ask for a hint, and keep the code clean: interviewers grade communication as well as correctness.

**Must-know numbers and formulas**
- Constraints → target complexity: n ≤ 10⁵–10⁶ needs O(n log n) or O(n).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you start a coding problem?* — Restate it, ask about input size, ranges, duplicates and edge cases, work one example by hand, then propose a brute force with its complexity before improving.
2. *What do you do when you're stuck?* — Say what you've tried and why it fails, try a smaller case or a different pattern, and ask a focused question. Silence is worse than a wrong idea said out loud.
3. *How do you test your solution in an interview?* — Trace a small example line by line, then check edge cases (empty, single, duplicates, extremes) and say what each one checks.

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
- Q:: Four phases of a coding interview? ;; A:: Clarify, plan the approach with complexity, code, test.
- Q:: Edge cases to always check? ;; A:: Empty input, one element, duplicates, negative values, overflow, maximum size.
- Q:: Why state the brute force first? ;; A:: It shows you understand the problem, gives a fallback answer, and gives a baseline to improve on.
- Q:: What C++ containers should you know cold? ;; A:: vector, unordered_map/set, map/set, priority_queue, deque, string, plus algorithm functions such as sort, lower_bound.
- Q:: When do you discuss complexity? ;; A:: Before coding, and again after, including space.

## You can now…
- [ ] TODO

## References
TODO

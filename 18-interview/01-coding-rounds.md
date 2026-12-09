---
title: "Coding rounds"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Coding rounds

> **Prereqs:** [patterns and top problems](../07-dsa/15-patterns-and-top-problems.md), [Python for engineers](../08-build-and-codebases/07-python-for-engineers.md) · **Home of:** coding-round strategy · **Used by:** crash paths, weekly mocks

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

Coding rounds are the most common filter, even for senior compiler and kernel roles. Interviewers grade the process (clarifying, communicating, testing) as much as the final code. A consistent structure keeps you calm and shows seniority.

## Mental model

A pair-programming session with a colleague who can't see inside your head. Your job is to make your thinking visible: what you understood, what you're trying, why, and how you know it works.

```
 0–5 min    clarify: inputs, sizes, edge cases, examples
 5–15 min   approach: brute force → better idea, with complexity; agree before coding
 15–35 min  code: clean, named, talk while writing
 35–45 min  test: walk an example, edge cases, fix bugs, discuss improvements
```

**Where the analogy breaks:** time is strictly limited, so you must decide when "good enough" beats "optimal".

## Core concepts

### 1. Language choice
Use the language you write fastest and most correctly. C++ signals systems depth (know `vector`, `unordered_map`, `priority_queue`, `sort`, `lower_bound`, iterators); Python is faster to write (know `collections`, `heapq`, `bisect`). For ML framework roles, Python fluency is expected anyway.

### 2. Clarifying
Restate the problem; ask about input size, value ranges, duplicates, empty input, sortedness, and expected output format; work one example by hand.

### 3. Approach
State a brute force and its complexity; look for the pattern ([patterns](../07-dsa/15-patterns-and-top-problems.md)); propose the improved approach with time and space complexity; get agreement before coding.

### 4. Coding
Write small helper functions, meaningful names, no premature micro-optimisation. Talk through decisions. If stuck, say what you're considering.

### 5. Testing
Trace a normal example line by line, then edge cases (empty, one element, duplicates, negative numbers, maximum sizes, overflow). Fix bugs calmly; say what each test checks.

### 6. Domain coding rounds
Kernel and compiler roles often replace LeetCode with domain problems: write a tiled matmul or reduction (CPU/CUDA/Triton), a toy IR pass, a scheduler. Same structure: clarify, plan, code, test.

### Running example
"Find the k most frequent kernel names in a profiler log." Clarify: log size, ties, case sensitivity. Brute force: count and sort, O(n log n). Better: hash-map counts + min-heap of size k, O(n log k), or bucket sort O(n). Code, then test with an empty log, k larger than distinct names, and ties.

### 🔬 P2: Senior polish
Discuss trade-offs unprompted (memory vs time, streaming input), mention production concerns (concurrency, input validation), and propose follow-ups (how it scales, how to test it in CI).

## In my work

Prompts:
- Choose your interview language and practise 10 problems in it under time limits.
- Prepare two domain coding problems from your work area (e.g. tiled matmul in C++, a simple MLIR-like pass in Python).

## Across the industry

| Company type | Typical coding rounds |
|---|---|
| Big tech | 1–2 LeetCode-style rounds (mediums), sometimes in a shared editor without compiling |
| AI-chip / kernel teams | domain coding: kernels, CUDA/Triton, C++ systems |
| Compiler teams | IR manipulation, graph algorithms, C++ |

## Gotchas

- **Coding before agreeing on the approach.**
- **Silence while stuck.**
- **Skipping tests** at the end.
- **Over-engineering** with classes and abstractions in 45 minutes.

## Recall
- Q:: Four phases of a coding interview? ;; A:: Clarify, plan the approach with complexity, code, test.
- Q:: Edge cases to always check? ;; A:: Empty input, one element, duplicates, negative values, overflow, maximum size.
- Q:: Why state the brute force first? ;; A:: It shows you understand the problem, gives a fallback answer, and gives a baseline to improve on.
- Q:: What C++ containers should you know cold? ;; A:: vector, unordered_map/set, map/set, priority_queue, deque, string, plus algorithm functions such as sort, lower_bound.
- Q:: When do you discuss complexity? ;; A:: Before coding, and again after, including space.

## You can now…
- [ ] Run a 45-minute coding round with a clear structure.
- [ ] Choose and justify an interview language.
- [ ] Clarify, propose, code and test out loud.
- [ ] Handle domain coding rounds for kernel and compiler roles.

## References
- G. Laakmann McDowell, *Cracking the Coding Interview*.
- interviewing.io guides and mock interviews.
- Tech Interview Handbook (techinterviewhandbook.org).

---
title: "Sanitizers"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Sanitizers

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** ASan, UBSan, TSan, MSan, LSan: what each catches, flags, reading reports, cost

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **ASan** (`-fsanitize=address`): out-of-bounds, use-after-free, double free, leaks (via LSan); ~2× slowdown.
- **UBSan** (`-fsanitize=undefined`): signed overflow, invalid shifts, misaligned access, null dereference and more; low overhead.
- **TSan** (`-fsanitize=thread`): data races; 5–15× slowdown; can't combine with ASan.
- **MSan** (Clang only): reads of uninitialised memory; needs all code instrumented.
- Run tests under sanitizers in CI; read the report's first error and its allocation/free stacks.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Which sanitizer finds a data race?* — ThreadSanitizer (TSan).
2. *How do you read an ASan use-after-free report?* — It shows the bad access stack, then where the memory was freed and where it was allocated; fix the lifetime issue those stacks reveal.
3. *Why can't you use ASan and TSan together?* — They instrument memory differently and conflict; run separate builds.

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
- Q:: Flags for ASan and UBSan together? ;; A:: -fsanitize=address,undefined -g -fno-omit-frame-pointer.
- Q:: What does LSan detect? ;; A:: Memory leaks.
- Q:: Overhead of ASan? ;; A:: About 2× time and more memory.
- Q:: Which compiler offers MSan? ;; A:: Clang.
- Q:: Make UBSan abort on error? ;; A:: -fno-sanitize-recover=undefined.

## You can now…
- [ ] TODO

## References
TODO

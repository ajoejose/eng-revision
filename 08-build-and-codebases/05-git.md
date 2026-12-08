---
title: "Git"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Git

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** object model, rebase vs merge, bisect, reflog, worktree

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Git stores **snapshots**: blobs (files), trees (directories), commits (tree + parents + message); branches are movable pointers.
- **Merge** keeps history as it happened (merge commit); **rebase** replays commits for a linear history (don't rebase shared branches).
- `git bisect` binary-searches history for the commit that introduced a bug.
- `git reflog` recovers 'lost' commits after resets or rebases.
- `git worktree` gives several checkouts of one repo (e.g. a build of main beside your branch).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Merge vs rebase?* — Merge preserves the true history with a merge commit; rebase rewrites your commits onto a new base for a linear history. Rebase private branches, merge shared ones.
2. *How do you find the commit that broke a test?* — git bisect start, mark a bad and a good commit, then test each step (or git bisect run script).
3. *You reset and lost commits. How do you recover?* — Find them in git reflog and reset or cherry-pick back.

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
- Q:: What is HEAD? ;; A:: A pointer to the current commit or branch.
- Q:: What does git stash do? ;; A:: Saves uncommitted changes and cleans the working tree.
- Q:: How do you squash commits? ;; A:: Interactive rebase (or git reset --soft and recommit).
- Q:: What is a fast-forward merge? ;; A:: Moving the branch pointer forward when no divergent commits exist.
- Q:: Automate bisect with a test? ;; A:: git bisect run ./test.sh.

## You can now…
- [ ] TODO

## References
TODO

---
title: "Git"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Git

> **Prereqs:** none · **Home of:** git · **Used by:** [contributing upstream](06-contributing-upstream.md), [runbook: miscompile](../16-production-engineering/06-runbook-miscompile.md)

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
Every codebase you'll work in uses git, and LLVM/MLIR development relies on rebasing, bisecting and reading history. Understanding the object model makes "scary" operations (rebase, reset, recovering lost work) routine.

## Mental model
Git is a content-addressed store of snapshots plus movable labels:
```
commit C3 ─parent─▶ C2 ─parent─▶ C1          each commit → tree (dirs) → blobs (file contents)
   ▲                                          refs: main → C3, feature → C5, HEAD → feature
 main
```
Nothing referenced by the reflog is lost for ~90 days.

## Core concepts
- **Objects**: blob, tree, commit, tag; IDs are hashes of content (SHA-1, SHA-256 optional).
- **Three areas**: working tree → index (staging, `git add`) → repository (`git commit`).
- **Branches** are files containing a commit ID; `HEAD` points at the current branch (or a commit: detached HEAD).
- **Merge vs rebase**: merge creates a commit with two parents, keeping history; rebase replays your commits on a new base, giving linear history and new IDs. Rule: rebase private branches, never rewrite shared history.
- **Interactive rebase**: `git rebase -i main` to squash, reorder, reword before review.
- **reset**: `--soft` (move branch, keep staged), `--mixed` (default; keep files), `--hard` (discard changes).
- **Recovery**: `git reflog` → `git reset --hard HEAD@{3}` or `git branch rescue <id>`.
- **bisect**: `git bisect start BAD GOOD; git bisect run ./test.sh` (exit 0 good, 1–127 bad, 125 skip).
- **History search**: `git log -S 'symbol'` (pickaxe), `git log -L :func:file.cpp` (function history), `git blame -w -C`.
- **worktree**: `git worktree add ../main-build main` for a second checkout sharing the object store.
- **Others**: `stash`, `cherry-pick`, `revert` (undo by new commit), `git add -p` (partial staging), `git commit --fixup` + `rebase --autosquash`.

## In my work
LLVM upstream requires a linear history (PRs squashed or rebased); downstream forks (vendor LLVM/MLIR) rebase or merge from upstream regularly, and bisecting across those merges is how regressions get pinned to an upstream change.

## Across the industry
| Workflow | Where |
|---|---|
| PR + squash/rebase merge | LLVM (GitHub), most open source |
| Stacked diffs | Meta (Phabricator/Sapling), Graphite users |
| Monorepo, Gerrit | Google, Android, Chromium |

## Gotchas
- `git push --force` on a shared branch destroys others' work; use `--force-with-lease`.
- A rebase with conflicts in many commits: resolve once with `rerere` enabled.
- Large binaries bloat history forever; use Git LFS or keep them out.

## Recall
- Q:: What is HEAD? ;; A:: A pointer to the current commit or branch.
- Q:: What does git stash do? ;; A:: Saves uncommitted changes and cleans the working tree.
- Q:: How do you squash commits? ;; A:: Interactive rebase (or git reset --soft and recommit).
- Q:: What is a fast-forward merge? ;; A:: Moving the branch pointer forward when no divergent commits exist.
- Q:: Automate bisect with a test? ;; A:: git bisect run ./test.sh.

## You can now…
- [ ] Explain commits, trees, blobs, refs and HEAD
- [ ] Rebase interactively and recover lost commits with reflog
- [ ] Automate a bisect with a test script

## References
- Pro Git (git-scm.com/book), chapters 2, 3, 7 and 10
- git documentation: git-bisect, git-rebase, git-reflog
- LLVM documentation: GitHub workflow

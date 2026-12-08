---
title: "Linux shell and environment"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Linux shell and environment

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** bash, pipes and redirection, environment variables, ssh, tmux, Docker basics, remote development

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- The shell runs programs and connects them: `|` pipes output to input, `>` / `>>` redirect to files, `2>&1` merges stderr.
- Find and filter: `grep`/`rg` for text, `find` for files, `xargs` to pass results on, `sort | uniq -c` to count.
- Environment variables (`PATH`, `LD_LIBRARY_PATH`) control which programs and libraries are found; `export` makes them visible to children.
- Remote work: `ssh` with keys, `tmux` to keep sessions alive, `rsync` to copy efficiently.
- **Docker** packages a toolchain into an image so builds are reproducible; mount your source with `-v`.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you find which process uses a port?* — `ss -ltnp` (or `lsof -i :PORT`).
2. *What does `2>&1` do?* — Redirects stderr to wherever stdout currently goes.
3. *Why use tmux on a remote machine?* — The session survives disconnects, so long builds keep running.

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
- Q:: Count occurrences of each line in a file? ;; A:: sort file | uniq -c | sort -rn.
- Q:: What does LD_LIBRARY_PATH do? ;; A:: Adds directories for the dynamic loader to search for shared libraries.
- Q:: Difference between > and >>? ;; A:: > overwrites the file; >> appends.
- Q:: Run a command over every file find returns? ;; A:: find … -print0 | xargs -0 cmd (or find … -exec cmd {} +).
- Q:: How do you make a build reproducible across machines? ;; A:: Pin the toolchain in a Docker image (or similar) and build inside it.

## You can now…
- [ ] TODO

## References
TODO

---
title: "Linux shell and environment"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Linux shell and environment

> **Prereqs:** none · **Home of:** shell and remote development · **Used by:** [other tools](../09-debugging-profiling/09-other-tools.md), [building LLVM and MLIR](../08-build-and-codebases/03-building-llvm-and-mlir.md)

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
Compiler and kernel work happens in terminals on remote Linux boxes with accelerators attached. Fluency with pipes, search, environment variables, ssh, tmux and containers saves hours every week, and some interviews include shell tasks.

## Mental model
Every program reads stdin, writes stdout and stderr, and returns an exit code. The shell wires programs together and passes them environment variables.
```
cmd1 2>&1 | grep -v warn | sort | uniq -c | sort -rn | head    # pipeline of small tools
exit code: 0 = success; used by &&, ||, if, set -e
```

## Core concepts
- **Redirection**: `>` overwrite, `>>` append, `2>` stderr, `2>&1` merge, `< file` stdin, `<<'EOF'` here-doc, `| tee log` copy to file.
- **Text tools**: `grep -rn`, `rg`, `sed -n '10,20p'`, `awk '{print $2}'`, `cut -d, -f3`, `sort -k2 -n`, `uniq -c`, `wc -l`, `head/tail -f`, `jq` for JSON.
- **Files**: `find . -name '*.mlir' -mtime -1`, `xargs -0`, `du -sh *`, `df -h`, `ls -lhS`.
- **Processes**: `ps aux`, `top`/`htop`, `kill -9`, `jobs/fg/bg`, `nohup`, `nproc`, `taskset -c 0-7`.
- **Environment**: `export PATH=$HOME/llvm/bin:$PATH`; `LD_LIBRARY_PATH` (loader search), `CC/CXX`, `PYTHONPATH`; `env`, `which`, `type`.
- **Scripting**: `set -euo pipefail` at the top; quote variables (`"$f"`); `for f in *.ll; do …; done`; `$(cmd)` substitution; `[[ -f x ]]` tests.
- **ssh**: keys (`ssh-keygen -t ed25519`, `ssh-copy-id`), `~/.ssh/config` host aliases, `-L 8888:localhost:8888` port forwarding, `ProxyJump` through bastions; `rsync -avz --progress` to copy; `scp` for one-offs.
- **tmux**: sessions survive disconnects: `tmux new -s build`, detach `Ctrl-b d`, `tmux attach -t build`, split panes.
- **Docker**: `docker run --rm -it -v $PWD:/src -w /src image bash`; `--device` or `--gpus all` for accelerators; Dockerfiles pin the toolchain.

## In my work
NPU development boxes (Ryzen AI laptops, VEK280 boards) are usually reached over ssh; long LLVM/mlir-aie builds run in tmux; toolchain versions are pinned in containers so compiler results are reproducible across the team and CI.

## Across the industry
| Need | Tool |
|---|---|
| Faster search | ripgrep, fd |
| Persistent sessions | tmux, screen, mosh |
| Reproducible environments | Docker/Podman, Nix, conda/uv for Python |
| Remote editing | VS Code Remote-SSH, neovim over ssh |

## Gotchas
- Unquoted variables break on spaces and glob characters.
- `LD_LIBRARY_PATH` overrides can load the wrong library version silently.
- `set -e` doesn't catch failures inside pipelines without `pipefail`.

## Recall
- Q:: Count occurrences of each line in a file? ;; A:: sort file | uniq -c | sort -rn.
- Q:: What does LD_LIBRARY_PATH do? ;; A:: Adds directories for the dynamic loader to search for shared libraries.
- Q:: Difference between > and >>? ;; A:: > overwrites the file; >> appends.
- Q:: Run a command over every file find returns? ;; A:: find … -print0 | xargs -0 cmd (or find … -exec cmd {} +).
- Q:: How do you make a build reproducible across machines? ;; A:: Pin the toolchain in a Docker image (or similar) and build inside it.

## You can now…
- [ ] Build pipelines to search, filter and count text
- [ ] Set up ssh keys, config aliases, tunnels and tmux sessions
- [ ] Run a pinned toolchain in Docker with source mounted

## References
- GNU Bash manual
- The Linux Command Line (William Shotts)
- tmux and OpenSSH manuals
- Docker documentation

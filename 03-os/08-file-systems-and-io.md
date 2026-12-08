---
title: "File systems and I/O"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# File systems and I/O

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** inodes, VFS, page cache, journaling, blocking vs async I/O, epoll, io_uring, zero-copy

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Files are **inodes** (metadata + block pointers); directories map names to inodes.
- The **VFS** gives one interface over many file systems; the **page cache** keeps file data in RAM.
- **Journaling** writes metadata (or data) changes to a log first so crashes don't corrupt the file system.
- I/O models: blocking, non-blocking, multiplexed (**epoll**), and asynchronous (**io_uring**: submission and completion rings shared with the kernel).
- **Zero-copy** (sendfile, mmap, splice) avoids copying data through user space.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is io_uring faster?* — Requests and completions go through shared ring buffers, batching many operations per syscall or none at all with polling.
2. *What does journaling protect against?* — Inconsistent metadata after a crash in the middle of an update.
3. *What is the page cache?* — Kernel memory caching file contents, so repeated reads avoid disk and writes can be deferred.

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
- Q:: What is an inode? ;; A:: A file's metadata and pointers to its data blocks.
- Q:: What does epoll do? ;; A:: Waits efficiently for readiness events on many file descriptors.
- Q:: What is O_DIRECT? ;; A:: I/O that bypasses the page cache.
- Q:: What does fsync do? ;; A:: Flushes a file's dirty data and metadata to stable storage.
- Q:: Example zero-copy call? ;; A:: sendfile.

## You can now…
- [ ] TODO

## References
TODO

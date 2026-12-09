---
title: "File systems and I/O"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# File systems and I/O

> **Prereqs:** [OS basics](01-os-basics.md), [memory management](06-memory-management.md) · **Home of:** file systems and I/O models · **Used by:** [IPC](09-ipc.md), [networking for AI](../10-dl-fundamentals/13-networking-for-ai.md)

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
Loading multi-GB model weights, reading datasets, writing checkpoints and logs: all go through the file system and the kernel's I/O paths. Knowing about the page cache, `mmap` and async I/O explains why the second model load is fast, why `fsync` is slow and how servers handle thousands of connections.

## Mental model
```
read(fd) → VFS → file system (ext4, xfs, …) → page cache hit? → copy to user buffer
                                               miss → block layer → NVMe driver → device
mmap(file) → page faults map page-cache pages directly into your address space (no copy)
```

## Core concepts
- **Inodes**: metadata (size, owner, permissions, timestamps) + block pointers/extents; directories map names → inode numbers; hard links share an inode; `ls -i`, `stat`.
- **VFS**: common interface (open/read/write/close, dentries, inodes) over ext4, XFS, btrfs, NFS, tmpfs, procfs, FUSE.
- **Page cache**: file data cached in RAM; writes are buffered (dirty pages flushed later by writeback); `fsync`/`fdatasync` force durability; `O_DIRECT` bypasses the cache (databases, some checkpoint writers).
- **Journaling** (ext4, XFS): write intent to a log first so crashes leave metadata consistent; data journaling optional (ordered mode default on ext4). Copy-on-write file systems (btrfs, ZFS) never overwrite in place.
- **I/O models**:
  - blocking read/write (simple; one thread per stream),
  - non-blocking + **epoll** (readiness notification for many fds; event loops in nginx, Node, asyncio),
  - **io_uring** (shared submission/completion rings; batched, truly async file and network I/O with few syscalls),
  - POSIX AIO (legacy).
- **Zero-copy**: `sendfile` (file → socket), `splice`/`tee`, `mmap`; for GPUs, **GPUDirect Storage** DMAs from NVMe to GPU memory.
- **mmap for weights**: `mmap` the weights file; pages load on demand and are shared between processes; formats like safetensors are designed for this.
- **Storage numbers**: NVMe SSD ~3–14 GB/s sequential, ~10–100 µs latency; HDD ~100–250 MB/s, ~5–10 ms seeks.

## In my work
Loading a quantised model for the NPU: `mmap` the weights (fast, shared, lazily loaded), pre-pack once and cache the packed weights on disk so later runs skip both packing and most I/O. The first load after boot is I/O-bound; later loads hit the page cache.

## Across the industry
| Use | Technique |
|---|---|
| LLM weight loading | safetensors + mmap, parallel reads, GPUDirect Storage |
| Training data pipelines | sharded files, async prefetch (DataLoader workers, tf.data) |
| Checkpointing | async writes, O_DIRECT, distributed file systems (Lustre, GPFS, object stores) |
| High-concurrency servers | epoll, io_uring |

## Gotchas
- Benchmarks that read the same file twice measure the page cache, not the disk (drop caches to test cold).
- `write` returning doesn't mean the data is on disk.
- `mmap` on network file systems or with concurrent truncation can SIGBUS.

## Recall
- Q:: What is an inode? ;; A:: A file's metadata and pointers to its data blocks.
- Q:: What does epoll do? ;; A:: Waits efficiently for readiness events on many file descriptors.
- Q:: What is O_DIRECT? ;; A:: I/O that bypasses the page cache.
- Q:: What does fsync do? ;; A:: Flushes a file's dirty data and metadata to stable storage.
- Q:: Example zero-copy call? ;; A:: sendfile.

## You can now…
- [ ] Explain inodes, VFS, page cache and journaling
- [ ] Choose blocking, epoll or io_uring for a workload
- [ ] Load large weight files efficiently with mmap

## References
- OSTEP chapters 39–43
- Jens Axboe, Efficient IO with io_uring (2019)
- man epoll(7), io_uring(7), mmap(2)
- safetensors documentation

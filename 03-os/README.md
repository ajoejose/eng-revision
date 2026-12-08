# Operating systems

Part A — The machine · home of: synchronisation, atomics (OS view), virtual memory (OS view), device drivers

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [OS basics](01-os-basics.md) | brief | 4w | kernel vs user mode, system calls, interrupts vs exceptions vs traps, kernel designs |
| 02 | [Processes and threads](02-processes-and-threads.md) | brief | 4w | PCB, states, context switch cost, fork/exec/wait, copy-on-write, kernel vs user threads, TLS |
| 03 | [Scheduling](03-scheduling.md) | brief | 4w | FCFS, SJF, round robin, priorities, MLFQ, Linux CFS → EEVDF, real-time (RMS, EDF), affinity, NUMA |
| 04 | [Atomics and synchronisation](04-atomics-and-synchronization.md) | core | 1w | race conditions, CAS and LL/SC, mutex, spinlock, semaphore, condition variable, RW lock, futex, producer–consumer, ABA |
| 05 | [Deadlocks](05-deadlocks.md) | brief | 4w | Coffman conditions, prevention, avoidance, detection, priority inversion and inheritance |
| 06 | [Memory management](06-memory-management.md) | brief | 4w | address spaces, paging, multi-level page tables, fragmentation, how malloc works (brk, mmap, arenas) |
| 07 | [Virtual memory](07-virtual-memory.md) | core | 1w | demand paging, page faults, replacement, thrashing, mmap, pinned memory, IOMMU |
| 08 | [File systems and I/O](08-file-systems-and-io.md) | brief | none | inodes, VFS, page cache, journaling, blocking vs async I/O, epoll, io_uring, zero-copy |
| 09 | [Inter-process communication](09-ipc.md) | brief | none | pipes, shared memory, message queues, sockets, signals |
| 10 | [Linux internals](10-linux-internals.md) | brief | 4w | /proc and /sys, ELF, dynamic loader, LD_PRELOAD, cgroups, namespaces |
| 11 | [Device drivers](11-device-drivers.md) | core | 1w | char devices, ioctl, mmap of device memory, IRQ top/bottom halves, kernel DMA API, PCIe BARs and MSI-X, XRT → amdxdna, the accel subsystem |
| 12 | [Real-time operating systems](12-rtos.md) | brief | none | determinism, tasks, queues, semaphores, tick vs tickless, FreeRTOS internals, RTOS vs general-purpose OS |
| 13 | [Boot process](13-boot-process.md) | brief | none | UEFI → bootloader → kernel → init; embedded and Versal boot chains (verify against AMD docs) |
| 14 | [Virtualisation](14-virtualization.md) | brief | none | type 1 vs type 2 hypervisors, containers vs VMs, SR-IOV and passthrough |

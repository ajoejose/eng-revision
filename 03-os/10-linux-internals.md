---
title: "Linux internals"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Linux internals

> **Prereqs:** [processes and threads](02-processes-and-threads.md), [compile and link](../01-foundations/04-compile-and-link.md) · **Home of:** practical Linux internals · **Used by:** [device drivers](11-device-drivers.md), [virtualisation](14-virtualization.md), [other tools](../09-debugging-profiling/09-other-tools.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `/proc` exposes process and kernel state (e.g. /proc/PID/maps, /proc/meminfo); `/sys` exposes devices and drivers.
- Executables are **ELF** files: headers, sections (.text, .data, .bss) and segments the loader maps.
- The **dynamic loader** (ld.so) loads shared libraries at start-up; `LD_PRELOAD` injects a library first to override functions.
- **cgroups** limit and account resources (CPU, memory, I/O); **namespaces** isolate views (PID, network, mount). Together they make containers.
- Useful commands: `top/htop`, `vmstat`, `iostat`, `lsof`, `strace`, `perf`, `dmesg`.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do containers work on Linux?* — Namespaces give a process its own view of PIDs, network, mounts and so on; cgroups cap its resources; an image provides its file system.
2. *What does LD_PRELOAD let you do?* — Load a library before others so its symbols override, e.g. to intercept malloc or trace calls.
3. *Where do you see a process's memory mappings?* — /proc/PID/maps (and smaps for details).

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Debugging performance and deployment issues on Linux means reading what the kernel exposes (/proc, /sys), understanding how binaries load (ELF, ld.so), and knowing how containers isolate things (cgroups, namespaces).

## Mental model
Everything is a file-like interface:
```
/proc/<pid>/{maps,status,fd,limits}   per-process state
/proc/{meminfo,cpuinfo,interrupts}    system state
/sys/class/…, /sys/bus/pci/devices/…  device model (sysfs)
/dev/…                                 device nodes (e.g. /dev/accel/accel0 for NPUs)
```

## Core concepts
- **ELF**: header → program headers (segments the loader maps: LOAD, DYNAMIC, INTERP, TLS) and section headers (.text, .rodata, .data, .bss, .symtab, .debug_*). `readelf -l` / `-S`.
- **Dynamic loading**: the kernel maps the executable and the interpreter (`/lib64/ld-linux-x86-64.so.2`); ld.so loads `NEEDED` libraries searching `RPATH`/`RUNPATH`, `LD_LIBRARY_PATH`, `/etc/ld.so.cache`; resolves symbols lazily via PLT/GOT (unless `-z now`).
- **LD_PRELOAD**: load a library first to interpose functions (malloc tracers, fault injection).
- **/proc/PID/maps**: every mapping with permissions and backing file; `smaps` for per-mapping RSS; `status` for VmRSS, threads, context switches.
- **cgroups v2**: hierarchical resource control: `cpu.max`, `memory.max`, `io.max`; used by systemd and containers.
- **Namespaces**: pid, net, mnt, uts, ipc, user, cgroup: each gives a process an isolated view. Container = namespaces + cgroups + an image filesystem (overlayfs).
- **Kernel modules**: `lsmod`, `modinfo`, `modprobe`; drivers bind to devices listed under `/sys/bus/*/devices`.
- **Observability**: `dmesg -w` (kernel log), `vmstat 1`, `iostat -x`, `pidstat`, `perf`, eBPF tools (`bpftrace`, bcc).

## In my work
The XDNA driver (`amdxdna`) is an upstream Linux **accel** subsystem driver: it appears under `/dev/accel/`, logs to `dmesg`, and its device shows up in `/sys/bus/pci/devices/`. Debugging "device not found" or permission errors starts there; running the NPU stack in a container requires passing the device node and matching driver/firmware versions on the host.

## Across the industry
| Need | Linux mechanism |
|---|---|
| Container GPU/NPU access | device nodes + cgroup device rules (`--device`) |
| Resource limits per job | cgroups v2 (Kubernetes, Slurm) |
| Function interposition | LD_PRELOAD, eBPF uprobes |
| Kernel tracing | ftrace, perf, eBPF |

## Gotchas
- `RPATH` vs `RUNPATH` precedence relative to `LD_LIBRARY_PATH` differs; check with `readelf -d`.
- Containers share the host kernel: the driver and firmware come from the host, not the image.
- `/proc/meminfo` "free" memory is low by design; look at "MemAvailable".

## Recall
- Q:: What is ELF? ;; A:: Executable and Linkable Format: the standard binary format on Linux.
- Q:: What does dmesg show? ;; A:: The kernel log, including driver messages.
- Q:: cgroups vs namespaces? ;; A:: cgroups limit resources; namespaces isolate what a process can see.
- Q:: Which tool lists open files and sockets? ;; A:: lsof.
- Q:: Where are device attributes exposed? ;; A:: /sys (sysfs).

## You can now…
- [ ] Read /proc/PID/maps and status to diagnose memory use
- [ ] Explain how ld.so resolves shared libraries and how LD_PRELOAD works
- [ ] Explain containers as namespaces + cgroups and pass a device into one

## References
- man proc(5), ld.so(8), elf(5), cgroups(7), namespaces(7)
- Linux kernel documentation: accel subsystem
- Brendan Gregg, *Systems Performance* (2nd ed.)

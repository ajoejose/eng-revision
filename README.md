# Engineering revision: AI compilers, NPU kernels and the systems underneath

Notes and practice for ML compiler, kernel and performance engineering. They cover:
- C++ and DSA
- computer architecture, operating systems and embedded systems
- deep learning, accelerators and parallel programming
- compilers, MLIR and kernels
- production engineering and interviews

Each topic starts from how an NPU (AMD XDNA / AI Engine) does it and connects it to GPUs, TPUs and the open-source compiler stacks.

## Three ways to read

| You have… | Read | Start here |
|---|---|---|
| Days before an interview | only the ⚡ 2-minute boxes, as a quiz | [00-crash](00-crash/README.md) |
| Time to learn properly | sections in order, A → D | [SYLLABUS.md](SYLLABUS.md) |
| A deep round coming | the `🔬 P2` sub-sections of the relevant pages | section READMEs |

Learning order: **A — The machine** (01 Foundations · 02 Architecture · 03 OS · 04 Embedded architecture · 05 Embedded software) → **B — Programming** (06 C++ · 07 DSA · 08 Build · 09 Debugging) → **C — The ML domain** (10 DL · 11 Accelerators · 12 Parallel programming · 13 Compilers · 14 MLIR · 15 Kernels · 16 Production) → **D — Career** (17 Landscape · 18 Interview · 19 Prompting). The dependency graph and the reasoning are in [PLAN.md](PLAN.md).

## How each page works

The ⚡ box at the top is the 2-minute version; answer its questions before opening them. The body teaches the topic in depth, and `🔬 P2` sections go further. Every page ends with Recall questions that feed Anki and the quiz.

## Commands

```bash
python3 tools/build_crash.py --path 1w --role kernel   # crash book as a quiz
python3 tools/quiz.py                                  # 3 mixed pages, weakest first
python3 tools/to_anki.py                               # export Recall lines to Anki
python3 tools/progress.py                              # update the table below
python3 tools/check.py                                 # run before every commit
cd labs && cmake -B build && cmake --build build && ctest --test-dir build
```

Requires Python 3.10+ with PyYAML, CMake 3.20+ and a C++20 compiler (the C++ labs build in C++23 mode: GCC 13+ or Clang 17+).

## Progress

<!-- progress:start -->
| Section | Pages | stub | p0 | draft | reviewed | Avg recall |
|---|---|---|---|---|---|---|
| [Foundations](01-foundations/README.md) | 10 | 0 | 0 | 10 | 0 | — |
| [Computer architecture](02-computer-architecture/README.md) | 13 | 0 | 0 | 13 | 0 | — |
| [Operating systems](03-os/README.md) | 14 | 0 | 0 | 14 | 0 | — |
| [Embedded architecture](04-embedded-architecture/README.md) | 9 | 0 | 0 | 9 | 0 | — |
| [Embedded software](05-embedded-software/README.md) | 5 | 0 | 0 | 5 | 0 | — |
| [C++](06-cpp/README.md) | 17 | 0 | 0 | 17 | 0 | — |
| [Data structures and algorithms](07-dsa/README.md) | 15 | 0 | 0 | 15 | 0 | — |
| [Build systems and large codebases](08-build-and-codebases/README.md) | 8 | 0 | 0 | 8 | 0 | — |
| [Debugging and profiling](09-debugging-profiling/README.md) | 9 | 0 | 0 | 9 | 0 | — |
| [Deep learning fundamentals](10-dl-fundamentals/README.md) | 13 | 0 | 0 | 13 | 0 | — |
| [Accelerators and NPUs](11-accelerators/README.md) | 8 | 0 | 0 | 8 | 0 | — |
| [Parallel programming](12-parallel-programming/README.md) | 7 | 0 | 0 | 7 | 0 | — |
| [Compilers](13-compilers/README.md) | 15 | 0 | 0 | 15 | 0 | — |
| [MLIR and ML compilers](14-mlir-ml-compilers/README.md) | 15 | 0 | 0 | 15 | 0 | — |
| [Kernels and HPC](15-kernels-hpc/README.md) | 12 | 0 | 0 | 12 | 0 | — |
| [Production engineering](16-production-engineering/README.md) | 8 | 0 | 0 | 8 | 0 | — |
| [Industry landscape](17-industry-landscape/README.md) | 3 | 0 | 0 | 3 | 0 | — |
| [Interview preparation](18-interview/README.md) | 8 | 0 | 0 | 8 | 0 | — |
| [Effective prompting](19-effective-prompting/README.md) | 1 | 0 | 0 | 1 | 0 | — |
| **Total** | **190** | **0** | **0** | **190** | **0** | |

**Weakest pages (quiz these next):**
- none tested yet
<!-- progress:end -->

## Licence

Notes: [CC BY 4.0](LICENSE.md). Code in `labs/` and `tools/`: [MIT](LICENSE-CODE). Content is written from public sources only.

# Master plan (v3)

> A public knowledge base and practice system for an AI compiler / NPU kernel engineer.
> One set of pages serves three uses: **crash** (interview in days), **depth** (complete understanding),
> **mastery** (top-1% topics). It starts from my own work (XDNA, AI Engine, MLIR-AIE, Versal, XRT,
> embedded) and connects it to how the wider industry solves the same problems.
>
> v3 applies two rounds of review by ten reviewers (student, fresher, professional, elite expert, master
> teacher, interviewer, hiring manager, learning scientist, last-minute candidate, consistency editor).
> The page list lives in [`curriculum.yaml`](curriculum.yaml) and is rendered as [SYLLABUS.md](SYLLABUS.md).

---

## 1. Scope: two tiers, three layers

**190 pages: 82 core, 108 brief.**

| Tier | What it gets | Used for |
|---|---|---|
| **Core** | full template, one running example, lab where useful | what interviews test: kernels, MLIR, compilers, accelerators, parallel programming, LLM/DL, core C++, DSA patterns, debugging |
| **Brief** | the 2-minute box + short but **complete** basics | everything else: OS, embedded, foundations, tooling, landscape. Basics stay clear; depth is linked out |

Every page, core or brief, has the same three layers:

| Layer | Tag | Where | Read when |
|---|---|---|---|
| Crash | P0 | the ⚡ 2-minute box at the top | interview in days |
| Depth | P1 | the body | learning properly |
| Mastery | P2 | `🔬 P2` sub-sections | deep rounds, ongoing |

**Crash and depth don't duplicate each other.** `tools/build_crash.py` pulls the ⚡ boxes for a chosen path
(`72h` / `1w` / `4w`) and role (`compiler` / `kernel` / `runtime`) into one quiz-format crash book. Each page's
`crash:` tag in the curriculum says which path it belongs to: 30 pages in 72h, 91 in 1w, 162 in 4w.

---

## 2. Principles

1. **Basics always clear.** Concepts build from stated fundamentals; [01-foundations](01-foundations/README.md) covers what other sections assume. A ⚡ box never uses a term without a link to where it's taught or to the glossary.
2. **Complete, no gaps.** Each page's "You can now…" list is the gap check. Dense topics get split, not compressed.
3. **Minimal examples.** At most one example per concept; one running example per page; one GEMM thread across the repo (section 5).
4. **Mine → industry.** Vendor-neutral core → how XDNA/AIE does it → how others do it → one comparison table.
5. **One home per concept.** Each shared concept is owned by one page (listed in each section's `home:`); other pages link to it and add only their angle.
6. **Test first, then read.** Recall questions on every page, exported to Anki; confidence comes from recall results, not feelings.
7. **Practice, not just notes.** Drills, mocks and portfolio work run from week 1.
8. **Public-safe and in my voice.** Public sources only; I review and rewrite every page before it goes public.
9. **Dated facts.** Industry figures carry `last_verified`; unverified ones are marked *(verify)*.

---

## 3. Page template

```markdown
---
title / tier / crash / roles / status (stub → p0 → draft → reviewed) / recall_score / last_tested / last_verified
---
# <Topic>
> Prereqs · Home of · Used by

## ⚡ 2-minute version          ← crash layer
TL;DR (≤5 bullets) · Must-know numbers/formulas · Top 3 questions (hidden in <details>, answer first)

## Why it exists                – the problem, one paragraph
## Mental model                 – one analogy + one diagram + where the analogy breaks
## Core concepts                – complete, dependency-ordered, running example woven in
   ### 🔬 P2: …                 – skippable mastery sub-sections
## In my work                   – public sources only + elaboration prompts
## Across the industry          – one comparison table
## Gotchas
## Recall                       – Q:: … ;; A:: …   (≥5, feeds Anki and the quiz)
## You can now…                 – outcome checklist
## Lab                          – where useful
## References                   – 2–3 best sources
```

**Worked example of the standard:** [Performance models and the roofline](02-computer-architecture/10-performance-models.md).
Brief pages keep the ⚡ box, Why, Core concepts, Recall and References, and drop what doesn't apply.

**Done means:** "You can now…" items all explained · ⚡ box stands alone · ≥5 Recall lines · code builds and passes · `tools/check.py` passes · I have reviewed and rewritten it.

---

## 4. Reading order (learning order)

From the machine up. A section only uses ideas from sections before it; the few deliberate exceptions are marked "read after …" on the page.

| Part | Sections |
|---|---|
| A — The machine | 01 Foundations → 02 Architecture → 03 OS → 04 Embedded architecture → 05 Embedded software |
| B — Programming | 06 C++ → 07 DSA → 08 Build and large codebases → 09 Debugging and profiling |
| C — The ML domain | 10 DL fundamentals → 11 Accelerators → 12 Parallel programming → 13 Compilers → 14 MLIR/ML compilers → 15 Kernels (where everything comes together) → 16 Production engineering |
| D — Career | 17 Landscape → 18 Interview → 19 Effective prompting |

Changes from v2, all from review:
- OS moved before embedded (embedded pages use interrupts, semaphores and DMA).
- Accelerators (hardware) before parallel programming (programming it), so CUDA doesn't use warps before they're taught.
- New homes: interrupts and DMA basics (02/11), tensor layouts (01/07), backprop (10/01), calculus (01/06), "what a compute kernel is" (12/01).
- Compile-and-link moved into foundations; compiler graph algorithms moved into compilers; RTOS moved into OS.
- C++ by topic, with one page listing what each standard added (C++11 → C++26).
- GEMM capstone moved to the end of kernels.

```mermaid
graph LR
  F[01 Foundations] --> A[02 Architecture] --> OS[03 OS] --> EA[04 Embedded arch] --> ES[05 Embedded SW]
  A --> EA
  F --> CPP[06 C++] --> DSA[07 DSA]
  CPP --> B[08 Build] --> DBG[09 Debug]
  F --> DL[10 DL]
  A --> ACC[11 Accelerators]
  DL --> ACC
  ACC --> PP[12 Parallel prog]
  CPP --> PP
  OS --> PP
  DSA --> C[13 Compilers]
  A --> C
  B --> C
  C --> M[14 MLIR]
  DL --> M
  PP --> M
  ACC --> K[15 Kernels]
  PP --> K
  M --> K
  K --> P[16 Production]
  DBG --> P
  C --> P
  P --> D[17–19 Career: uses everything]
  CR[00 Crash kit: generated from all ⚡ boxes]
```

---

## 5. The GEMM thread

One matrix multiply, seen from a new angle in each section. **Canonical sizes:** CPU = 1024³ FP32; GPU/accelerator = 4096³ BF16; decode = 8192 × 8192 BF16 GEMV. Numbers stay comparable across pages.

| Section | GEMM teaches |
|---|---|
| 01 | the math: 2·M·N·K, strides and layouts |
| 02 | loop order and caches, arithmetic intensity, the roofline ([done](02-computer-architecture/10-performance-models.md)) |
| 04 | int8 fixed-point GEMM on a Cortex-M with CMSIS-NN |
| 06 | `mdspan` views, `constexpr` tile sizes, a templated micro-kernel |
| 09 | `perf stat` on naive vs tiled: cache misses explain the gap |
| 10 | linear layers and attention (QKᵀ, PV), FLOPs and bytes per token |
| 11 | mapping onto an AIE array, a GPU SM, a TPU systolic array |
| 12 | threaded, CUDA tiled and Triton versions |
| 13 | tiling, interchange and vectorisation as compiler passes |
| 14 | `linalg.matmul` traced through every lowering step |
| 15 | capstone: naive → peak with numbers at each step |
| 16 | validation against NumPy with ULP tolerances; a perf regression gate |

---

## 6. How the work is split

| Who | Does |
|---|---|
| **Claude** | drafts pages to the template, writes labs and tools, runs the checks, verifies facts against sources |
| **Me** | reviews every page, rewrites it in my own voice, fixes what's wrong, adds "In my work" from public sources, does all the practice |

Review time per page: core ≈ 45 min, brief ≈ 15 min, ⚡ box alone ≈ 5 min → about **90 hours** for the whole repo.

---

## 7. Schedule (10–12 h/week: ~5 h pages, ~6 h practice)

### Week 1 — blockers and the crash kit
- [ ] **Blocker:** check the IP / side-project clauses in the contract; get written approval before any public push or upstream PR.
- [ ] Fill `.private-blocklist` with internal names (enforced by `tools/check.py`).
- [ ] Resume and LinkedIn rewrite (private repo) — needed before applying in week 3.
- [ ] Crash kit: numbers verified, top-20 practised, paths ready.
- [x] ⚡ boxes + Recall lines for the 29 `72h` pages.

### Weeks 2–3 — rest of Pass 1
- [x] ⚡ boxes + Recall lines for the 61 `1w` pages → a full 1-week crash book exists.
- [x] ⚡ boxes + Recall lines for every remaining page (all 189 pages now at `p0` or better).
- [ ] Start applying (week 3).

### Weeks 4–18 — Pass 2, depth in interview-value order (≈ 5–6 pages reviewed per week)

- [x] **Fact check (Dec 2026):** all *(verify)* markers resolved against vendor datasheets and official docs; hardware table in `00-crash/numbers.md` rebuilt.
- [x] **Drafted:** all 189 pages written in full: 81 core and 108 brief (Dec 2026).
- [x] **06 C++ rewritten in depth** (Dec 2026): every page expanded (P2 sections filled, code-reading Recall), new core page [smart pointers and ownership](06-cpp/05-smart-pointers-and-ownership.md) (pages 05–16 renumbered to 06–17), and [`labs/cpp`](labs/cpp/README.md): one self-checking, sanitizer-clean lab per page plus UB demos.
- [ ] **Literate pages (prototype on 06/10):** [`06-cpp/10-memory-model-and-atomics.cpp`](06-cpp/10-memory-model-and-atomics.cpp) is the page and the lab in one file; [`tools/literate.py`](tools/literate.py) generates the `.md`, `tools/check.py` fails if it's stale, CMake runs it in `ctest`. Decide after using it whether to convert the other code-heavy C++ pages (03, 05, 11, 12, 15).
- [ ] **Pass 2 review:** my own read-through of each page (status draft → reviewed), rewriting in my own voice and recording recall scores with `tools/quiz.py`.
Build order differs from reading order on purpose: the most valuable sections first.

| Weeks | Sections |
|---|---|
| 4–5 | 15 Kernels, 11 Accelerators |
| 6–7 | 12 Parallel programming, 14 MLIR |
| 8–9 | 13 Compilers, 10 DL fundamentals |
| 10–11 | 06 C++, 02 Architecture, 07 DSA pages |
| 12–13 | 16 Production, 09 Debugging, 03 OS |
| 14–16 | 08 Build, 01 Foundations, 04 + 05 Embedded |
| 17–18 | 17 Landscape, 18 Interview, 19 Prompting |

### Ongoing — Pass 3
`🔬 P2` sub-sections, driven by the target companies' tracks.

**Slack:** every 4th week is light (Anki and quiz only). On a heavy work week, the minimum is 15 minutes of Anki a day.

---

## 8. Daily and weekly routines

**Daily (≈ 30 min, before any new material)**
1. Anki due cards (`python3 tools/to_anki.py`, then import `out/anki.tsv`).
2. `python3 tools/quiz.py` — 3 pages from 3 different sections, weakest and oldest first; scores are written back to the pages.
3. Blank-recall one page from its headings, then check.
4. One timed DSA problem from a mixed set.

**Weekly**
- One recorded 90-second spoken answer (top-20 or a project story).
- One mock interview (coding or design) from week 3; at least 4 with engineers from target companies.
- Two GPU drills (CUDA/Triton, 45 min, written before compiling, then profiled).
- `python3 tools/progress.py` to update the README tracker.

**Practice targets by week 18:** ~120–150 DSA problems · ~30 GPU drills · ~15 mocks · the systems-coding bank (toy DCE, list scheduler, linear-scan allocator, pool allocator, LRU, thread-safe queue).

---

## 9. Portfolio (public proof) with dates

| By | Deliverable |
|---|---|
| Week 6 | CUDA + Triton GEMM reaching 70–80% of cuBLAS, roofline-backed write-up |
| Week 10 | FlashAttention forward in Triton, with a write-up |
| Week 12 | First merged upstream PR (mlir-aie, IREE, Triton or LLVM/MLIR; a test or doc fix counts) |
| Week 16 | Toy MLIR dialect lowered to LLVM with lit tests; a second merged PR |
| Ongoing | 2 blog-style write-ups taken from the best pages |

GPU access: Colab or cloud spot instances ([08/08](08-build-and-codebases/08-getting-hardware.md)).

---

## 10. Public and private

**This repo (public).**
- Pages are pushed when they reach `reviewed`; stubs and drafts stay on a local `wip` branch until then, so the public tree never looks half-empty.
- Licences: notes CC BY 4.0, code MIT.
- Diagrams are drawn by me, not copied.
- No emoji-heavy, templated "AI look" in the final text.

**Never public:** internal performance numbers, unreleased hardware details, roadmaps, internal tool or project names, customers, work code. `tools/check.py` blocks terms listed in `.private-blocklist`.

**Private companion repo (`eng-revision-private`)**:
- project stories with real numbers
- resume and LinkedIn
- company tracks (3–4 targets)
- application tracker
- relocation and net-savings comparison
- negotiation notes
- contract notes (notice period, IP clauses, references)

---

## 11. Tools

| Command | Does |
|---|---|
| `python3 tools/scaffold.py` | creates stubs, section indexes and SYLLABUS.md from curriculum.yaml (never overwrites) |
| `python3 tools/build_crash.py --path 72h --role kernel` | quiz-format crash book from the ⚡ boxes |
| `python3 tools/to_anki.py` | all Recall lines → `out/anki.tsv`, tagged by section, tier, crash path and role |
| `python3 tools/quiz.py` | interleaved recall quiz; writes `recall_score` and `last_tested` |
| `python3 tools/progress.py` | updates the README progress table and weakest-pages list |
| `python3 tools/check.py` | structure, links, Recall counts, confidentiality blocklist |
| `cd labs && cmake -B build && cmake --build build && ctest --test-dir build` | builds and tests the labs |

---

## 12. Decisions taken with defaults (change any time)

| Decision | Default used |
|---|---|
| Scope | tiered: 82 core + 108 brief |
| Hours | 10–12 h/week |
| Public at first | only `reviewed` pages; everything else stays on `wip` |
| Target companies | not chosen yet — company tracks wait in the private repo |
| Interview language | C++ for coding rounds, Python for ML-framework rounds (change in 18/01) |

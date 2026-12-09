---
title: "Questions to ask"
tier: brief
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Questions to ask

> **Prereqs:** none · **Home of:** questions to ask interviewers · **Used by:** [behavioural and seniority](06-behavioural-and-seniority.md), [leveling](07-leveling.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Ask questions that show you understand the work and help you decide: **the problem, the team, how work is judged, and growth.**
- For engineers: what's hardest in the stack right now, how kernels or passes get tested and benchmarked, how much is upstream vs internal.
- For managers: what success looks like at 6 and 12 months, how priorities are set, how the team grew, what the last promotion looked like.
- For recruiters: level and band, interview loop, timeline, relocation and visa support, remote policy.
- Ask at least one question per interviewer; never "no questions".

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Good question for an engineer interviewer?* — "What's the hardest performance or correctness problem your team hit in the last few months, and how did you find it?"
2. *Good question for a hiring manager?* — "What would make someone in this role clearly successful after a year?"
3. *What should you settle with the recruiter early?* — Level and band, the loop structure, timeline, and relocation or visa support.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
The last ten minutes of every round are yours. Interviewers use them to judge whether you understand the work and how senior you think; you use them to find out whether the job is worth taking. With a goal of high-quality work and the best savings after tax, the questions are also your only chance to learn the real level, scope and pay structure before an offer.

## Mental model
You are interviewing the team as much as they interview you. Each question should either **show** something (you understand compilers, kernels or production) or **reveal** something you need for the decision (scope, quality, money, growth). A question that does neither is wasted.

```
who you're talking to     what they know best          what you're really testing
engineer                → the stack, the daily pain  → engineering quality, ownership
hiring manager          → scope, priorities, growth  → whether the role is real and senior
skip-level / director   → strategy, funding          → whether the team will exist in 2 years
recruiter               → level, band, process       → money, timeline, relocation
```

## Core concepts
**For engineers** (pick two):
- "What's the hardest performance or correctness bug you hit recently, and how did you find it?"
- "How does a new kernel or pass get from idea to production? What's tested, benchmarked and reviewed?"
- "How much of the stack is upstream (MLIR, LLVM, Triton) vs internal forks? How do you keep up with upstream?"
- "What does the on-call or customer-escalation load look like?"

**For the hiring manager:**
- "What would make someone in this role clearly successful after 6 and 12 months?"
- "What's the biggest open technical problem the team owns that nobody is working on yet?"
- "How are priorities set between customer requests, performance targets and new hardware bring-up?"
- "What did the last promotion on this team look like?"

**For a director or skip-level:** "How does this team's work show up in the company's results? What's the hardware roadmap it supports?"

**For the recruiter** (early, before the onsite): level and band, base vs bonus vs equity and its vesting, the interview loop, timeline, relocation and visa support, remote policy. For international offers, ask for the full package in writing so you can compare after tax and cost of living.

## In my work
Moving from contract NPU compiler work to a product company, the questions that matter most: does the team own a compiler or kernel library end to end, which hardware generation it targets, and whether the role is a full-time employee position with equity. Asking "how much is upstream?" also shows you know the MLIR ecosystem.

## Across the industry
| Company type | Ask about | Red flag answer |
|---|---|---|
| Big GPU/CPU vendor | team scope, which product, upstream policy | "we're still figuring out the roadmap" |
| Hyperscaler (TPU, Trainium, MTIA) | how the compiler team works with model teams | no access to production workloads |
| Startup | runway, customers, who writes the compiler | "the founders do all the architecture" |
| Edge/mobile NPU | toolchain ownership, customer support load | constant firefighting with no roadmap |

## Gotchas
- Don't ask things you could read on the website; it signals no preparation.
- Don't negotiate pay with engineers; keep money for the recruiter.
- Write down the answers after each round; they blur by the fifth interview.
- Ask the same "what does success look like" question to two people; different answers mean the role isn't defined.

## Recall
- Q:: Four themes for questions to ask? ;; A:: The problem, the team, how work is judged, growth.
- Q:: Question that reveals engineering quality? ;; A:: How kernels or compiler changes are tested, benchmarked and reviewed before merging.
- Q:: Question about career growth? ;; A:: What the last promotion on the team looked like and what it took.
- Q:: When do you ask about level and pay? ;; A:: With the recruiter, early, before the onsite.
- Q:: What's the one thing never to say at the end? ;; A:: "I have no questions."

## You can now…
- [ ] Ask two strong questions to an engineer, a manager and a recruiter without notes
- [ ] Tell which answers are red flags for scope, quality or stability
- [ ] Collect the full compensation details needed to compare offers after tax

## References
- Gayle Laakmann McDowell, *Cracking the Coding Interview*, chapter on questions to ask
- levels.fyi (public compensation data by level)

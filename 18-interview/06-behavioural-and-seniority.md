---
title: "Behavioural and seniority signals"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Behavioural and seniority signals

> **Prereqs:** none · **Home of:** behavioural answers and seniority signals · **Used by:** crash paths; full stories live in the private repo

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Answer with **STAR**: situation (short), task, **actions (most of the time)**, result with numbers, then what you learned.
- Prepare 5–6 stories that can each answer several questions: hardest problem, conflict, failure, leading without authority, learning fast, a decision under ambiguity.
- **Senior signals**: owning something end to end, choosing between options with reasons, influencing other teams, mentoring, and fixing the process, not just the bug.
- Say "I" for your part and "we" for the team's; be specific about your decisions.
- Have a 60-second introduction and a clear answer to "why are you leaving?" and "why us?" (stories and company notes stay private).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Tell me about the hardest problem you solved.* — Pick one with technical depth and a measurable result: context in two sentences, what made it hard, the options you weighed, what you did, the numbers, and what you'd do differently.
2. *Tell me about a failure.* — A real one with stakes; take ownership, explain the cause, what you changed afterwards, and the evidence that the change worked.
3. *How do you show seniority as a contractor?* — Focus on scope and impact: decisions you owned, systems you designed, teams you influenced and people you helped, regardless of employment type.

</details>
<!-- p0:end -->

---

## Why it exists

Behavioural rounds decide level as much as technical ones: interviewers look for ownership, judgement, influence and growth. Engineers often under-prepare them and tell vague stories. A small set of well-structured, rehearsed stories with numbers covers most questions and shows senior-level scope, which matters especially when your title came through a vendor or contract arrangement.

## Mental model

A short, well-edited documentary about a real project: a clear setting, your role, the key decisions and why, measurable results, and what you learned. Interviewers should be able to repeat your story to the hiring committee.

```
 STAR(+L)
   Situation  1–2 sentences: context, scale, why it mattered
   Task       what you owned
   Action     60% of the time: decisions, alternatives, how you worked with others
   Result     numbers: speed-up, latency, adoption, time saved
   Learning   what you'd do differently, what changed afterwards
```

**Where the analogy breaks:** interviewers interrupt with follow-ups, so stories must hold up under questioning, not just be told.

## Core concepts

### 1. The story set
Prepare 5–6 stories that together cover: hardest technical problem, a failure, a conflict or disagreement, leading without authority, ambiguity (unclear requirements), learning something fast, mentoring or helping others, and a decision you drove. Two of them should be **flagship** stories that survive a 45–60 minute deep dive.

### 2. Senior signals
- **Ownership:** you drove something end to end, including the unglamorous parts.
- **Judgement:** you chose between options with reasons and data.
- **Influence:** you changed what other people or teams did.
- **Multiplying others:** mentoring, tools, docs, process improvements.
- **Impact with numbers.**

### 3. Delivery
"I" for your actions, "we" for the team's; about two minutes per story; specific details (names of components, numbers); honest about failures with what you changed afterwards.

### 4. Standard questions
"Tell me about yourself" (60–90 seconds: current scope, strongest achievement, why this role); "why are you leaving?" (positive, forward-looking); "why us?" (specific to their product and stack); "what are you looking for?".

### 5. Contractor and vendor context
Describe scope and impact plainly ("I owned X for AMD's XDNA compiler team as a contract engineer"), focus on decisions and results, and avoid confidential details: use public descriptions of the product and generic descriptions of internal systems.

### Running example (structure only; real details stay in the private repo)
Situation: a key model ran far below target on the NPU. Task: I owned finding and fixing the bottleneck. Action: profiled with traces, found data movement starving the compute tiles, redesigned the tiling and buffering, coordinated with the runtime team for a transfer change. Result: an N× speed-up and the approach reused for other models. Learning: built a profiling checklist that the team adopted.

### 🔬 P2: Staff-level stories
Setting technical direction across teams, influencing roadmaps, handling disagreement with senior stakeholders, and trading off short-term delivery against long-term architecture.

## In my work

Prompts:
- Draft your flagship stories in the private repo, then write public-safe one-line summaries here.
- Record a 90-second "tell me about yourself" and check it covers scope, impact and direction.

## Across the industry

| Company | Behavioural framework |
|---|---|
| Amazon | Leadership Principles (explicitly scored) |
| Google | "Googleyness" and leadership |
| Meta | signal areas (conflict, ambiguity, growth) |
| Startups | ownership, speed, breadth |

## Gotchas

- **"We" stories** where your contribution is unclear.
- **No numbers.**
- **Blaming others** in conflict or failure stories.
- **Sharing confidential details.**

## Recall
- Q:: What does STAR stand for? ;; A:: Situation, Task, Action, Result.
- Q:: Where should most of a STAR answer go? ;; A:: Actions: what you did and why.
- Q:: Name four senior signals. ;; A:: End-to-end ownership, reasoned trade-offs, cross-team influence, mentoring (also handling ambiguity).
- Q:: How long should a behavioural answer be? ;; A:: About 2 minutes, with room for follow-ups.
- Q:: Why prepare stories that cover several questions? ;; A:: So 5–6 well-practised stories can answer most behavioural prompts without improvising.

## You can now…
- [ ] Structure stories with STAR(+L) and keep them to about two minutes.
- [ ] Prepare a story set that covers the common questions.
- [ ] Show senior signals (ownership, judgement, influence, multiplying others).
- [ ] Talk about contractor/vendor work clearly and safely.

## References
- Tech Interview Handbook: behavioural interview guide.
- Amazon Leadership Principles (amazon.jobs).
- W. Larson, *Staff Engineer: Leadership beyond the management track*.

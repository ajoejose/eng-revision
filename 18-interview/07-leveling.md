---
title: "Leveling"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Leveling

> **Prereqs:** [behavioural and seniority](06-behavioural-and-seniority.md) · **Home of:** leveling · **Used by:** [questions to ask](08-questions-to-ask.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Levels map roughly across companies (e.g. Google L4/L5/L6 ≈ Meta E4/E5/E6 ≈ senior/staff tracks); check levels.fyi for specifics.
- Senior expectations: independently owns significant projects end to end, makes sound technical decisions, mentors, influences beyond the team.
- Staff: sets technical direction across teams, solves ambiguous problems with broad impact.
- Level is decided by interview signals: design depth, scope of past work, and how you describe decisions and impact.
- Negotiate level before compensation; a level difference matters more than a salary difference.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What distinguishes senior from mid-level in interviews?* — Scope and autonomy: owning ambiguous projects end to end, making and defending trade-offs, and influencing others, shown with concrete examples.
2. *How do you avoid being down-levelled?* — Show scope: decisions you owned, systems you designed, measurable impact and cross-team influence; prepare design rounds at that level.
3. *Why negotiate level first?* — Level sets the compensation band, refreshers and future growth, which outweigh a one-time salary bump.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
The level you're hired at sets pay bands, scope and promotion timeline for years. With about 5.5 years of experience in a specialised field, you're near the senior boundary at most companies, where the gap between two adjacent levels can be larger than any salary negotiation.

## Mental model
Levels measure **scope of impact and independence**, not years:
```
junior   → solves well-defined tasks with guidance
mid      → owns features independently
senior   → owns a significant project/area end to end; makes the technical calls; mentors
staff    → sets direction across teams; solves ambiguous problems with org-wide impact
principal→ shapes company/industry direction
```

## Core concepts
| Rough band | Google | Meta | Amazon | Microsoft | AMD | Apple |
|---|---|---|---|---|---|---|
| Entry | L3 | E3 | SDE I (L4) | 59–60 | MTS (entry) | ICT2 |
| Mid | L4 | E4 | SDE II (L5) | 61–62 | MTS | ICT3 |
| Senior | L5 | E5 | SDE III (L6) | 63–64 | SMTS | ICT4 |
| Staff | L6 | E6 | Principal (L7) | 65–67 | PMTS | ICT5 |
Mappings are approximate; check levels.fyi for current bands and pay by location.

- **What decides level**: design/domain rounds (depth, trade-offs, handling ambiguity), how you describe past scope ("I owned X, decided Y, it achieved Z"), and references to cross-team influence.
- **Senior signals**: you chose the approach and can defend alternatives; you shipped something used by others; you unblocked or mentored people; you handled a production problem end to end.
- **Staff signals**: you defined what the team should build; your work changed how other teams operate (a compiler infrastructure others build on, a methodology adopted across teams).
- **Negotiation**: ask the recruiter for the target level early; if under-levelled, ask what evidence would support the higher level and offer it (another design round, references). A level up typically changes total compensation more than any in-band negotiation.
- **Titles at startups** are inflated; compare scope and equity, not titles.

## In my work
Framing NPU compiler work for a senior level: own the story of one significant piece end to end (e.g. a kernel family or a lowering path for a model class): what problem, which design you chose and why, what numbers changed, who else used it. Contract roles can under-signal scope; spell out ownership explicitly.

## Across the industry
| Company type | Level emphasis |
|---|---|
| Big tech | formal ladders, calibrated committees |
| Chip vendors (AMD, NVIDIA, Intel, Qualcomm) | technical depth, domain expertise weighs heavily |
| Startups | breadth, speed, ownership; levels looser |

## Gotchas
- Accepting a lower level "to get in" often costs a year or more to recover.
- Over-claiming team results as your own is visible in follow-up questions.
- Different countries' offices of the same company may have different bands; compare after tax and cost of living.

## Recall
- Q:: Google's senior level? ;; A:: L5.
- Q:: Meta's senior level? ;; A:: E5.
- Q:: Where to compare levels and pay? ;; A:: levels.fyi.
- Q:: Staff-level signal? ;; A:: Setting technical direction across teams.
- Q:: Which round most affects level? ;; A:: System or domain design rounds, along with how you describe past scope.

## You can now…
- [ ] Map levels across major companies
- [ ] Describe past work with senior-level signals
- [ ] Negotiate level before compensation

## References
- levels.fyi
- Will Larson, *Staff Engineer*
- Tanya Reilly, *The Staff Engineer's Path*

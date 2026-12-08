#!/usr/bin/env python3
"""Create page stubs, section indexes and SYLLABUS.md from curriculum.yaml.

Never overwrites a page that already exists, so it is safe to re-run after
editing the curriculum.

    python3 tools/scaffold.py
"""
from __future__ import annotations

import json
from collections import Counter

from common import ROOT, load_curriculum

STUB = """---
title: {qtitle}
tier: {tier}
crash: {crash}
roles: [{roles}]
status: stub          # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# {title}

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** {covers}

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- TODO

**Must-know numbers and formulas**
- TODO (delete if none)

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *TODO question?* — TODO answer
2. *TODO question?* — TODO answer
3. *TODO question?* — TODO answer

</details>
<!-- p0:end -->

---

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
- Q:: TODO ;; A:: TODO

## You can now…
- [ ] TODO

## References
TODO
"""

BRIEF_NOTE = "\n<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->\n"


def main() -> None:
    sections, pages = load_curriculum()
    created = 0
    for p in pages:
        p.path.parent.mkdir(parents=True, exist_ok=True)
        if not p.path.exists():
            text = STUB.format(title=p.title, qtitle=json.dumps(p.title, ensure_ascii=False), tier=p.tier, crash=p.crash,
                               roles=", ".join(p.roles), covers=p.covers)
            if p.tier == "brief":
                text = text.replace("\n## Why it exists", BRIEF_NOTE + "\n## Why it exists", 1)
            p.path.write_text(text)
            created += 1

    # Section index pages
    for s in sections:
        sp = [p for p in pages if p.section == s["id"]]
        lines = [f"# {s['title']}", "",
                 f"Part {s['part']} · home of: {', '.join(s['home']) or '—'}", "",
                 "| # | Page | Tier | Crash path | Covers |", "|---|---|---|---|---|"]
        for p in sp:
            lines.append(f"| {p.slug[:2]} | [{p.title}]({p.slug}.md) | {p.tier} | {p.crash} | {p.covers} |")
        (ROOT / s["id"] / "README.md").write_text("\n".join(lines) + "\n")

    # Syllabus
    tiers = Counter(p.tier for p in pages)
    out = ["# Syllabus", "",
           "Generated from `curriculum.yaml` by `tools/scaffold.py`. Edit the YAML, not this file.", "",
           f"**{len(pages)} pages:** {tiers['core']} core (full depth) · {tiers['brief']} brief (2-minute box + basics)", ""]
    part = None
    for s in sections:
        if s["part"] != part:
            part = s["part"]
            out += [f"## Part {part}", ""]
        sp = [p for p in pages if p.section == s["id"]]
        c = Counter(p.tier for p in sp)
        out += [f"### [{s['title']}]({s['id']}/README.md) — {c['core']} core, {c['brief']} brief", ""]
        for p in sp:
            tag = "**core**" if p.tier == "core" else "brief"
            crash = "" if p.crash == "none" else f" · crash {p.crash}"
            out.append(f"- [{p.title}]({p.rel}) · {tag}{crash}")
        out.append("")
    (ROOT / "SYLLABUS.md").write_text("\n".join(out))
    print(f"{len(pages)} pages ({tiers['core']} core, {tiers['brief']} brief); {created} stubs created")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Update the progress table in README.md and list the weakest pages.

    python3 tools/progress.py
"""
from __future__ import annotations

import re
from collections import Counter, defaultdict

from common import ROOT, load_curriculum, read_meta

START, END = "<!-- progress:start -->", "<!-- progress:end -->"
STATUSES = ["stub", "p0", "draft", "reviewed"]


def main() -> None:
    sections, pages = load_curriculum()
    by_sec = defaultdict(list)
    for p in pages:
        p.meta = read_meta(p.path.read_text())
        by_sec[p.section].append(p)

    rows = ["| Section | Pages | " + " | ".join(STATUSES) + " | Avg recall |",
            "|---|---|" + "---|" * len(STATUSES) + "---|"]
    total = Counter()
    for s in sections:
        sp = by_sec[s["id"]]
        c = Counter(p.meta.get("status", "stub") for p in sp)
        total += c
        scores = [p.meta["recall_score"] for p in sp if p.meta.get("recall_score") is not None]
        avg = f"{sum(scores) / len(scores):.0f}%" if scores else "—"
        rows.append(f"| [{s['title']}]({s['id']}/README.md) | {len(sp)} | "
                    + " | ".join(str(c[k]) for k in STATUSES) + f" | {avg} |")
    rows.append(f"| **Total** | **{len(pages)}** | " + " | ".join(f"**{total[k]}**" for k in STATUSES) + " | |")

    tested = [p for p in pages if p.meta.get("recall_score") is not None]
    tested.sort(key=lambda p: (p.meta["recall_score"], str(p.meta.get("last_tested"))))
    weak = [f"- {p.meta['recall_score']}% · {p.meta.get('last_tested')} · [{p.title}]({p.rel})" for p in tested[:10]]
    block = "\n".join(rows) + "\n\n**Weakest pages (quiz these next):**\n" + ("\n".join(weak) or "- none tested yet")

    readme = ROOT / "README.md"
    text = readme.read_text()
    text = re.sub(re.escape(START) + ".*?" + re.escape(END), f"{START}\n{block}\n{END}", text, flags=re.S)
    readme.write_text(text)
    print(f"README progress updated: {dict(total)}")


if __name__ == "__main__":
    main()

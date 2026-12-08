#!/usr/bin/env python3
"""Export every `Q:: … ;; A:: …` line to a tab-separated file for Anki.

Import in Anki with File → Import, "Fields separated by: Tab", and map
field 3 to Tags. Each card is tagged with its section and crash path, so you
can build filtered decks such as `crash::72h` or `sec::06-cpp`.

    python3 tools/to_anki.py            # writes out/anki.tsv
"""
from __future__ import annotations

from common import ROOT, is_placeholder, load_curriculum, recall_lines


def main() -> None:
    _, pages = load_curriculum()
    rows = []
    for p in pages:
        for q, a in recall_lines(p.path.read_text()):
            if is_placeholder(q) or is_placeholder(a):
                continue
            tags = f"sec::{p.section} tier::{p.tier} crash::{p.crash} " + " ".join(f"role::{r}" for r in p.roles)
            rows.append("\t".join(x.replace("\t", " ") for x in (q, f"{a}<br><small>{p.rel}</small>", tags)))
    out = ROOT / "out"
    out.mkdir(exist_ok=True)
    (out / "anki.tsv").write_text("#separator:tab\n#html:true\n#tags column:3\n" + "\n".join(rows) + "\n")
    print(f"out/anki.tsv: {len(rows)} cards")


if __name__ == "__main__":
    main()

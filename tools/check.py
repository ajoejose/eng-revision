#!/usr/bin/env python3
"""Checks to run before every commit (and before anything goes public).

- every page in curriculum.yaml exists, with front matter and 2-minute markers
- pages past `stub` have a filled 2-minute box and at least 5 Recall lines
- relative links resolve
- no words from the private blocklist appear (confidentiality)

    python3 tools/check.py
Blocklist: put one term per line in `.private-blocklist` (git-ignored), e.g.
internal tool names, project codenames, customer names. Exit code 1 on failure.
"""
from __future__ import annotations

import re
import sys

from common import P0_END, P0_START, ROOT, is_placeholder, load_curriculum, p0_block, read_meta, recall_lines

LINK = re.compile(r"\[[^\]]*\]\(([^)#\s]+)(?:#[^)]*)?\)")


def main() -> int:
    errors, warnings = [], []
    _, pages = load_curriculum()
    for p in pages:
        if not p.path.exists():
            errors.append(f"missing page {p.rel} (run tools/scaffold.py)")
            continue
        text = p.path.read_text()
        meta = read_meta(text)
        if not meta:
            errors.append(f"{p.rel}: no front matter")
        if P0_START not in text or P0_END not in text:
            errors.append(f"{p.rel}: missing 2-minute markers")
        if meta.get("status", "stub") != "stub":
            if is_placeholder(p0_block(text)):
                errors.append(f"{p.rel}: status {meta['status']} but the 2-minute box still has TODOs")
            n = len([q for q, _ in recall_lines(text) if not is_placeholder(q)])
            if n < 5:
                errors.append(f"{p.rel}: status {meta['status']} but only {n} Recall lines (need 5)")

    blockfile = ROOT / ".private-blocklist"
    block = [w.strip().lower() for w in blockfile.read_text().splitlines()
             if w.strip() and not w.startswith("#")] if blockfile.exists() else []
    if not block:
        warnings.append("no .private-blocklist yet: add internal names before any public push")

    for md in ROOT.rglob("*.md"):
        if any(part in (".git", "build", "out") for part in md.parts):
            continue
        text = md.read_text()
        for target in LINK.findall(text):
            if target.startswith(("http://", "https://", "mailto:")):
                continue
            if not (md.parent / target).resolve().exists():
                errors.append(f"{md.relative_to(ROOT)}: broken link → {target}")
        low = text.lower()
        for w in block:
            if w in low:
                errors.append(f"{md.relative_to(ROOT)}: contains blocklisted term '{w}'")

    for w in warnings:
        print("warning:", w)
    # literate pages: the generated .md must match its .cpp source
    import literate
    for src in literate.sources():
        md = src.with_suffix(".md")
        if not md.exists() or md.read_text() != literate.render(src):
            errors.append(f"{md.relative_to(ROOT)}: out of date with {src.name} (run tools/literate.py)")

    for e in errors:
        print("error:", e)
    print(f"{len(pages)} pages checked: {len(errors)} errors, {len(warnings)} warnings")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())

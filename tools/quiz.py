#!/usr/bin/env python3
"""Recall quiz in the terminal. Scores come from what you actually recall.

Picks pages mixed across sections (weakest and longest-untested first),
asks their Recall questions, lets you grade yourself, and writes
`recall_score` and `last_tested` back into each page's front matter.

    python3 tools/quiz.py                 # 3 pages from 3 different sections
    python3 tools/quiz.py -n 5 --path 72h
    python3 tools/quiz.py --page 02-computer-architecture/10-performance-models.md
"""
from __future__ import annotations

import argparse
import datetime as dt
import random

from common import ROOT, is_placeholder, load_curriculum, read_meta, recall_lines, write_meta


def priority(meta: dict) -> tuple:
    score = meta.get("recall_score")
    last = meta.get("last_tested") or "0000-00-00"
    return (score if score is not None else -1, str(last))


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("-n", type=int, default=3, help="number of pages")
    ap.add_argument("--path", choices=["72h", "1w", "4w"])
    ap.add_argument("--page", help="quiz one page (path relative to repo root)")
    a = ap.parse_args()

    _, pages = load_curriculum()
    cands = []
    for p in pages:
        if a.page and p.rel != a.page:
            continue
        if a.path and not p.in_path(a.path):
            continue
        text = p.path.read_text()
        qs = [(q, ans) for q, ans in recall_lines(text) if not is_placeholder(q)]
        if qs:
            cands.append((priority(read_meta(text)), p, qs))
    if not cands:
        print("No pages with Recall questions yet.")
        return

    # Interleave: take the weakest page from each section in turn.
    cands.sort(key=lambda c: c[0])
    chosen, seen = [], set()
    for c in cands:
        if c[1].section not in seen:
            chosen.append(c)
            seen.add(c[1].section)
        if len(chosen) == a.n:
            break

    today = dt.date.today().isoformat()
    for _, p, qs in chosen:
        random.shuffle(qs)
        right = 0
        print(f"\n=== {p.title} ({p.rel}) ===")
        for q, ans in qs:
            input(f"\nQ: {q}\n   [answer out loud, then press Enter] ")
            print(f"A: {ans}")
            right += input("   Got it? [y/n] ").strip().lower().startswith("y")
        pct = round(100 * right / len(qs))
        write_meta(p.path, {"recall_score": pct, "last_tested": today})
        print(f"→ {right}/{len(qs)} ({pct}%). Reread only what you missed.")


if __name__ == "__main__":
    main()

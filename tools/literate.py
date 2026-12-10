#!/usr/bin/env python3
"""Generate markdown pages from literate C++ sources.

A literate page is one .cpp file that is both the notes and a compilable,
self-checking lab. The matching .md next to it is generated from it, so edit
the .cpp, never the .md.

Format, line by line:
  //! text      markdown: the text after "//! " is copied to the page as is
  //@ hide      start a region of code that stays out of the page (includes, test harness)
  //@ show      end it
  anything else C++ code; consecutive code lines become one ```cpp block on the page

Use ordinary // comments inside code that should appear on the page; use //!
only for page text. Snippets that must not compile (assembly, error examples,
diagrams) go inside //! lines as ordinary markdown fences.

Usage:
  python3 tools/literate.py            # regenerate every literate page
  python3 tools/literate.py --check    # exit 1 if any generated page is stale
"""
from __future__ import annotations

import re
import sys
import textwrap
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MD_LINE = re.compile(r"^\s*//!(?: (.*)|$)")
DIRECTIVE = re.compile(r"^\s*//@\s*(hide|show)\s*$")


def is_literate(path: Path) -> bool:
    try:
        first = path.read_text().splitlines()[0]
    except (IndexError, UnicodeDecodeError):
        return False
    return first.strip() == "//! ---"


def sources() -> list[Path]:
    return sorted(p for p in ROOT.glob("[0-9][0-9]-*/[0-9][0-9]-*.cpp") if is_literate(p))


def render(src: Path) -> str:
    out: list[str] = []
    code: list[str] = []
    hidden = False
    need_gap = False          # a blank line is owed after a code block
    banner_done = False

    def emit(line: str) -> None:
        nonlocal need_gap
        if need_gap and line.strip():
            out.append("")
        need_gap = False
        out.append(line)

    def flush() -> None:
        nonlocal need_gap
        while code and not code[0].strip():
            code.pop(0)
        while code and not code[-1].strip():
            code.pop()
        if code:
            if out and out[-1].strip():
                out.append("")
            out.append("```cpp")
            out.extend(textwrap.dedent("\n".join(code)).splitlines())
            out.append("```")
            need_gap = True
        code.clear()

    for raw in src.read_text().splitlines():
        if m := DIRECTIVE.match(raw):
            flush()
            hidden = m.group(1) == "hide"
            continue
        if m := MD_LINE.match(raw):
            if raw.rstrip().endswith("\\"):
                raise SystemExit(f"{src.name}: a //! line ends with a backslash, which splices the next "
                                 f"line into the comment; add text after it:\n  {raw}")
            flush()
            text = m.group(1) or ""
            emit(text)
            # after the closing front-matter fence, say where the page comes from
            if not banner_done and text == "---" and len(out) > 1:
                rel = src.relative_to(ROOT)
                out.append(f"<!-- Generated from {src.name} by tools/literate.py. Edit {rel}, not this file. -->")
                banner_done = True
            continue
        if not hidden:
            code.append(raw.rstrip())
    flush()
    return "\n".join(out).rstrip() + "\n"


def main(argv: list[str]) -> int:
    check = "--check" in argv
    stale = []
    for src in sources():
        md = src.with_suffix(".md")
        text = render(src)
        if md.exists() and md.read_text() == text:
            continue
        if check:
            stale.append(md.relative_to(ROOT))
        else:
            md.write_text(text)
            print(f"wrote {md.relative_to(ROOT)}")
    for s in stale:
        print(f"error: {s} is out of date (run tools/literate.py)")
    return 1 if stale else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

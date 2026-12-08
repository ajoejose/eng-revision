"""Shared helpers: load the curriculum and parse page front matter and blocks."""
from __future__ import annotations

import re
from dataclasses import dataclass, field
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parent.parent
CRASH_ORDER = {"72h": 0, "1w": 1, "4w": 2, "none": 3}
P0_START, P0_END = "<!-- p0:start -->", "<!-- p0:end -->"
RECALL_RE = re.compile(r"^\s*[-*]?\s*Q::\s*(.+?)\s*;;\s*A::\s*(.+?)\s*$")


@dataclass
class Page:
    section: str
    section_title: str
    slug: str
    title: str
    tier: str
    crash: str
    roles: list[str]
    covers: str
    meta: dict = field(default_factory=dict)

    @property
    def path(self) -> Path:
        return ROOT / self.section / f"{self.slug}.md"

    @property
    def rel(self) -> str:
        return f"{self.section}/{self.slug}.md"

    def in_path(self, crash_path: str) -> bool:
        """True if this page belongs to the given crash path (72h ⊂ 1w ⊂ 4w)."""
        return self.crash != "none" and CRASH_ORDER[self.crash] <= CRASH_ORDER[crash_path]

    def for_role(self, role: str | None) -> bool:
        return role is None or "all" in self.roles or role in self.roles


def load_curriculum() -> tuple[list[dict], list[Page]]:
    data = yaml.safe_load((ROOT / "curriculum.yaml").read_text())
    sections, pages = data["sections"], []
    for s in sections:
        for slug, title, tier, crash, roles, covers in s["pages"]:
            assert tier in ("core", "brief"), f"{slug}: bad tier {tier}"
            assert crash in CRASH_ORDER, f"{slug}: bad crash {crash}"
            pages.append(Page(s["id"], s["title"], slug, title, tier, crash,
                              [r.strip() for r in roles.split(",")], covers))
    return sections, pages


def read_meta(text: str) -> dict:
    if text.startswith("---\n"):
        end = text.find("\n---", 4)
        if end != -1:
            return yaml.safe_load(text[4:end]) or {}
    return {}


def write_meta(path: Path, updates: dict) -> None:
    text = path.read_text()
    meta = read_meta(text)
    meta.update(updates)
    end = text.find("\n---", 4)
    body = text[end + 4:]
    path.write_text("---\n" + yaml.safe_dump(meta, sort_keys=False, allow_unicode=True) + "---" + body)


def p0_block(text: str) -> str:
    """Return the 2-minute box between the p0 markers (without the markers)."""
    a, b = text.find(P0_START), text.find(P0_END)
    if a == -1 or b == -1:
        return ""
    return text[a + len(P0_START):b].strip()


def recall_lines(text: str) -> list[tuple[str, str]]:
    return [m.groups() for line in text.splitlines() if (m := RECALL_RE.match(line))]


def is_placeholder(s: str) -> bool:
    return "TODO" in s or not s.strip()

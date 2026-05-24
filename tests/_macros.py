"""Shared helpers for the macro-aware test scripts.

`ac.h` declares 67 public macros plus several internal helpers, type aliases,
legacy UPPERCASE aliases (kept only for backwards-compat), and pre-o200k
lowercase aliases (also backwards-compat only). The lint/coverage/token tests
all want the same view: "the canonical public surface", excluding aliases.

This module is the single place that defines what counts as a public macro.
Any check script that disagrees with this list should explain why in a
comment, not maintain its own copy of the rules.
"""

from __future__ import annotations

import re
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
AC_H = REPO / "ac.h"

DEFINE_RE = re.compile(r"^\s*#\s*define\s+(\w+)")
GUARD_RE = re.compile(r"^\s*#\s*if\s+!\s*defined\s*\(\s*(\w+)\s*\)\s*$")

EXCLUDE_PREFIXES = ("AC_", "_ac_", "ac_")
EXCLUDE_EXACT = {"AC_H_INCLUDED", "AC_MIN"}

LEGACY_ALIASES = {
    "MAIN", "MAIN0", "ST", "EN", "UN", "FN", "FWD", "INL",
    "R", "Rs", "RR", "LOOP", "LL", "LLn", "CH",
    "EQ", "NEQ", "BIT", "HAS", "SET", "CLR", "TGL", "ABS", "SASRT",
}

COMPAT_ALIASES = {
    "prln", "eprn", "clamp", "regrow", "defer_free", "defer_close", "sasrt",
}


def _accept(name: str) -> bool:
    if name in EXCLUDE_EXACT or name in LEGACY_ALIASES or name in COMPAT_ALIASES:
        return False
    if any(name.startswith(p) for p in EXCLUDE_PREFIXES):
        return False
    return True


def public_macros(path: Path = AC_H) -> list[str]:
    """Return the ordered list of public macro names defined in `path`."""
    seen: list[str] = []
    for line in path.read_text().splitlines():
        m = DEFINE_RE.match(line) or GUARD_RE.match(line)
        if not m:
            continue
        name = m.group(1)
        if not _accept(name):
            continue
        if name in seen:
            continue
        seen.append(name)
    return seen


def referenced_in(text: str, name: str) -> bool:
    """True if `name` appears as a whole word anywhere in `text`."""
    return re.search(rf"(?<!\w){re.escape(name)}(?!\w)", text) is not None

#!/usr/bin/env python3
"""check_rules.py - keep AGENTS.md in sync with ac.h.

AGENTS.md is the single source of truth that every coding agent reads. This
linter fails if a public macro from ac.h is not referenced there.
"""

from __future__ import annotations

import sys

from _macros import AC_H, REPO, public_macros, referenced_in

AGENTS = REPO / "AGENTS.md"


def main() -> int:
    if not AC_H.exists():
        print(f"error: missing {AC_H}", file=sys.stderr)
        return 2

    macros = public_macros()
    if not macros:
        print("error: no public macros in ac.h", file=sys.stderr)
        return 2

    if not AGENTS.exists():
        print("rules drift: missing AGENTS.md", file=sys.stderr)
        return 1

    text = AGENTS.read_text()
    missing = [m for m in macros if not referenced_in(text, m)]
    if missing:
        print("rules drift:", file=sys.stderr)
        print(f"  AGENTS.md missing {len(missing)} macro(s): "
              + ", ".join(missing), file=sys.stderr)
        return 1

    print(f"ok: {len(macros)} macros referenced in AGENTS.md")
    return 0


if __name__ == "__main__":
    sys.exit(main())

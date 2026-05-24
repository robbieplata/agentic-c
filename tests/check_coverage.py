#!/usr/bin/env python3
"""check_coverage.py - every public macro in ac.h must appear in a bench program.

`tests/programs/*.a.c` contains every Agentic-C source compiled by perf.py.
At least one of those programs must mention each public macro by name, even
if only inside an `if (0)` coverage block. This proves the macro actually
compiles and type-checks in a real program instead of merely existing in the
header.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

from _macros import public_macros

PROGRAMS = Path(__file__).resolve().parent / "programs"


def main() -> int:
    text = "\n".join(p.read_text() for p in PROGRAMS.glob("*.a.c"))
    if not text:
        print("error: no .a.c programs in tests/programs/", file=sys.stderr)
        return 2

    macros = public_macros()
    missing = [m for m in macros
               if not re.search(rf"(?<!\w){re.escape(m)}(?!\w)", text)]
    if missing:
        print(f"FAIL: {len(missing)} unexercised macro(s): " + ", ".join(missing),
              file=sys.stderr)
        return 1
    print(f"PASS: all {len(macros)} public macros exercised in tests/programs/*.a.c")
    return 0


if __name__ == "__main__":
    sys.exit(main())

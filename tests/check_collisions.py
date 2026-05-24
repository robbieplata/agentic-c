#!/usr/bin/env python3
"""check_collisions.py - ensure ac.h does not break common C identifiers.

Compiles tests/collisions/*.c twice: once with `#include "ac.h"` prepended, once
without. Both must compile cleanly. Each file uses identifier names that would
collide with Agentic-C macros if they were object-like (set, eq, has, dup,
bit, ...).
"""

from __future__ import annotations

import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
COLLISIONS = Path(__file__).resolve().parent / "collisions"

CC = os.environ.get("CC", "cc")
CFLAGS = ["-c", "-Wall", "-Wextra", "-Wno-unused", "-std=c11", f"-I{REPO}"]


def compile_with(src: Path, prepend_ac: bool, td: Path) -> tuple[bool, str]:
    target = td / (src.stem + (".ac.o" if prepend_ac else ".plain.o"))
    if prepend_ac:
        wrapper = td / (src.stem + ".w.c")
        wrapper.write_text(f'#include "ac.h"\n#include "{src}"\n')
        cmd = [CC, *CFLAGS, str(wrapper), "-o", str(target)]
    else:
        cmd = [CC, *CFLAGS, str(src), "-o", str(target)]
    res = subprocess.run(cmd, capture_output=True, text=True)
    return res.returncode == 0, (res.stderr or res.stdout)


def main() -> int:
    if not shutil.which(CC):
        print(f"skip: {CC} not found", file=sys.stderr)
        return 0
    srcs = sorted(COLLISIONS.glob("*.c"))
    if not srcs:
        print("error: no tests/collisions/*.c", file=sys.stderr)
        return 2

    failures: list[str] = []
    print("# Collision check\n")
    print("| file | plain | with ac.h |")
    print("|---|---|---|")
    with tempfile.TemporaryDirectory() as td:
        td_p = Path(td)
        for src in srcs:
            ok_plain, log_plain = compile_with(src, False, td_p)
            ok_ac, log_ac = compile_with(src, True, td_p)
            print(f"| {src.name} | {'ok' if ok_plain else 'FAIL'} | "
                  f"{'ok' if ok_ac else 'FAIL'} |")
            if not ok_plain:
                failures.append(f"{src.name} (plain): {log_plain.strip()}")
            if not ok_ac:
                failures.append(f"{src.name} (ac.h): {log_ac.strip()}")
    if failures:
        for f in failures:
            print(f, file=sys.stderr)
        return 1
    print(f"\nPASS: {len(srcs)} files compile clean with and without ac.h")
    return 0


if __name__ == "__main__":
    sys.exit(main())

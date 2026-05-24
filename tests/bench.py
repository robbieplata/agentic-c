#!/usr/bin/env python3
"""bench.py - token savings of Agentic-C vs vanilla C across paired programs.

Pairs live in tests/programs/<name>.c (vanilla) and <name>.a.c (Agentic-C).
o200k_base is the design target; cl100k_base is reported for context.

If an Agentic-C source contains the sentinel `/* @bench-end */`, only the text
above the sentinel is counted. This lets a single file carry both the
benchmark workload and a non-load-bearing macro-coverage epilogue without
penalising the token-savings number.
"""

from __future__ import annotations

import sys
from pathlib import Path

try:
    import tiktoken
except ImportError:
    print("error: tiktoken not installed (pip install -r tests/requirements.txt)",
          file=sys.stderr)
    sys.exit(1)

REPO = Path(__file__).resolve().parent.parent
PROGRAMS = Path(__file__).resolve().parent / "programs"

ENCS = [
    ("o200k",  tiktoken.get_encoding("o200k_base")),
    ("cl100k", tiktoken.get_encoding("cl100k_base")),
]

BENCH_END = "/* @bench-end"


def bench_section(path: Path) -> str:
    text = path.read_text()
    if BENCH_END in text:
        return text.split(BENCH_END, 1)[0]
    return text


def pairs() -> list[tuple[str, Path, Path]]:
    out: list[tuple[str, Path, Path]] = []
    for a in sorted(PROGRAMS.glob("*.a.c")):
        stem = a.name[: -len(".a.c")]
        v = a.parent / f"{stem}.c"
        if v.exists():
            out.append((stem, v, a))
    return out


def main() -> int:
    ps = pairs()
    if not ps:
        print("error: no paired programs in tests/programs/", file=sys.stderr)
        return 2

    print("# Token savings: Agentic-C vs vanilla C\n")
    for enc_name, enc in ENCS:
        print(f"## {enc_name}\n")
        print("| program | vanilla | agentic | savings |")
        print("|---|---|---|---|")
        tot_v = tot_a = 0
        for name, v, a in ps:
            nv = len(enc.encode(bench_section(v)))
            na = len(enc.encode(bench_section(a)))
            tot_v += nv; tot_a += na
            pct = (nv - na) * 100.0 / nv if nv else 0.0
            print(f"| {name} | {nv} | {na} | {pct:.1f}% |")
        pct = (tot_v - tot_a) * 100.0 / tot_v if tot_v else 0.0
        print(f"| **total** | **{tot_v}** | **{tot_a}** | **{pct:.1f}%** |\n")

    o200 = ENCS[0][1]
    tot_v = sum(len(o200.encode(bench_section(v))) for _, v, _ in ps)
    tot_a = sum(len(o200.encode(bench_section(a))) for _, _, a in ps)
    pct = (tot_v - tot_a) * 100.0 / tot_v if tot_v else 0.0
    if pct < 25.0:
        print(f"FAIL: o200k savings {pct:.1f}% < 25% threshold", file=sys.stderr)
        return 1
    print(f"PASS: o200k savings {pct:.1f}% (>= 25%)")
    return 0


if __name__ == "__main__":
    sys.exit(main())

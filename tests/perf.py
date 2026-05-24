#!/usr/bin/env python3
"""perf.py - wall-clock parity between Agentic-C and vanilla C at -O2.

Also asserts byte-identical stdout from each paired program. Paired sources
must be observationally equivalent - the Agentic-C version is allowed extra
compile-time-only constructs (e.g. `if (0) { ... }` coverage blocks) but the
runtime behaviour must match the vanilla baseline exactly.
"""

from __future__ import annotations

import os
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
PROGRAMS = Path(__file__).resolve().parent / "programs"

CC = os.environ.get("CC", "cc")
CFLAGS = ["-O2", "-Wall", "-Wno-unused-result", f"-I{REPO}"]
RUNS = int(os.environ.get("PERF_RUNS", "3"))
THRESHOLD = float(os.environ.get("PERF_THRESHOLD", "1.05"))


def compile_one(src: Path, out: Path) -> None:
    subprocess.check_call([CC, *CFLAGS, str(src), "-o", str(out)])


def run_capture(binary: Path) -> tuple[bytes, bytes]:
    res = subprocess.run([str(binary)], capture_output=True, check=True)
    return res.stdout, res.stderr


def time_one(binary: Path) -> float:
    best = float("inf")
    for _ in range(RUNS):
        t0 = time.monotonic()
        subprocess.check_call([str(binary)], stdout=subprocess.DEVNULL,
                              stderr=subprocess.DEVNULL)
        best = min(best, time.monotonic() - t0)
    return best


def main() -> int:
    if not shutil.which(CC):
        print(f"skip: {CC} not found", file=sys.stderr)
        return 0

    pairs = []
    for a in sorted(PROGRAMS.glob("*.a.c")):
        stem = a.name[: -len(".a.c")]
        v = a.parent / f"{stem}.c"
        if v.exists():
            pairs.append((stem, v, a))

    if not pairs:
        print("error: no paired programs", file=sys.stderr)
        return 2

    print("# Runtime parity (-O2, best of N)\n")
    print(f"runs={RUNS} threshold=ac/vanilla <= {THRESHOLD}\n")
    print("| program | vanilla (s) | agentic (s) | ratio | stdout |")
    print("|---|---|---|---|---|")

    failures: list[str] = []
    with tempfile.TemporaryDirectory() as td:
        td_p = Path(td)
        for name, v, a in pairs:
            vbin = td_p / f"{name}.v"
            abin = td_p / f"{name}.a"
            compile_one(v, vbin); compile_one(a, abin)

            v_out, v_err = run_capture(vbin)
            a_out, a_err = run_capture(abin)
            out_match = v_out == a_out and v_err == a_err

            tv = time_one(vbin); ta = time_one(abin)
            ratio = ta / tv if tv > 0 else float("inf")
            slow = ratio > THRESHOLD
            out_mark = "match" if out_match else "DIFFER"
            ratio_mark = "" if not slow else " FAIL"
            print(f"| {name} | {tv:.4f} | {ta:.4f} | {ratio:.3f}{ratio_mark} | {out_mark} |")
            if slow:
                failures.append(f"{name}: ratio {ratio:.3f} > {THRESHOLD}")
            if not out_match:
                failures.append(f"{name}: stdout/stderr differ\n"
                                f"  vanilla stdout: {v_out!r}\n"
                                f"  agentic stdout: {a_out!r}\n"
                                f"  vanilla stderr: {v_err!r}\n"
                                f"  agentic stderr: {a_err!r}")

    if failures:
        print("\nFAIL:", file=sys.stderr)
        for f in failures:
            print(f"  - {f}", file=sys.stderr)
        return 1
    print("\nPASS: all programs within parity and byte-identical output")
    return 0


if __name__ == "__main__":
    sys.exit(main())

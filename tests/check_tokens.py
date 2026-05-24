#!/usr/bin/env python3
"""check_tokens.py - verify every public macro encodes economically on o200k.

- Sanctioned type aliases (u8 .. cstr) get 2 tokens; they still beat their
  stdint equivalents.
- Macros with a known unavoidable 2-token encoding (entry0, abv, fwd, ...)
  are listed in KNOWN_WARN; they print a warning but do not fail the budget.
- Anything else must encode to a single o200k token.

If this ever fails, the design constraint of Agentic-C is broken: someone
added a long macro name that defeats the whole point.
"""

from __future__ import annotations

import sys

from _macros import public_macros

try:
    import tiktoken
except ImportError:
    print("error: tiktoken not installed (pip install -r tests/requirements.txt)",
          file=sys.stderr)
    sys.exit(1)

O2 = tiktoken.get_encoding("o200k_base")

TWO_TOK_TYPES = {
    "u8", "u16", "u32", "u64", "i8", "i16", "i32", "i64",
    "f32", "f64", "b8", "b32", "cstr",
}
KNOWN_WARN = {
    "entry0", "abv", "fwd", "inl", "lln", "btst",
    "slurp", "spit", "fnv", "fnvs",
}


def main() -> int:
    macros = public_macros()
    fails: list[str] = []
    warns: list[str] = []

    print(f"# o200k token check ({len(macros)} symbols)\n")
    print("| macro | tokens | status |")
    print("|---|---|---|")
    for name in macros:
        n = len(O2.encode(name))
        if name in TWO_TOK_TYPES:
            status = "ok (sanctioned 2-token type)" if n == 2 else f"FAIL expected 2 got {n}"
            if n != 2:
                fails.append(name)
        elif n == 1:
            status = "ok"
        elif n == 2 and name in KNOWN_WARN:
            status = "warn (2 tokens; no 1-token alias)"
            warns.append(name)
        else:
            status = f"FAIL ({n} tokens)"
            fails.append(name)
        print(f"| `{name}` | {n} | {status} |")

    if warns:
        print("\nwarnings: " + ", ".join(warns))
    if fails:
        print(f"\nFAIL: {len(fails)} symbol(s) violate budget: " + ", ".join(fails),
              file=sys.stderr)
        return 1
    print("\nPASS: all primary symbols o200k-optimal")
    return 0


if __name__ == "__main__":
    sys.exit(main())

# tests/

Every test in this folder guards a distinct invariant of `../ac.h`. Removing
any of them would let a class of regressions through silently.

## Layout

```
_macros.py            shared: public-macro list + helpers (used by check_*)
check_rules.py        AGENTS.md mentions every public macro in ac.h
check_tokens.py       every macro name is o200k-token-economical
check_coverage.py     every public macro is exercised in programs/*.a.c
check_collisions.py   collisions/*.c compile clean with + without ac.h
bench.py              bench pair shows >= 25% o200k token savings
perf.py               bench pair runs within 5% at -O2 AND emits identical I/O
programs/             paired benchmark sources
  bench.c               vanilla C: loops + strings + bits + struct phases
  bench.a.c             Agentic-C: same phases + `if (0)` macro-coverage block
collisions/           C files using macro-colliding identifiers (set, eq, ...)
README.md
requirements.txt      tiktoken
```

## What each test guards

| Test            | Failure mode it prevents |
|---|---|
| `check_rules`   | A macro is added to `ac.h` but never documented in `AGENTS.md`, so agents emit code that uses a macro they have no reference for. |
| `check_tokens`  | Someone names a macro `superlong_helper_name` and the whole token-efficiency design quietly evaporates. |
| `check_coverage`| A macro is defined in `ac.h` but never compiled by any test program, hiding a syntax/typing bug until a user hits it. |
| `check_collisions` | `ac.h` accidentally turns a function-like macro into an object-like one (or picks a name that breaks third-party identifiers), making the header non-drop-in-safe. |
| `bench`         | The project's core claim ("Agentic-C saves tokens vs vanilla C") silently regresses below the threshold. |
| `perf`          | A macro grows runtime overhead (perf parity), or a pair drifts apart in observable behaviour (stdout equivalence). |

## Conventions

- `_macros.py` is the **only** place that defines what counts as a public
  macro. The three macro-aware check scripts import from it; do not duplicate
  the exclusion lists elsewhere.
- A new macro added to `ac.h` must:
  1. Be referenced somewhere in `../AGENTS.md`
  2. Appear textually in `programs/bench.a.c` (use the `if (0)` block if it
     doesn't fit naturally into the bench phases)
  3. Pass `check_tokens.py` - 1 o200k token, sanctioned 2-token type alias,
     or listed in `KNOWN_WARN` with justification
  4. Be function-like (so existing collision tests keep passing)
- The benchmark is a single pair: `programs/bench.c` (vanilla) and
  `programs/bench.a.c` (Agentic-C). They must produce equivalent work in the
  four phases and byte-identical stdout/stderr. The `if (0)` coverage block
  is excluded from token accounting via the `/* @bench-end */` sentinel.

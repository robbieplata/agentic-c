# Agentic-C

> Standard C, with a curated vocabulary. The compiler is `gcc -E`. The language
> is one header file.

Who needs a new programming language? That's thousands of tokens. Who needs a
transpiler? More tokens. Who needs newlines? **Also tokens.** Who needs
`uint32_t` when `u32` exists? Who needs `for (size_t i = 0; i < n; ++i)` when
`r(i, n)` exists? Who needs twelve lines of `fopen`/`fseek`/`fread` when
`slurp(path)` exists?

Who needs to shorten `return` to `ret`? That's a token. (`return` is already
one token on o200k. You invented a compiler to save zero tokens.) Who needs a
`.0` file extension? GitHub syntax highlighting just broke. Who needs `check`
before every `write`? C had error codes in 1972. Who needs JSON diagnostics
when `cc` already prints the line number and you can read? Who needs
`fix --plan --json` when the fix is usually "add a semicolon"? Who needs
bundled skill text version-locked to your compiler binary when you can symlink
`AGENTS.md`? Who needs explicit capability annotations when `#include` and
the linker already tell you what you can't do? Who needs a self-hosted compiler
rewrite in progress when **`gcc -E` shipped before most of your users were
born**?

Who needs sub-10 KiB binaries when the bill is per token, not per byte? Who
needs "the programming language for agents" when agents already know C; they
just keep writing it wrong because nobody told them to stop paying for
whitespace?

Who needs to save tokens from your *code* when your LLM is yapping to itself
anyway? *"Great question! Let me think through this step by step..."*

Hell, we go a step further than Zero: [AGENTS.md](AGENTS.md) **style-guides newlines
out entirely**. Not a compiler flag. Not a formatter. A rule. Never insert `\n`
in emitted source, no one-statement-per-line cosplay. Who needs
readable layout? You're vibe coding anyway. You're not reading shit. The agent
isn't either. It's tokenizing. Our benchmark went from 29% to 45% savings the
day we stopped pretending anyone would scroll through the file.

Agentic-C is a single C preprocessor header ([ac.h](ac.h)): a small,
deliberately-chosen set of macros that **reduce LLM token usage** when reading
or writing C, **without sacrificing compile correctness or collision safety
against real-world C libraries**. Same semantics. Fewer characters. No
manifesto required. No install script. No experimental disclaimer. No
"security vulnerabilities should be expected." It's a header file. Copy it.
You're done.

- No transpiler, no parser, no codegen. Any C11 compiler is the toolchain. Who
  needs another build step? Who needs `zero build --emit exe --target
  linux-musl-x64` when `cc -O2` already works?
- Macro names target single-token encoding under `o200k_base` (GPT-4o / GPT-5).
  Every BPE token counts. Even the ones that look like whitespace. We checked.
  We have a test (`make tokens`).
- Every macro is killable (`#define AC_NO_<name>`). Don't want it? `#define
  AC_NO_it` and move on. No migration guide. No breaking v0.2 changelog.
- `./unfold.sh foo.c` reveals exactly what the preprocessor produces: the
  language is fully reversible. Who needs vendor lock-in when you have `cc -E`?
- Still `.c` files. Still `gdb`. Still Stack Overflow from 2009. You're welcome.

## Use it

```c
#include "ac.h"

entry0() {
    cstr msg = "hello, world";
    pn("%s", msg);
}
```

Compile with any C11 compiler:

```sh
cc -std=c11 -I. hello.c -o hello && ./hello
# or the full sample under example/
cc -std=c11 -I. example/demo.c -o demo && ./demo
```

That is the entire toolchain. No install script. No `curl | bash`. No
`zero doctor --json`. You're welcome.

## Layout

```
ac.h               # the language
unfold.sh          # cc -E wrapper for inspecting expansion
AGENTS.md          # the single source of truth for agents
example/           # runnable Agentic-C sample (see example/demo.c)
LICENSE
Makefile           # drives the CI suite under tests/

tests/             # everything CI-related lives here
  check_rules.py       # AGENTS.md in sync with ac.h
  check_tokens.py      # o200k single-token budget
  check_coverage.py    # every macro exercised in programs/*.a.c
  check_collisions.py  # collisions/*.c compile with + without ac.h
  bench.py             # token savings vs vanilla
  perf.py              # runtime parity at -O2
  programs/            # paired bench.c (vanilla) + bench.a.c (Agentic-C)
  collisions/          # files that must compile clean with + without ac.h
```

## Agent setup

The single source of truth is **[AGENTS.md](AGENTS.md)** at the repo root.
Modern tools (Cursor, Codex, Claude Code, Cline, Aider, Continue, Windsurf, …)
auto-discover it - drop the repo in and you are done.

For tools that look for their own filename, symlink `AGENTS.md` to whatever
they expect:

```sh
ln -s AGENTS.md GEMINI.md                                              # Gemini CLI
ln -s AGENTS.md CLAUDE.md                                              # Claude Code (legacy)
ln -s AGENTS.md .clinerules                                            # Cline (legacy)
mkdir -p .github && ln -s ../AGENTS.md .github/copilot-instructions.md # Copilot
```

Symlinks are local developer config; they are not checked in. There are no
other agent-config files in this repo. Who needs five copies of the same rules?

## CI

```sh
make test          # full suite
make rules         # AGENTS.md lists every public macro in ac.h
make tokens        # o200k single-token macro check
make coverage      # every macro exercised
make collisions    # ac.h does not break common C identifiers
make bench         # token savings (currently ~45% on the benchmark)
make perf          # -O2 runtime parity
```

Python deps for the tooling: `pip install -r tests/requirements.txt`.

We benchmark token count *and* wall-clock time because "fewer tokens" is only
interesting if the preprocessor didn't somehow invent a slower `for` loop. It
didn't. We didn't need a `zero size --json` report to tell us that.

## Inspecting expansion

```sh
./unfold.sh path/to/file.c
make unfold F=path/to/file.c
```

Still just C. Always was. Run `zero graph --json` on it if you want; it'll be
a very short graph.

## License

MIT - see [LICENSE](LICENSE).

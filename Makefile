# Agentic-C
#
# This repo has no build step. `ac.h` is a single header; users `#include` it.
# Everything below drives the test/CI suite under `tests/`.

PYTHON ?= python3

.PHONY: test rules tokens coverage collisions bench perf unfold clean help

help:
	@echo "Agentic-C - the language is ac.h; everything else is CI."
	@echo ""
	@echo "  make test         - full suite (rules, tokens, coverage, collisions, bench, perf)"
	@echo "  make rules        - lint AGENTS.md against ac.h"
	@echo "  make tokens       - o200k single-token macro check"
	@echo "  make coverage     - every public macro exercised in tests/programs/*.a.c"
	@echo "  make collisions   - tests/collisions/*.c compile clean with + without ac.h"
	@echo "  make bench        - token savings vs vanilla baselines"
	@echo "  make perf         - runtime parity at -O2"
	@echo "  make unfold F=x.c - cc -E expansion of x.c"
	@echo "  make clean        - remove build artifacts"

test: rules tokens coverage collisions bench perf
	@echo ""
	@echo "ok: all checks passed"

rules:
	@$(PYTHON) tests/check_rules.py

tokens:
	@$(PYTHON) tests/check_tokens.py

coverage:
	@$(PYTHON) tests/check_coverage.py
	@$(CC) -std=c11 -Wall -Wno-unused-variable -I. tests/programs/bench.a.c -o /tmp/ac_bench_cov
	@/tmp/ac_bench_cov >/dev/null || true
	@rm -f /tmp/ac_bench_cov /tmp/ac_bench.tmp

collisions:
	@$(PYTHON) tests/check_collisions.py

bench:
	@$(PYTHON) tests/bench.py

perf:
	@$(PYTHON) tests/perf.py

unfold:
	@if [ -z "$(F)" ]; then echo "usage: make unfold F=path/to/file.c"; exit 2; fi
	@./unfold.sh "$(F)"

clean:
	@rm -f /tmp/ac_bench_cov /tmp/ac_bench.tmp

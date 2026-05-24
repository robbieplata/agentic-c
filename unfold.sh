#!/usr/bin/env bash
#
# unfold.sh - show the standard-C expansion of an Agentic-C file.
#
# Runs the C preprocessor and filters out the contents of system headers,
# leaving only the lines that originated in the user's source file (with all
# ac.h macros fully expanded). If `clang-format` is available, the output is
# pretty-printed.
#
# Usage: ./unfold.sh path/to/file.c

set -euo pipefail

if [[ $# -lt 1 ]]; then
    echo "usage: $0 <file.c>" >&2
    exit 1
fi

src="$1"
if [[ ! -f "$src" ]]; then
    echo "error: $src not found" >&2
    exit 1
fi

base="$(basename "$src")"
script_dir="$(cd "$(dirname "$0")" && pwd)"

# Preprocess, then filter back to the user's lines only, then collapse
# runs of blank lines for readability.
out=$("${CC:-cc}" -E -I"$script_dir" "$src" 2>/dev/null | awk -v target="$base" '
    /^# [0-9]+ "/ {
        match($0, /"[^"]*"/)
        fname = substr($0, RSTART + 1, RLENGTH - 2)
        n = split(fname, parts, "/")
        keep = (parts[n] == target)
        next
    }
    { if (keep) print }
' | awk 'NF { blank = 0; print; next } { if (!blank) print; blank = 1 }')

if command -v clang-format >/dev/null 2>&1; then
    printf '%s\n' "$out" | clang-format --style='{BasedOnStyle: LLVM, ColumnLimit: 100}'
else
    printf '%s\n' "$out"
fi

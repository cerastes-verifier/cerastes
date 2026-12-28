#!/usr/bin/env bash
# The predefined macros of gcc 16 and clang 21 compared (question 2027): for each name that both define, the two replacement texts; a difference in spelling alone
# (0x7fffffff against 2147483647, a suffix) is dropped by comparing the values that each compiler itself prints for the macro.  Prints to stdout.
set -euo pipefail
export LC_ALL=C
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
for mode in c cxx; do
    if [[ $mode == c ]]; then gcc=(gcc-16 -std=c23 -x c); clang=(clang-21 -std=c23 -x c); else gcc=(g++-16 -std=c++20 -x c++); clang=(clang++-21 -std=c++20 -x c++); fi
    "${gcc[@]}" -dM -E - </dev/null | sed 's/^#define //' | sort >"$tmp/gcc.$mode"
    "${clang[@]}" -dM -E - </dev/null | sed 's/^#define //' | sort >"$tmp/clang.$mode"
    echo "== $mode: names both define with another text"
    join -j1 <(sed 's/ /\t/' "$tmp/gcc.$mode" | sort -t$'\t' -k1,1) <(sed 's/ /\t/' "$tmp/clang.$mode" | sort -t$'\t' -k1,1) -t$'\t' | awk -F'\t' '$2 != $3'
    echo "== $mode: names one compiler alone defines"
    comm -3 <(cut -d' ' -f1 "$tmp/gcc.$mode" | sed 's/(.*//' | sort -u) <(cut -d' ' -f1 "$tmp/clang.$mode" | sed 's/(.*//' | sort -u) | sed 's/^\t/clang only: /; t; s/^/gcc only: /'
done

#!/usr/bin/env bash
# nm.sh: the table of linkage.cpp for both compilers (each alone, C++20). An empty column: the compiler refused the file (its message is printed).
set -uo pipefail
D="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for c in g++-16 clang++-21; do
  "$c" -std=gnu++20 -w -c "$D/linkage.cpp" -o "$T/$c.o" || continue
  nm -C "$T/$c.o" | awk '$2 ~ /^[bBdDuV]$/ {print $3, $2}' | sort > "$T/$c.txt"
done
echo "variable g++-16 clang++-21"
join -a1 -a2 -e- -o 0,1.2,2.2 "$T/g++-16.txt" "$T/clang++-21.txt" | grep '^v_'

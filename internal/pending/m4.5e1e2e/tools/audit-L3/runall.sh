#!/usr/bin/env bash
# runall.sh <dir> [P]: every .c in <dir> (build/audit-L3/...) in c23 and c++20 (or the modes of its `// mode:` line)
d="$1"; P="${2:-16}"
for f in "$d"/*.c; do
  [ -f "$f" ] || continue
  ml=$(grep -m1 '^// mode:' "$f" | sed 's/^\/\/ mode://')
  [ -z "$ml" ] && ml="c23, c++20"
  for m in $(echo "$ml" | tr ',' ' '); do case "$m" in c23|c++20) echo "$f $m";; esac; done
done | xargs -P "$P" -n 2 bash build/audit-L3/tools/run1.sh > "$d/_summary.txt" 2>&1
sort "$d/_summary.txt"

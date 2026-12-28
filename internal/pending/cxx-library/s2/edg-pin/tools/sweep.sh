#!/usr/bin/env bash
# usage: sweep.sh <tree root> <out dir> [jobs]: one translation unit per top-level standard header (the extensionless
# files of /usr/include/c++/16 and /15), vlibc left out, for libc++, libstdc++, libstdc++-15 and libstdc++-16.
# <out>/results.tsv: library, header, exit status, error lines, warning lines.  <out>/log/<library>.<header>.log
set -eu
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
if [[ "${1:-}" == one ]]; then
  T="$2" o="$3" cfg="$4" h="$5"
  rc=0
  env -C "$o/work" timeout 600 "$HERE/fe.sh" "$T" "$cfg" "$o/src/$h.cpp" > "$o/log/$cfg.$h.log" 2>&1 || rc=$?
  n=$(grep -c ': error #\|catastrophic error\|: error:' "$o/log/$cfg.$h.log" || true)
  w=$(grep -c ': warning #' "$o/log/$cfg.$h.log" || true)
  printf '%s\t%s\t%s\t%s\t%s\n' "$cfg" "$h" "$rc" "$n" "$w" > "$o/log/$cfg.$h.row"
  exit 0
fi
T="$(cd "$1" && pwd)" jobs="${3:-30}"
mkdir -p "$2"
o="$(cd "$2" && pwd)"
mkdir -p "$o/src" "$o/log" "$o/work"
for d in /usr/include/c++/16 /usr/include/c++/15; do find "$d" -maxdepth 1 -type f ! -name '*.*' -printf '%f\n'; done | sort -u > "$o/headers.txt"
while read -r h; do printf '#include <%s>\n' "$h" > "$o/src/$h.cpp"; done < "$o/headers.txt"
for cfg in libc++ libstdc++ libstdc++-15 libstdc++-16; do
  while read -r h; do printf '%s %s\n' "$cfg" "$h"; done < "$o/headers.txt"
done | xargs -P "$jobs" -n 2 "$HERE/sweep.sh" one "$T" "$o"
cat "$o"/log/*.row | LC_ALL=C sort > "$o/results.tsv"
awk -F'\t' '{t[$1]++; if ($3 == 0 && $4 == 0 && $5 == 0) c[$1]++; else if (ENVIRON["X"] == "") bad[$1]++}
  END {for (k in t) printf "%s: rows %d clean %d other %d\n", k, t[k], c[k]+0, bad[k]+0}' "$o/results.tsv" | LC_ALL=C sort

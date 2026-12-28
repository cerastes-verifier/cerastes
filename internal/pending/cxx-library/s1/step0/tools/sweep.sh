#!/usr/bin/env bash
# usage: sweep.sh: one translation unit per top-level standard header, the driver's own EDG options, vlibc left out,
# for libc++ 21 (base-v1), libstdc++ 16 (x-s16) and 15 (x-s15).  8 workers.  After the planning's sweep.sh.
set -eu
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library
S=$W/build/cxx-library/s1
o=$S/edg-backend-A/sweep
{ for d in /usr/include/c++/16 /usr/include/c++/15; do
    find "$d" -maxdepth 1 -type f ! -name '*.*' -printf '%f\n'
  done; } | sort -u > "$o/headers.txt"
if [[ "${1:-}" == one ]]; then
  cfg="$2"; h="$3"
  rc=0
  env -C "$o/work" env NOVLIBC=1 nice -n 19 timeout 600 "$S/bin/fe.sh" "$cfg" "$o/src/$h.cpp" > "$o/log/$cfg.$h.log" 2>&1 || rc=$?
  n=$(grep -c ': error #\|catastrophic error\|: error:' "$o/log/$cfg.$h.log" || true)
  w=$(grep -c ': warning #' "$o/log/$cfg.$h.log" || true)
  printf '%s\t%s\t%s\t%s\t%s\n' "$cfg" "$h" "$rc" "$n" "$w" > "$o/log/$cfg.$h.row"
  exit 0
fi
while read -r h; do printf '#include <%s>\n' "$h" > "$o/src/$h.cpp"; done < "$o/headers.txt"
for cfg in base-v1 x-s16 x-s15; do while read -r h; do printf '%s %s\n' "$cfg" "$h"; done < "$o/headers.txt"; done |
  xargs -P 8 -n 2 "$o/sweep.sh" one
cat "$o"/log/*.row | sort > "$o/results.tsv"

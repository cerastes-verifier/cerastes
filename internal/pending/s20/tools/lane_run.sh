#!/usr/bin/env bash
# Inside the container cerastes-s20 on clang4 (lane.sh ships and starts it): lane_run.sh <mode> <jobs> <limit> <frozen name> <list> <outdir>
# mode vpr: direct Silicon with the driver's arguments on each .vpr; mode verify: cerastes verify of each .c in C23 and C++20.
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20; S=$W/build/s20/s1
# shellcheck source=/dev/null
. "$W/build/env.sh"
if [ "${1:-}" = one ]; then
  # one <limit> <frozen name> <outdir> <job line: index TAB std TAB file>
  limit=$2; frozen=$3; out=$4; IFS=$'\t' read -r idx std f <<< "$5"
  o=$out/$idx.$(basename "$f").$std.out
  t0=$(date +%s)
  if [ "$std" = vpr ]; then
    n=$(nproc); [ "$n" -gt 16 ] && n=16
    extra=(); grep -q '^predicate ' "$f" && extra=(--exhaleMode=2)
    TMPDIR=$(mktemp -d /tmp/lane.XXXXXX); export TMPDIR
    (cd "$TMPDIR" && timeout -k 10 "$limit" "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers "$n" "${extra[@]}" "$f") > "$o" 2>&1; rc=$?
    rm -rf "$TMPDIR"
  else
    timeout -k 10 "$((limit + 30))" "$S/frozen/$frozen/cerastes" verify "$f" --std="$std" --timeout="$limit" > "$o" 2>&1; rc=$?
  fi
  secs=$(($(date +%s) - t0))
  if [ "$rc" = 124 ] || { [ "$rc" != 0 ] && [ "$secs" -ge "$limit" ]; }; then res="not measured (time limit, rc $rc)"
  elif [ "$rc" = 137 ] || [ "$rc" = 134 ] || grep -q 'OutOfMemoryError' "$o"; then res="not measured (memory or kill, rc $rc)"
  elif [ "$std" = vpr ]; then
    if grep -q 'Silicon finished verification successfully' "$o"; then res=ok
    elif grep -q 'Silicon found [0-9]* error' "$o"; then res="errors $(grep -o 'Silicon found [0-9]* error' "$o" | grep -o '[0-9]*'): $(grep -o '@[0-9]*\.[0-9]*' "$o" | tr '\n' ' ' | cut -c1-200)"
    else res="no verdict (rc $rc): $(tail -1 "$o" | cut -c1-200)"; fi
  else
    res="rc $rc: $(grep -E 'error|verified' "$o" | sed -E 's#^[^ ]*/##; s#: (this .*)$##' | tr '\n' ' ' | cut -c1-300)"
  fi
  printf '%s\t%s\t%s\t%s\t%s\n' "$idx" "$f" "$std" "$res" "$secs" >> "$out/table.tsv"
  exit 0
fi
mode=$1; jobs=$2; limit=$3; frozen=$4; list=$5; out=$6
mkdir -p "$out"; : > "$out/table.tsv"; : > "$out/jobs.lst"
i=0
while read -r f; do
  case "$f" in ''|'#'*) continue;; esac
  i=$((i + 1))
  if [ "$mode" = vpr ]; then printf '%04d\tvpr\t%s\n' "$i" "$f" >> "$out/jobs.lst"
  else for std in c23 c++20; do printf '%04d\t%s\t%s\n' "$i" "$std" "$f" >> "$out/jobs.lst"; done; fi
done < "$list"
tr '\n' '\0' < "$out/jobs.lst" | xargs -0 -P "$jobs" -I{} "$0" one "$limit" "$frozen" "$out" {}
sort -o "$out/table.tsv" "$out/table.tsv"
echo DONE > "$out/done"

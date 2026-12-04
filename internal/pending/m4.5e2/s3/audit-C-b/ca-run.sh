#!/usr/bin/env bash
# audit C-b: rerun of round C-a's probe sources on e2-j41; 2 parallel; outputs ca-out/<file>.<mode>.out
L=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local
A=$L/build/audit-C-b
export TMPDIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/tmp
. "$L/build/env.sh" 2>/dev/null
one() {
  f="$1"; mode="$2"
  b="$(basename "$f")"
  case "$b" in *.cpp) [ "$mode" = c23 ] && exit 0;; esac
  case "$b" in *_c.c) [ "$mode" = c++20 ] && exit 0;; esac
  o="$A/ca-out/$b.$mode.out"
  start=$(date +%s)
  ( cd "$A" && timeout 600 "$L/build/cerastes" verify "ca-src/$b" --std="$mode" --keep-vpr="$A/ca-out/$b.$mode.vpr" >"$o" 2>&1; echo "exit=$? time=$(( $(date +%s) - start ))s" >>"$o" )
}
export -f one; export L A
for f in "$A"/ca-src/*; do for m in c23 c++20; do echo "$f $m"; done; done | xargs -P 2 -L 1 bash -c 'one "$0" "$1"'
echo ALLDONE > "$A/ca-out/DONE"

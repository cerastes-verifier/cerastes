#!/usr/bin/env bash
# audit C-c: the session's staged Part C tests on the joined tree; modes from each file's `// mode:` row; P parallel (default 4)
L=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local
A=$L/build/audit-C-c
export TMPDIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/tmp
. "$L/build/env.sh" 2>/dev/null
one() {
  f="$1"; mode="$2"; b="$(basename "$f")"
  o="$A/st-out/$b.$mode.out"
  opts=$(grep -m1 '^// verify-options:' "$f" | sed 's#// verify-options: *##')
  start=$(date +%s)
  ( cd "$A" && timeout 600 "$L/build/cerastes" verify "st-src/$b" --std="$mode" $opts --keep-vpr="$A/st-out/$b.$mode.vpr" >"$o" 2>&1; echo "exit=$? time=$(( $(date +%s) - start ))s" >>"$o" )
}
export -f one; export L A
for f in "$A"/st-src/*; do
  modes=$(grep -m1 '^// mode:' "$f" | sed 's#// mode: *##; s#,# #g')
  [ -n "$modes" ] || modes="c23 c++20"
  case "$f" in *.cpp) modes="c++20";; esac
  for m in $modes; do echo "$f $m"; done
done | xargs -P ${P:-4} -L 1 bash -c 'one "$0" "$1"'
echo ALLDONE > "$A/st-out/DONE"

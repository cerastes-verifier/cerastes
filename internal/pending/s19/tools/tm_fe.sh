#!/usr/bin/env bash
# tm_fe.sh files...: front end and encoder of the base on each draft in each mode (Silicon replaced by the timeout hook)
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1
. $S/base-wt/build/env.sh
for f in "$@"; do
  for m in $(sed -n 's|^// mode: ||p' "$f" | tr -d ',' ); do
    out=$($S/tools/memrun $S/frozen/base/cerastes verify "$f" --std=$m --cerastes_verify_selftest=silicon_timeout 2>&1); rc=$?
    echo "$rc ${f#$S/} $m: $(echo "$out" | grep -v '^$' | head -2 | sed "s|$S/||g" | tr '\n' ' ' | cut -c1-220)"
  done
done

#!/usr/bin/env bash
# show.sh <base> : print condensed outputs for both modes
A=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/audit-C-c
for b in "$@"; do
  for o in $A/out/$b.*.txt; do
    echo "== $(basename $o)"
    grep -v "^$" "$o" | cut -c1-${W:-330}
  done
done

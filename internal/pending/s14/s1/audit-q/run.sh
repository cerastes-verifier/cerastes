#!/usr/bin/env bash
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s1; A=$S/audit-q
. $W/build/env.sh
for t in "$@"; do for b in new base; do
  bin=$S/il-analyst-l/bin/cerastes; [ $b = base ] && bin=$S/frozen/base0/cerastes
  mkdir -p $A/out/$b
  s=$(date +%s)
  $S/tools/memrun timeout 300 $bin verify $A/p/$t.c --std=c23 > $A/out/$b/$t.txt 2>&1; rc=$?
  echo "== $t $b rc=$rc $(( $(date +%s) - s ))s"; cut -c1-330 $A/out/$b/$t.txt | grep -v '^ ' | grep -v "^$" | head -${LINES_MAX:-14}
done; done

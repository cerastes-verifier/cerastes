#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/env.sh
mkdir -p $S/audit-r1/cout
for f in "$@"; do b=$(basename $f .c); s=$(date +%s)
  nice -n 10 $S/tools/memrun timeout 300 $S/frozen/k2/cerastes verify $f --std=c23 --keep-vpr=$S/audit-r1/cout/$b.vpr > $S/audit-r1/cout/$b.out 2>&1
  echo "== $b rc=$? $(($(date +%s)-s))s"; head -12 $S/audit-r1/cout/$b.out | cut -c1-260
done

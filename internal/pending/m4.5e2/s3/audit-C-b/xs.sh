#!/usr/bin/env bash
# xs.sh <base...>: condensed outcome per probe: rc per mode, whether modes agree, error lines (c23), cut
A=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/audit-C-b
for b in "$@"; do
  r1=$(grep -h "^rc=" $A/out/$b.c.c23.txt 2>/dev/null); r2=$(grep -h "^rc=" $A/out/$b.c.c++20.txt 2>/dev/null)
  same=$(cmp -s <(grep -v '^rc' $A/out/$b.c.c23.txt) <(grep -v '^rc' $A/out/$b.c.c++20.txt) && echo same || echo MODES-DIFFER)
  echo "== $b: c23 $r1 / c++20 $r2 $same"
  grep -h "error\|internal\|Silicon\|cerastes:" $A/out/$b.c.c23.txt | grep -v "errors\? detected" | cut -c1-${CUT:-230}
  if [ "$same" = MODES-DIFFER ]; then echo "   -- c++20:"; grep -h "error\|internal\|cerastes:" $A/out/$b.c.c++20.txt | grep -v "errors\? detected" | cut -c1-${CUT:-230}; fi
done

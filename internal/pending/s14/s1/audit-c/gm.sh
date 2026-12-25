#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1; O=$S/audit-c
while read -r t ks; do
  echo "$t: $(grep -h "^// expect: \(err\|ver\)" $(find $S/test-mutator/K -name $t.c) | tr '\n' ' ')"
  for k in $ks; do python3 $O/mut.py give $O/mut/$t.vpr $k $O/run/$t.g$k.vpr; $O/sil.sh $O/run/$t.g$k.vpr $O/mut/$t.vpr.map; done
done

#!/usr/bin/env bash
# regen.sh: the kept Viper of the tests that have an owning member and a loop invariant, from the frozen k1 binary, without Silicon (the hook); compared with the base's
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
A=$S/audit-k; K=$S/k1-wt
. $K/build/env.sh
cd $K || exit 9
rm -rf $A/regen; mkdir -p $A/regen
nice -n 10 python3 scripts/regen_vpr.py --out $A/regen -j 4 --cerastes $S/frozen/k1/cerastes --only $(cat $A/regen-files.txt) > $A/regen.log 2>&1
echo "regen rc=$?" >> $A/regen.log
n=0; d=0; m=0
while read -r f; do
  rel=${f#$A/regen/}; b=$S/base/vpr/$rel
  n=$((n+1))
  if [ ! -f "$b" ]; then m=$((m+1)); echo "ONLY-NEW $rel" >> $A/regen.diff; continue; fi
  if ! cmp -s "$f" "$b"; then d=$((d+1)); echo "DIFF $rel" >> $A/regen.diff; fi
done < <(find $A/regen -name '*.vpr' | sort)
echo "compared=$n differ=$d only_new=$m" >> $A/regen.log

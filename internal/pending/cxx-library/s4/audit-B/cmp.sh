#!/bin/bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s4; O=$S/audit-B/vpr
f=$1; lib=$2; k=$(echo "$f$lib" | md5sum | cut -c1-12)
for b in base b1; do
 out=$(timeout 100 $S/frozen/$b/cerastes verify --cerastes_verify_selftest=silicon_timeout $lib --keep-vpr=$O/$k.$b.vpr $f 2>&1); rc=$?
 echo "rc=$rc" > $O/$k.$b.txt; echo "$out" | sed "s#/$b-wt/#/X-wt/#g; s#$k\.$b#$k#g; s#/frozen/$b/#/frozen/X/#g" >> $O/$k.$b.txt
 [ -f $O/$k.$b.vpr ] && sed -i "s#/$b-wt/#/X-wt/#g; s#$k\.$b#$k#g" $O/$k.$b.vpr
done
v=none; [ -f $O/$k.base.vpr ] || [ -f $O/$k.b1.vpr ] && { cmp -s $O/$k.base.vpr $O/$k.b1.vpr && v=same || v=DIFF; }
cmp -s $O/$k.base.txt $O/$k.b1.txt && t=same || t=DIFF
echo "vpr=$v text=$t $(head -1 $O/$k.b1.txt) $lib $f"; [ $v = DIFF -o $t = DIFF ] || rm -f $O/$k.*

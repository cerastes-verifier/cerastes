#!/usr/bin/env bash
# pair.sh <side> <test path>: one existing test, base or new, in its own checkout and first mode
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2; side=$1; f=$2; n=$(echo $f | tr / _)
if [ $side = base ]; then root=$S/base-wt; bin=$S/frozen/base/cerastes; else root=$S/il-analyst-l-b-wt; bin=$S/frozen/e1/cerastes; fi
std=$(sed -n 's/^\/\/ mode: *\([^,]*\).*/\1/p' $root/$f | head -1); std=${std:-c23}
opts=$(sed -n 's/^\/\/ verify-options: *//p' $root/$f); . $root/build/env.sh
( cd $root && $S/tools/memrun nice -n 10 timeout 300 $bin verify --std=$std $opts $f ) > $S/audit-e/pairs/$n.$side 2>&1; echo "rc=$?" >> $S/audit-e/pairs/$n.$side

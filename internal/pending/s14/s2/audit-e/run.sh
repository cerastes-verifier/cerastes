#!/usr/bin/env bash
# run.sh <base|new> <file>: one probe, output to <file>.<side>.out
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2
side=$1; f=$2; std=c23; case $f in *.cpp) std=c++20;; esac
if [ $side = base ]; then . $S/base-wt/build/env.sh; bin=$S/frozen/base/cerastes; else . $S/il-analyst-l-b-wt/build/env.sh; bin=$S/frozen/e1/cerastes; fi
out=${f%.*}.$side.out
$S/tools/memrun nice -n 10 timeout 300 $bin verify --std=$std --keep-vpr=${f%.*}.$side.vpr $f > $out.tmp 2>&1
rc=$?
sed "s#$S/audit-e/##g" $out.tmp > $out; rm -f $out.tmp
echo "rc=$rc" >> $out

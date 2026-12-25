#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/k2-wt/build/env.sh
export CERASTES_INCLUDE_DIR=$S/cb2-wt/include
mkdir -p $S/audit-r2/ver
for f in "$@"; do n=$(basename $f); std=c23; case $f in *.cpp) std=c++20;; esac
t0=$(date +%s); nice -n 10 $S/tools/memrun timeout -k 5 300 $S/frozen/cb2/cerastes verify $f --std=$std --keep-vpr=$S/audit-r2/ver/$n.vpr > $S/audit-r2/ver/$n.log 2>&1; echo "== $n rc=$? $(( $(date +%s)-t0 ))s"; sed "s|/home/matt[^\"]*/||" $S/audit-r2/ver/$n.log | grep -v '^ *$' | cut -c1-260 | head -12; done

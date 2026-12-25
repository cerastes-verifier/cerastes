#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/k2-wt/build/env.sh
export CERASTES_INCLUDE_DIR=$S/cb2-wt/include
for f in "$@"; do n=$(basename $f); std=c23; case $f in *.cpp) std=c++20;; esac
nice -n 10 timeout 120 $S/frozen/cb2/cerastes verify $f --std=$std --cerastes_verify_selftest=silicon_timeout --keep-vpr=$S/audit-r2/vpr/$n.vpr > $S/audit-r2/vpr/$n.log 2>&1; echo "$n rc=$? $(grep -m1 -E 'error|warning' $S/audit-r2/vpr/$n.log | cut -c1-240)"; done

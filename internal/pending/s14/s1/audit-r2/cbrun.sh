#!/usr/bin/env bash
# cbrun.sh <file>: cb and cb2 on one clause program, without Silicon
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/k2-wt/build/env.sh
f=$1; n=$(basename $f); std=c23; case $f in *.cpp) std=c++20;; esac
for b in cb cb2; do CERASTES_INCLUDE_DIR=$S/$b-wt/include timeout 120 $S/frozen/$b/cerastes verify $f --std=$std --cerastes_verify_selftest=silicon_timeout > $S/audit-r2/cb/$n.$b.txt 2>&1; echo "rc=$?" >> $S/audit-r2/cb/$n.$b.txt; done

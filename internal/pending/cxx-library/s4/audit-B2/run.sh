#!/bin/bash
# run.sh <build> <file> [opts]
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s4
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/env.sh
bin=$1; f=$2; shift 2
D=$S/frozen/$bin/cerastes; [ $bin = b2 ] && [ ! -e $D ] && D=$S/b2-wt/build/cerastes
out=$(timeout 100 $D verify --cerastes_verify_selftest=silicon_timeout "$@" $f 2>&1); rc=$?
echo "== $bin $(basename $f) $* rc=$rc :: $(echo "$out" | grep -E 'error|did not finish|internal|verified' | head -${N:-3} | sed "s|$S/audit-B2/||g" | cut -c1-${C:-900} | tr '\n' '|')"

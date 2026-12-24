#!/usr/bin/env bash
# run.sh <bin: v3|base|...> <mode: c23|c++20> <file>: one verifier run
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13; S=$W/build/s13/s1
. $W/build/env.sh
b=$1 m=$2 f=$3; o=$S/audit-r2/out/$(basename $f).$m.$b
t0=$(date +%s)
nice -n 10 $S/tools/memrun timeout 300 $S/frozen/$b/cerastes verify "$f" --std=$m > $o 2>&1; rc=$?
echo "$(basename $f) $m $b rc=$rc $(( $(date +%s)-t0 ))s $(grep -cE 'error' $o) :: $(grep -vE '^\s*$' $o | grep -E 'error|verified' | head -3 | tr '\n' '|' | cut -c1-300)"

#!/bin/bash
# run.sh <driver> <file> [opts...]: hook run, one line
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s4
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/env.sh
bin=$1; f=$2; shift 2
out=$(timeout 100 $S/frozen/$bin/cerastes verify --cerastes_verify_selftest=silicon_timeout "$@" $f 2>&1); rc=$?
echo "== $bin $(basename $f) $* rc=$rc :: $(echo "$out" | grep -E 'error|did not finish|internal|verified' | head -${N:-3} | cut -c1-330 | tr '\n' '|')"

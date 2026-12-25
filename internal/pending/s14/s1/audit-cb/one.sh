#!/usr/bin/env bash
# one.sh <bin dir tag> <file> <std>
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1; A=$S/audit-cb
. $S/cb-wt/build/env.sh
b=$(basename "$2"); o=$A/out/$1.$b.$3
$S/tools/memrun timeout 120 $S/frozen/$1/cerastes verify "$2" --std=$3 --cerastes_verify_selftest=silicon_timeout >$o.txt 2>&1; echo $? >$o.rc

#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1
. $S/f1-wt/build/env.sh
export CERASTES_FE=$S/frozen/f1/cerastes-fe
$S/tools/memrun timeout 300 $S/frozen/f1/cerastes verify $S/audit-fl/demo/$1.c --std=c23 --keep-vpr=$S/audit-fl/demo/$1.vpr --cerastes_verify_selftest=silicon_timeout 2>&1 | head -5

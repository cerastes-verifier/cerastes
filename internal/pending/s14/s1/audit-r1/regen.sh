#!/usr/bin/env bash
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s1
. $W/build/env.sh
cd $W
rm -rf $S/audit-r1/regen
nice -n 10 python3 scripts/regen_vpr.py --out $S/audit-r1/regen -j 2 --cerastes $S/frozen/k2/cerastes --only $(cat $S/audit-r1/walktests.txt) 2>&1 | tail -15

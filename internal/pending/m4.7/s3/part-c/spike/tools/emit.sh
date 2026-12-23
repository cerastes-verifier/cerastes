#!/bin/bash
# emit.sh <c/name.c>: cerastes's own emission, no Silicon (the regeneration hook)
S=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s3/part-c/spike
. /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/env.sh
cd $S; n=$(basename $1 .c)
nice -n 19 ./cerastes verify c/$n.c --std=c23 --keep-vpr=vpr/$n.vpr --cerastes_verify_selftest=silicon_timeout > logs/$n.emit 2>&1
rc=$?
[ $rc = 3 ] && grep -q "Silicon did not finish within 0 seconds" logs/$n.emit || echo "EMIT $n rc=$rc"

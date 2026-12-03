#!/bin/bash
# lane.sh '<command>': run a command in the audit lane
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2
export TMPDIR=$PWD/build/m4.5e2/tmp
. build/m4.5e2/box.env
scripts/box_lane.sh run audit sh -c "$1"

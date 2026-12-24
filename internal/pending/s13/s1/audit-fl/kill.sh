#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/env.sh
exec nice -n 10 python3 -B $S/audit-fl/kill.py $S "$@"

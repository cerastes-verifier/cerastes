#!/bin/bash
# usage: runt.sh <std> <abs test path>  -> t/<base>.<std>.out
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
. $W/build/env.sh
std="$1"; f="$2"; b="$(basename "$f")"
cd /tmp/claude-1000/s/477356763462/scratchpad/q/t
setsid --wait timeout 400 $W/build/m4.6/s9/frozen/q0/cerastes verify "$f" --std=$std > "$b.$std.out" 2>&1
echo "exit $?" >> "$b.$std.out"

#!/bin/bash
# usage: run.sh <q0|base> <file.c> [std]   -> file.<bin>.out, file.<bin>.vpr
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
. $W/build/env.sh
bin="$1"; f="$2"; std="${3:-c23}"
cd "$(dirname "$f")"
b="$(basename "$f")"
setsid --wait timeout 400 $W/build/m4.6/s9/frozen/$bin/cerastes verify "$b" --std=$std --keep-vpr="$b.$bin.vpr" > "$b.$bin.out" 2>&1
echo "exit $?" >> "$b.$bin.out"

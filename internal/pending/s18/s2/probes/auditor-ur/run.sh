#!/bin/bash
# run.sh build srcfile std
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2; T=/tmp/claude-1000/s/969051992920/scratchpad/ur
b=$1; f=$2; m=$3; o=$T/out/$b/$(basename $f).$m
timeout 60 $S/frozen/$b/cerastes verify $f --std=$m --keep-vpr=$o.vpr --cerastes_verify_selftest=silicon_timeout > $o.txt 2>&1; echo "exit $?" >> $o.txt

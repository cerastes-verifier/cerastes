#!/usr/bin/env bash
# inside the container: proof.sh of the tree p1b on the lane (memrun there is a stub: the container is the memory limit)
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20; S=$W/build/s20/s1
VJ=$3 bash "$S/tools/proof.sh" "$1" "$S/$1-wt" "$1" "$2" > "$S/$1-proof.out" 2>&1

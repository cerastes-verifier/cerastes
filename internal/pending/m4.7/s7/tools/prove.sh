#!/usr/bin/env bash
# prove.sh <name> <commit> <jobs>: frozen build of a commit object, then proof.sh over its own tests
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7; N=$1; C=$2; J=$3; mkdir -p $S/$N-logs
JOBS=${BJ:-10} nice -n 5 $S/tools/mkwt.sh $N-wt $C $N > $S/$N-logs/build.log 2>&1 || { echo "BUILD FAILED"; tail -20 $S/$N-logs/build.log; exit 1; }
bash $S/tools/proof.sh $N $S/$N-wt $N $J; cat $S/$N/steps.txt

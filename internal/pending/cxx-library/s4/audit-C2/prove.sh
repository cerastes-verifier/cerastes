#!/bin/bash
# prove.sh <tag> <driver> <prog> [verify options]: one real run
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s4; D=$S/audit-C2; export PATH=$D/bin:$PATH
t=$1; b=$2; p=$3; shift 3; r=$($S/tools/memrun $S/frozen/$b/cerastes verify "$@" $p 2>&1 </dev/null); echo "$t|$b|$*|rc=$?|$(echo "$r"|head -2|tr '\n' ' '|sed "s|$W/||g"|cut -c1-260)"

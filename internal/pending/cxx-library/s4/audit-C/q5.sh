#!/bin/bash
# q5.sh <tag> <c1|base> <prog> <options...>: one real run that keeps the Viper program
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s4; A=$S/audit-C
tag=$1; bin=$2; prog=$3; shift 3
$S/tools/memrun $S/frozen/$bin/cerastes verify "$@" --keep-vpr=$A/q5/$tag.vpr $A/p/$prog.cpp > $A/q5/$tag.txt 2>&1; echo "rc=$?" >> $A/q5/$tag.txt

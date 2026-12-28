#!/bin/bash
# one Silicon run on $1, output to $1.out, wall time to $1.time; the pinned tools of this worktree; the driver's flags
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/env.sh
f="$1"
s=$(date +%s.%N)
timeout -k 5 280 "$CERASTES_JAVA" -Xss128m -Xmx6g -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 "$f" > "$f.out" 2>&1
echo "exit $? $(echo "$(date +%s.%N) - $s" | bc)" > "$f.time"

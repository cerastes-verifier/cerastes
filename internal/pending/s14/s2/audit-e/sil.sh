#!/usr/bin/env bash
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/il-analyst-l-b-wt/build/env.sh
/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/tools/memrun nice -n 10 timeout 200 $CERASTES_JAVA -Xss128m -jar $SILICON_JAR --z3Exe $Z3_EXE --numberOfErrorsToReport 0 --numberOfParallelVerifiers 4 --exhaleMode=2 $1 > $1.out 2>&1

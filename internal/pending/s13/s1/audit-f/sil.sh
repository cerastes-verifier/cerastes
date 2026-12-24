S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; A=$S/audit-f; . $S/f1-wt/build/env.sh
f=$1; $S/tools/memrun env TMPDIR=$A/tmp timeout -k 10 250 $CERASTES_JAVA -Xss128m -jar $SILICON_JAR --z3Exe $Z3_EXE --numberOfErrorsToReport 0 --numberOfParallelVerifiers 4 --exhaleMode=2 $f > $f.out 2>&1; echo "exit $?" >> $f.out

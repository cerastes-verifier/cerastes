#!/usr/bin/env bash
# runs each fixture with the command run_tests.py uses, one at a time
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/env.sh
mkdir -p $S/audit-r1/fixout
for f in "$@"; do
  b=$(basename $f .vpr)
  s=$(date +%s)
  nice -n 10 $S/tools/memrun timeout 300 $CERASTES_JAVA -Xss128m -jar $SILICON_JAR --z3Exe $Z3_EXE --numberOfErrorsToReport 0 --numberOfParallelVerifiers 8 --exhaleMode=2 $f > $S/audit-r1/fixout/$b.out 2>&1
  echo "$b rc=$? $(($(date +%s)-s))s"; grep -vE "^ *$|^Silicon [0-9(]" $S/audit-r1/fixout/$b.out | cut -c1-260
done

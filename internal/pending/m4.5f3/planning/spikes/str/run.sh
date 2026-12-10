#!/bin/bash
# usage: run.sh FILE.vpr [extra silicon flags]; one run at a time, logged to runs.log
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5 && . build/env.sh
D="$(dirname "$0")"
F=$1; shift
start=$(date +%s.%N)
timeout 300 $CERASTES_JAVA -Xss128m -jar $SILICON_JAR --z3Exe $Z3_EXE --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 "$@" $D/$F > $D/${F%.vpr}.out 2>&1
rc=$?
end=$(date +%s.%N)
t=$(echo "$end - $start" | bc)
verdict=$(grep -m1 -E "Silicon finished verification successfully|Silicon found [0-9]+ error" $D/${F%.vpr}.out)
echo "$(date +%H:%M:%S) $F [$*] rc=$rc ${t}s :: $verdict" | tee -a $D/runs.log
grep -E "^\s*\[[0-9]+\]|error|Error" $D/${F%.vpr}.out | grep -v "^Silicon found" | head -20

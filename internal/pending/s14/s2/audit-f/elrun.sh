#!/usr/bin/env bash
# elrun.sh: Silicon over audit-f/el/*.vpr (2 at a time, memrun); for each file: how many of its ELSE-PROBE lines Silicon reaches (an `assert false` that fails there)
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s2
. $W/build/env.sh
export CERASTES_JAVA SILICON_JAR Z3_EXE S
run() {
  f=$1; n=$(basename $f .vpr)
  nice -n 10 $S/tools/memrun timeout -k 5 300 "$CERASTES_JAVA" -Xss128m -Xmx4g -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 --exhaleMode=2 "$f" > $S/audit-f/elout/$n.out 2>&1
  rc=$?
  hit=0
  for ln in $(grep -n 'ELSE-PROBE' $f | cut -d: -f1); do grep -q "Assertion false might not hold. ($n.vpr@$ln\." $S/audit-f/elout/$n.out && hit=$((hit+1)); done
  echo "$n rc=$rc probes=$(grep -c ELSE-PROBE $f) reached=$hit"
}
export -f run
ls $S/audit-f/el/*.vpr | xargs -P 2 -I{} bash -c 'run {}'

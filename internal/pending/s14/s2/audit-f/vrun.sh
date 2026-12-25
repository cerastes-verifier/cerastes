#!/usr/bin/env bash
# vrun.sh file.vpr...: Silicon with cerastes's command line, through memrun, 2 at a time, in the foreground; first error lines of each
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s2
. $W/build/env.sh
export CERASTES_JAVA SILICON_JAR Z3_EXE S
run() {
  f=$1; n=$(basename $f .vpr)
  nice -n 10 $S/tools/memrun timeout -k 5 300 "$CERASTES_JAVA" -Xss128m -Xmx4g -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 --exhaleMode=2 "$f" > $S/audit-f/vout/$n.out 2>&1
  echo "== $n exit=$?"; grep -E '^  \[|No errors|error' $S/audit-f/vout/$n.out | cut -c1-260 | head -8
}
export -f run
printf '%s\n' "$@" | xargs -P 2 -I{} bash -c 'run {}'

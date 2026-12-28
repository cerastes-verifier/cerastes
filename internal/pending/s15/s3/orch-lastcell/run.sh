#!/usr/bin/env bash
# run.sh <file.vpr> [timeout] : one Silicon run through memrun; prints "name secs rc verdict"
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/env.sh
f=$1; t=${2:-180}
d=$(mktemp -d $S/orch/lastcell/tmp.XXXXXX)
cp "$f" $d/p.vpr
s=$(date +%s.%N)
out=$($S/tools/memrun timeout $t $CERASTES_JAVA -Djava.io.tmpdir=$d -Xss128m -jar $SILICON_JAR --z3Exe $Z3_EXE --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 $d/p.vpr 2>&1)
rc=$?
e=$(date +%s.%N)
echo "$out" > "${f%.vpr}.log"
v=$(echo "$out" | grep -E "Silicon finished|No errors|errors? in|verified|Verification" | tail -2 | tr '\n' ' ')
echo "$(basename $f .vpr) $(python3 -c "print(round($e-$s,1))") rc=$rc $v"
rm -rf $d

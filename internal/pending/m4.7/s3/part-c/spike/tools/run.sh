#!/bin/bash
# run.sh <name>: Silicon on fn/<name>.vpr as record 0011 item 11, under timeout and setsid; log in logs/<name>.log
S=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s3/part-c/spike
. /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/env.sh
n=$1
d=$(mktemp -d $S/logs/tmp.XXXXXX); cd "$d" || exit 9
start=$(date +%s.%N)
setsid --wait timeout -k 5 ${LIMIT:-120} nice -n 19 "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 "$S/fn/$n.vpr" > $S/logs/$n.log 2>&1
rc=$?
end=$(date +%s.%N)
echo "rc=$rc wall=$(echo "$end - $start" | bc)" >> $S/logs/$n.log
rmdir "$d" 2>/dev/null

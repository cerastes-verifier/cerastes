#!/bin/bash
# run.sh <file.vpr> [tag]: Silicon as record 0011 item 11, under timeout; log in logs/<name><tag>.log
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7
. $W/build/env.sh
S62=$W/build/m4.7/s1/s62
f=$(realpath "$1"); n=$(basename "$f" .vpr)${2:-}
d=$(mktemp -d $S62/logs/tmp.XXXXXX)
cd "$d" || exit 9
start=$(date +%s.%N)
timeout -k 5 300 "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 "$f" > $S62/logs/$n.log 2>&1
rc=$?
end=$(date +%s.%N)
echo "rc=$rc wall=$(echo "$end - $start" | bc)" >> $S62/logs/$n.log
cd /; rm -rf "$d"

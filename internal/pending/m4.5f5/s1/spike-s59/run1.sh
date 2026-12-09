#!/bin/bash
# usage: run1.sh <file.vpr>  -> prints seconds and silicon output into <file>.out
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5
f="$1"
s=$(date +%s%N)
/usr/lib/jvm/java-17-openjdk-amd64/bin/java -Xss128m -jar $W/build/m4.5f5/s1/s59-tools/silicon.jar \
  --z3Exe $W/build/m4.5f5/s1/s59-tools/z3-4.16.0-x64-glibc-2.39/bin/z3 --numberOfErrorsToReport 0 \
  --numberOfParallelVerifiers 16 --exhaleMode=2 "$f" > "${f%.vpr}.out" 2>&1
e=$(date +%s%N)
echo "$(( (e-s)/1000000 )) ms  $(basename $f)" >> "$(dirname $f)/times.log"

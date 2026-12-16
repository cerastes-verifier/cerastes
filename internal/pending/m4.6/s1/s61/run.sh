#!/bin/bash
# usage: run.sh FILE.vpr   (path relative to s61 dir or absolute); one Silicon run at a time, logged to runs.log
# the command cerastes uses (src/driver/silicon.cpp silicon_arguments), pinned tools of the main checkout, read-only
S61=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s1/s61
JAVA=/usr/lib/jvm/java-17-openjdk-amd64/bin/java
JAR=/home/mborland/Documents/cerastes/cerastes/third_party/silicon/target/scala-2.13/silicon.jar
Z3=/home/mborland/Documents/cerastes/cerastes/build/tools/z3-4.16.0-x64-glibc-2.39/bin/z3
F=$1
case "$F" in /*) ;; *) F=$S61/$F;; esac
OUT=${F%.vpr}.out
EXTRA="${S61_EXTRA:-}"
if grep -q '^predicate ' "$F"; then EXTRA="--exhaleMode=2"; fi
start=$(date +%s%N)
timeout ${TMO:-400} $JAVA -Xss128m -jar $JAR --z3Exe $Z3 --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 $EXTRA "$F" > "$OUT" 2>&1
rc=$?
end=$(date +%s%N)
ms=$(( (end - start) / 1000000 ))
verdict=$(grep -m1 -E "Silicon finished verification successfully|Silicon found [0-9]+ error" "$OUT")
load=$(cut -d' ' -f1 /proc/loadavg)
echo "$(date -u +%H:%M:%S) $(basename $F) rc=$rc wall=${ms}ms load=$load :: $verdict" | tee -a $S61/runs.log
grep -E "^\s*\[[0-9]+\]|rror" "$OUT" | grep -v "^Silicon found" | head -${NERR:-6} | cut -c1-260

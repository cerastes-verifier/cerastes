#!/bin/bash
# usage: sil.sh file.vpr  (one Silicon run, cerastes's command line, 1 verifier; prints elapsed seconds, exit code and output)
ROOT=/home/mborland/Documents/cerastes/cerastes
JAVA=/usr/lib/jvm/java-17-openjdk-amd64/bin/java
JAR=$ROOT/third_party/silicon/target/scala-2.13/silicon.jar
Z3=$ROOT/build/tools/z3-4.16.0-x64-glibc-2.39/bin/z3
f="$1"
extra=""
if grep -q '^predicate ' "$f"; then extra="--exhaleMode=2"; fi
t0=$(date +%s%N)
timeout ${TMO:-300} $JAVA -Xss128m -jar $JAR --z3Exe $Z3 --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 $extra "$f" > "${f%.vpr}.out" 2>&1
rc=$?
t1=$(date +%s%N)
echo "== $(basename $f) rc=$rc time=$(( (t1-t0)/1000000 )) ms load=$(cut -d' ' -f1 /proc/loadavg)"
grep -E "Error|error|verified|successfully|warning" "${f%.vpr}.out" | head -${MAXL:-20}

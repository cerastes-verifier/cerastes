#!/bin/bash
# one Silicon run on $1, output to $1.out, wall time to $1.time; the pinned tools of the main checkout
. /home/matt/Documents/cerastes/cerastes/build/env.sh
f="$1"; extra=""
grep -q "^predicate " "$f" && extra="--exhaleMode=2"
s=$(date +%s.%N)
timeout -k 5 280 "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 $extra "$f" > "$f.out" 2>&1
echo "exit $? $(echo "$(date +%s.%N) - $s" | bc)" > "$f.time"

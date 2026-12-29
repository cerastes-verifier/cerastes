#!/usr/bin/env bash
# vrun.sh <file.vpr>...: Silicon on each file through memrun, one at a time; output and seconds in <file>.out
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15
. $W/build/env.sh
for f in "$@"; do
    s=$(date +%s.%N)
    ( cd "$(dirname "$f")" && timeout 600 $W/build/s15/s6/tools/memrun "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 4 "$(basename "$f")" ) > "$f.out" 2>&1
    rc=$?
    e=$(date +%s.%N)
    echo "seconds $(echo "$e - $s" | bc) rc $rc" >> "$f.out"
    echo "$(basename $f) rc=$rc $(tail -1 $f.out) errors=$(grep -c '^  \[' $f.out) $(grep -m1 -E 'found no errors|verification failed|No errors|Silicon finished' $f.out)"
done

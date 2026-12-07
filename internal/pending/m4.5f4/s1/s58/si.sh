#!/bin/bash
# usage: si.sh [--exhaleMode=2] file.vpr  (the harness's Silicon line, 3 provers; run from the worktree root after . build/env.sh)
extra=""
if [[ "$1" == --exhaleMode=* ]]; then extra="$1"; shift; fi
f="$1"
s=$(date +%s.%N)
out=$("$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 3 $extra "$f" 2>&1)
e=$(date +%s.%N)
printf '%s %s %.1fs\n' "$(basename "$f")" "$extra" "$(echo "$e - $s" | bc)"
echo "$out" | grep -E "finished verification|found [0-9]+ error|^\s+\[[0-9 ]+\]|arning" | cut -c1-230

#!/bin/bash
# sil.sh <file.vpr> : Silicon as the driver runs it (exhale mode 2 when the file declares a predicate); one run
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/env.sh
f="$1"; x=""; grep -q '^predicate ' "$f" && x="--exhaleMode=2"
s=$(date +%s.%N)
timeout -k 5 ${2:-300} "$CERASTES_JAVA" -Xss128m -Xmx6g -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 $x "$f" > "$f.log" 2>&1
rc=$?; e=$(date +%s.%N)
printf '%s rc=%s %.1fs : ' "$(basename $f)" $rc $(echo "$e - $s" | bc)
grep -E "Silicon found|Silicon finished|\[[0-9]+\]|error" "$f.log" | head -${3:-6} | cut -c1-230

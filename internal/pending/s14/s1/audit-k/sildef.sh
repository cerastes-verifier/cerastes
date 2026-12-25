#!/usr/bin/env bash
# sildef.sh <file.vpr>: one direct Silicon run with default options (as Silver's tests run it), inside the session's slice
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/k1-wt/build/env.sh
f=$(readlink -f "$1"); d=$S/audit-k/run/silver; mkdir -p "$d"; cd "$d" || exit 9
exec $S/tools/memrun timeout -k 5 120 "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" "$f"

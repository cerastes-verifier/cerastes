#!/usr/bin/env bash
# sil.sh <file.vpr> : one direct Silicon run on a Viper file, as the driver calls it, inside the session's memory slice, in a private directory
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/k1-wt/build/env.sh
f=$(readlink -f "$1"); d=$S/audit-k/run/$(basename "$f").d; mkdir -p "$d"; cd "$d" || exit 9
exec $S/tools/memrun timeout -k 5 ${TMO:-300} "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 --exhaleMode=2 "$f"

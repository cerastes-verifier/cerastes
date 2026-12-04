#!/usr/bin/env bash
# audit C-b: run the pinned Silicon directly on a (hand-edited) .vpr: sil.sh <file.vpr>; output <file.vpr>.sil.txt
L=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local
. "$L/build/env.sh" 2>/dev/null
export TMPDIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/tmp
f=$1
timeout 600 "$CERASTES_JAVA" -Xss128m -Djava.io.tmpdir="$TMPDIR" -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 4 "$f" > "$f.sil.txt" 2>&1
echo "rc=$?" >> "$f.sil.txt"

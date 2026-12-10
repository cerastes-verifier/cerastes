#!/bin/bash
# usage: run.sh FILE.vpr [extra silicon flags]; one Silicon at a time; run from the directory of FILE
# (the planning ran it in its scratchpad); needs the worktree's build/env.sh sourced first
F="$1"; shift
/usr/bin/time -f %e -o "$F.time" timeout 300 "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 --exhaleMode=2 "$@" "$F" > "$F.out" 2>&1
echo "== $F exit=$? time=$(tail -1 "$F.time")s"
grep -v "^Silicon \|^$" "$F.out" | cut -c1-600 | head -${HEADN:-12}

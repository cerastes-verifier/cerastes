#!/usr/bin/env bash
# sil.sh <file.vpr> [--exhaleMode=2]: the pinned Silicon on one Viper file, in this planning's memory slice; output in <file>.out
S14=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14
. $S14/build/env.sh
f="$1"; shift
systemd-run --user --scope -q --slice=cerastes-s15plan.slice -p MemoryMax=10G -p MemorySwapMax=0 -- \
  timeout -k 5 300 "$CERASTES_JAVA" -Xss128m -Xmx4g -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 \
  --numberOfParallelVerifiers 1 "$@" "$f" > "$f.out" 2>&1
echo "exit $?" >> "$f.out"

#!/usr/bin/env bash
# run.sh <file> [verify options]: ONE verifier run of the frozen base (9e83b3fe0d, S15 session 2's) in a memory-limited scope of A2's planning.
C=${A2_CERASTES:-/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/frozen/base/cerastes}
f="$1"; shift
start=$(date +%s.%N)
systemd-run --user --scope -q --slice=cerastes-a2plan.slice -p MemoryMax=8G -p MemorySwapMax=0 -- \
  timeout -k 5 200 setsid "$C" verify "$f" --timeout=150 --keep-vpr="${f%.*}.vpr" "$@"
rc=$?
end=$(date +%s.%N)
printf 'exit %d  %.1f s  %s\n' "$rc" "$(echo "$end - $start" | bc)" "$f"

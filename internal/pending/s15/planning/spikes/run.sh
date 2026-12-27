#!/usr/bin/env bash
# run.sh <file.c> [extra cerastes options]: one verifier run with S14's frozen base build (read-only), in this planning's own memory slice
S14=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14
. $S14/build/env.sh
f="$1"; shift
exec systemd-run --user --scope -q --slice=cerastes-s15plan.slice -p MemoryMax=10G -p MemorySwapMax=0 -- \
  timeout 400 $S14/build/s14/s2/frozen/base/cerastes verify "$f" "$@"

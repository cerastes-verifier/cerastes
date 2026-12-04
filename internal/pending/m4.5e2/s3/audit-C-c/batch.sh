#!/usr/bin/env bash
# audit C-c batch: batch.sh <mode-list-or-both> <files...>; 4 parallel
A=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/audit-C-c
M=$1; shift
if [ "$M" = both ]; then M=""; fi
printf '%s\n' "$@" | xargs -P ${P:-4} -I{} bash -c "$A/run.sh {} $M"

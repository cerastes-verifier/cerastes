#!/usr/bin/env bash
# batch.sh <list-file> [P] : run every file of the list (one path per line, relative to audit-C-f) through run.sh, P at a time (default 3)
A=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-f
cd "$A" && grep -v '^#' "$1" | xargs -P ${2:-3} -I{} "$A/run.sh" "$A/{}"
echo "batch $1 OUTD=${OUTD:-out} done $(date -Is)" >> "$A/batches.done"

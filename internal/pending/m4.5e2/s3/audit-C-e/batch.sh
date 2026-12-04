#!/usr/bin/env bash
# batch.sh <list-file> : run every file of the list (one path per line, relative to audit-C-e) through run.sh, 4 at a time
A=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-e
cd "$A" && grep -v '^#' "$1" | xargs -P 4 -I{} "$A/run.sh" "$A/{}"
echo "batch $1 done $(date -Is)" >> "$A/batches.done"

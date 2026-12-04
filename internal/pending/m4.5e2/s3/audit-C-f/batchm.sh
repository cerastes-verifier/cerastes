#!/usr/bin/env bash
# batchm.sh <list-file> <P> <mode> : run every file of the list through run.sh in ONE mode, P at a time (BIN/OUTD pass through the environment)
A=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-f
cd "$A" && grep -v '^#' "$1" | xargs -P ${2:-1} -I{} "$A/run.sh" "$A/{}" $3
echo "batchm $1 mode=$3 OUTD=${OUTD:-out} done $(date -Is)" >> "$A/batches.done"

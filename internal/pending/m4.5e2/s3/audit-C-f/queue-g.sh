#!/usr/bin/env bash
# wait for the f base batch, then the g base batch one at a time (keeps my probes at 4 in parallel)
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-f
until grep -q "batch list-f-base.txt" batches.done; do sleep 5; done
BIN=/home/mborland/Documents/cerastes/cerastes/build/cerastes OUTD=base-out ./batch.sh list-g-base.txt 1

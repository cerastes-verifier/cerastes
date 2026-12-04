#!/usr/bin/env bash
# after the g base batch: the ok-only files on the base binary, one at a time
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-f
until grep -q "batch list-g-base.txt" batches.done; do sleep 5; done
BIN=/home/mborland/Documents/cerastes/cerastes/build/cerastes OUTD=base-out ./batch.sh list-ok.txt 1

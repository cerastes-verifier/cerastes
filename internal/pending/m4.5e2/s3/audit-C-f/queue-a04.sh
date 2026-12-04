#!/usr/bin/env bash
# after the base ok batch: the base binary on e/a04 again (its first run timed out at 300 s under the load of the session's timed test run)
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-f
until grep -q "batch list-ok.txt OUTD=base-out" batches.done; do sleep 5; done
BIN=/home/mborland/Documents/cerastes/cerastes/build/cerastes OUTD=base-out ./run.sh $PWD/e/a04_ens_unnamed_row.c
echo "queue a04 base done $(date -Is)" >> batches.done

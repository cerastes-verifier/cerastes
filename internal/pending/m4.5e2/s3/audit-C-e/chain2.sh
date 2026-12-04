#!/usr/bin/env bash
# audit C-e: the second chain of batches (after list4): text and dating probes, the fixed hunt probes, the addendum probes, then the same dating and addendum probes on the main checkout's pre-session binary
A=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-e
cd "$A"
until grep -q "list4.txt done" batches.done 2>/dev/null; do sleep 5; done
./batch.sh list5.txt
./batch.sh list7.txt
./batch.sh list6.txt
BIN=/home/mborland/Documents/cerastes/cerastes/build/cerastes OUTD=base-out ./batch.sh list5base.txt
BIN=/home/mborland/Documents/cerastes/cerastes/build/cerastes OUTD=base-out ./batch.sh list6.txt
echo n/n03t_nested_f2_check.c > list8.txt
./batch.sh list8.txt
echo "chain2 done $(date -Is)" >> batches.done

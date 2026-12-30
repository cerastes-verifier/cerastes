#!/usr/bin/env bash
# The mutation lane over the tests of order.lst, one tool run a test, 3 workers; a test with a finished out/<name>.jsonl is skipped, so running it again resumes it.
# Run as: MEM_RUNNER=1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/tools/memrun bash /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/lane.sh  (from anywhere)
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/env.sh
export TMPDIR=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/tmp
while read -r t; do
  n=$(basename "$t")
  [ -f "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/out/$n.jsonl" ] && continue
  start=$(date +%s)
  python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/scripts/viper_mutate.py --vpr-dir /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/vpr --jobs 3 --out "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/out/$n.jsonl.tmp" "$t" > "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/out/$n.log" 2>&1 && mv "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/out/$n.jsonl.tmp" "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/out/$n.jsonl"
  echo "$n rc=$? secs=$(($(date +%s)-start))" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/progress.log
done < /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/order.lst
echo DONE >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1/test-mutator/mut-e/progress.log

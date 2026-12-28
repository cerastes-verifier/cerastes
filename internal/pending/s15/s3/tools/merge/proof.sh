#!/usr/bin/env bash
# the merged build over the merged tests, and our own a1 build over our tests that the base does not have
export CERASTES_JOBS=1
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1-wt || exit 1
nice -n 5 python3 scripts/regen_vpr.py --out /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1/vpr --cerastes /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/frozen/join/cerastes -j 10 > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1/regen.log 2>&1; echo "regen merged rc=$?"
git diff --name-only --diff-filter=AM fceea164a0 a992af820042bbc7970bc7bd71cec0509f714bd8 -- tests doc | grep -E '\.(c|cpp)$' > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1/ours.lst
nice -n 5 python3 scripts/regen_vpr.py --out /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1/ours --cerastes /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/frozen/a1/cerastes -j 8 --only $(cat /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1/ours.lst) > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1/ours.log 2>&1; echo "regen ours rc=$?"
tail -1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1/regen.log; tail -1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1/ours.log

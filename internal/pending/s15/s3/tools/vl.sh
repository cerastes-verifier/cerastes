#!/usr/bin/env bash
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/a1-wt || exit 1
rm -rf /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/pa1-vl; python3 scripts/regen_vpr.py --out /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/pa1-vl --cerastes /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/frozen/a1/cerastes -j 6 --only $(cat /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/orch/vl.lst)

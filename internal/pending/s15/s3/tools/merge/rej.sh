#!/usr/bin/env bash
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/join-wt || exit 1
export CERASTES_JOBS=1
MEM_ONE=16G /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/tools/memrun nice -n 5 python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/tools/rejtexts.py /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/join-rej/rej-out build -j 5 > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/join-rej/log 2>&1; tail -1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/join-rej/log

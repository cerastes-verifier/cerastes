#!/bin/bash
# the full check of q1020-m47 on this workstation: started by systemd-run (unit m5b-check), 10 jobs, 46 GB
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-q1020
date -u > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s2/check.start
CERASTES_JOBS=10 CERASTES_LONG=1 nice -n 5 scripts/check.sh > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s2/check.log 2>&1
echo $? > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s2/check.exit
date -u > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s2/check.end

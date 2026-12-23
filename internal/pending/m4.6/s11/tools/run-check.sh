#!/bin/bash
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
date -u > /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/check.start
CERASTES_LONG=1 CERASTES_JOBS=7 scripts/check.sh > /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/check.log 2>&1
echo $? > /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/check.exit
date -u > /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/check.end

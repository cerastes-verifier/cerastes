#!/usr/bin/env bash
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2
export TMPDIR=$PWD/build/m4.5e2/tmp
. build/m4.5e2/box.env
scp -q -i ~/.ssh/id_rsa build/m4.5e2/edg/probe25/* matt@clang4.cpp.al:cerastes-e1e2/edg/build/e2s2-probe25/
scripts/box_lane.sh run edg bash build/e2s2-probe25/run.sh > build/m4.5e2/logs/e29o-probe.log 2>&1
scripts/box_lane.sh run edg bash build/e2s2-probe25c/run.sh > build/m4.5e2/logs/e29o-probe-c.log 2>&1
scripts/box_lane.sh run edg python3 scripts/rejections.py build/e2s2-edg29o-rej.txt --base build/e2s2-rejected-base.txt -j 4 > build/m4.5e2/logs/e29o-rej.log 2>&1
echo finished > build/m4.5e2/logs/e29o.done

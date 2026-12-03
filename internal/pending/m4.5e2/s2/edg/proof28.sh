#!/usr/bin/env bash
set -u
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2
export TMPDIR=$PWD/build/m4.5e2/tmp
. build/m4.5e2/box.env
scripts/box_lane.sh ship edg refs/tmp/e2-edg28 > build/m4.5e2/logs/e28-ship.log 2>&1 || exit 1
scripts/box_lane.sh build edg --fast > build/m4.5e2/logs/e28-build-lane.log 2>&1 || exit 1
scripts/box_lane.sh run edg python3 scripts/rejections.py build/e2s2-edg28-rej.txt --base build/e2s2-rejected-base.txt -j 4 > build/m4.5e2/logs/e28-rej.log 2>&1; echo "rej rc $?" > build/m4.5e2/logs/e28-proof.done
scripts/box_lane.sh run edg python3 scripts/regen_vpr.py --out build/e2s2-edg28-regen -j 4 > build/m4.5e2/logs/e28-regen.log 2>&1; echo "regen rc $?" >> build/m4.5e2/logs/e28-proof.done
scripts/box_lane.sh run edg python3 scripts/vprdiff.py build/e2s2-base/regen build/e2s2-edg28-regen > build/m4.5e2/logs/e28-vprdiff.log 2>&1; echo "vprdiff rc $?" >> build/m4.5e2/logs/e28-proof.done
ssh -i ~/.ssh/id_rsa matt@clang4.cpp.al 'cd ~/cerastes-e1e2/edg && git status --short | wc -l; git log -1 --oneline' >> build/m4.5e2/logs/e28-proof.done 2>&1
echo finished >> build/m4.5e2/logs/e28-proof.done

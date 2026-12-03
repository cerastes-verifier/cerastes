#!/usr/bin/env bash
set -u
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2
export TMPDIR=$PWD/build/m4.5e2/tmp
. build/m4.5e2/box.env
L=build/m4.5e2/logs
# open tree: probes and rejections
scripts/box_lane.sh ship edg refs/tmp/e2-edg30o > $L/e30o-ship.log 2>&1 || exit 1
scripts/box_lane.sh build edg --fast > $L/e30o-build.log 2>&1 || exit 1
scp -q -i ~/.ssh/id_rsa build/m4.5e2/edg/probe25/* matt@clang4.cpp.al:cerastes-e1e2/edg/build/e2s2-probe25/
scripts/box_lane.sh run edg bash build/e2s2-probe25/run.sh > $L/e30o-probe.log 2>&1
scripts/box_lane.sh run edg bash build/e2s2-probe25c/run.sh > $L/e30o-probe-c.log 2>&1
scripts/box_lane.sh run edg python3 scripts/rejections.py build/e2s2-edg30o-rej.txt --base build/e2s2-rejected-base.txt -j 4 > $L/e30o-rej.log 2>&1
# closed tree: the proof
scripts/box_lane.sh ship edg refs/tmp/e2-edg30 > $L/e30-ship.log 2>&1 || exit 1
scripts/box_lane.sh build edg --fast > $L/e30-build-lane.log 2>&1 || exit 1
scripts/box_lane.sh run edg python3 scripts/rejections.py build/e2s2-edg30-rej.txt --base build/e2s2-rejected-base.txt -j 4 > $L/e30-rej.log 2>&1; echo "rej rc $?" > $L/e30-proof.done
scripts/box_lane.sh run edg python3 scripts/regen_vpr.py --out build/e2s2-edg30-regen -j 4 > $L/e30-regen.log 2>&1; echo "regen rc $?" >> $L/e30-proof.done
scripts/box_lane.sh run edg python3 scripts/vprdiff.py build/e2s2-base/regen build/e2s2-edg30-regen > $L/e30-vprdiff.log 2>&1; echo "vprdiff rc $?" >> $L/e30-proof.done
ssh -i ~/.ssh/id_rsa matt@clang4.cpp.al 'cd ~/cerastes-e1e2/edg && git status --short | wc -l; git log -1 --oneline; grep -c "kPointerArithmeticAnnotations {false}" src/backend/encode.cpp' >> $L/e30-proof.done 2>&1
echo finished >> $L/e30-proof.done

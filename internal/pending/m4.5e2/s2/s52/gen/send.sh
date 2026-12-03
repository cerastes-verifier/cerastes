#!/usr/bin/env bash
# usage: send.sh <subdir under build/m4.5e2/s52> : copy to lane il build/s52/<subdir> and run the harness over it (verbose), output to build/m4.5e2/s52/out-<subdir>.txt
set -u
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2
. build/m4.5e2/box.env
export TMPDIR=$PWD/build/m4.5e2/tmp
d=$1
ssh -i ~/.ssh/id_rsa matt@clang4.cpp.al "rm -rf cerastes-e1e2/il/build/s52/$d; mkdir -p cerastes-e1e2/il/build/s52"
scp -q -i ~/.ssh/id_rsa -r build/m4.5e2/s52/$d matt@clang4.cpp.al:cerastes-e1e2/il/build/s52/$d
scripts/box_lane.sh run il bash -c "uptime; python3 scripts/run_tests.py -v build/s52/$d; uptime" > build/m4.5e2/s52/out-$d.txt 2>&1
tail -5 build/m4.5e2/s52/out-$d.txt

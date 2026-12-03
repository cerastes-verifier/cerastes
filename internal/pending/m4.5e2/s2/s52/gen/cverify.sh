#!/usr/bin/env bash
# usage: cverify.sh <subdir under build/m4.5e2/s52> <file.c>... : ship the dir to lane il build/s52/<subdir>, run `build/cerastes verify --keep-vpr` on each file (C23), output to out-<subdir>.txt; the .vpr files are copied back into the same local dir
set -u
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2
. build/m4.5e2/box.env
export TMPDIR=$PWD/build/m4.5e2/tmp
d=$1; shift
ssh -i ~/.ssh/id_rsa matt@clang4.cpp.al "rm -rf cerastes-e1e2/il/build/s52/$d; mkdir -p cerastes-e1e2/il/build/s52"
scp -q -i ~/.ssh/id_rsa -r build/m4.5e2/s52/$d matt@clang4.cpp.al:cerastes-e1e2/il/build/s52/$d
cmds=""
for f in "$@"; do cmds="$cmds echo == $f; build/cerastes verify build/s52/$d/$f --keep-vpr=build/s52/$d/${f%.c}.vpr; echo exit=\$?;"; done
scripts/box_lane.sh run il bash -c "uptime; $cmds uptime" > build/m4.5e2/s52/out-$d.txt 2>&1
scp -q -i ~/.ssh/id_rsa "matt@clang4.cpp.al:cerastes-e1e2/il/build/s52/$d/*.vpr" build/m4.5e2/s52/$d/ 2>/dev/null
tail -20 build/m4.5e2/s52/out-$d.txt

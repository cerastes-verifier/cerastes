#!/bin/bash
# ship.sh <subdir-of-ax>...: tar the named files/dirs under ax, send them into the lane's build/audit-X/
set -e
AX=/tmp/claude-1000/s/817144640848/scratchpad/ax
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2
export TMPDIR=$PWD/build/m4.5e2/tmp
. build/m4.5e2/box.env
b64=$(tar -C "$AX" -czf - "$@" | base64 -w0)
scripts/box_lane.sh run audit sh -c "mkdir -p build/audit-X && echo $b64 | base64 -d | tar -xzf - -C build/audit-X && ls build/audit-X | head -50"

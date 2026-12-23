#!/usr/bin/env bash
# move-pin.sh: after Commit 3, bring $W's submodule, build/edg and binaries to the new pin, under the build lock (waits for the s736 frozen build, which reads the old one).
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7
S=$W/build/m4.7/s3
until [ -e "$S/frozen/s736/README" ]; do sleep 5; done
exec 9> "$W/build/m4.7/build.lock"
flock 9
git -C "$W/third_party/edg" checkout -q --detach 0fb5ec0fc83e8b99b1314204eaf75c4fa546ac50
git -C "$W" checkout -q -- src/backend/register_attributes.cpp
CERASTES_BUILD_JOBS=4 nice -n 19 "$W/scripts/bootstrap.sh" --build-only
python3 "$W/scripts/edg_tree.py" check
echo "moved $(date -u +%FT%TZ)"

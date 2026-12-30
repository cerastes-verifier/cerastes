#!/usr/bin/env bash
# chkcut.sh: the checks of a commit's own tree (format, headers) in a detached worktree made from the index of the main worktree.
set -u
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8; S=$W/build/m4.8/s1; D=$S/chk-cut
T=$(git -C "$W" write-tree); git -C "$W" worktree add --detach -q "$D" HEAD; git -C "$D" read-tree -u --reset "$T"
for d in edg silicon vlibc; do rmdir "$D/third_party/$d" 2>/dev/null; ln -s "$W/third_party/$d" "$D/third_party/$d"; done
mkdir -p "$D/build"; for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done
sed -e "s#^export CERASTES_ROOT=.*#export CERASTES_ROOT=\"$D\"#" -e "s#^export CERASTES_INCLUDE_DIR=.*#export CERASTES_INCLUDE_DIR=\"$D/include\"#" "$W/build/env.sh" > "$D/build/env.sh"
( . "$D/build/env.sh"; python3 "$D/scripts/run_tests.py" --check-headers 2>&1 | tail -3; "$D/scripts/format.sh" --check 2>&1 | tail -3; echo "format rc=${PIPESTATUS[0]}" )
git -C "$W" worktree remove --force "$D"

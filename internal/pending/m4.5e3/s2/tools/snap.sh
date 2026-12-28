#!/usr/bin/env bash
# snap.sh <name>: a snapshot commit of the whole working tree (tracked changes, deletions, untracked files under src
# tests scripts doc internal include; SNAP_PATHS narrows the list) on HEAD through a temporary index; ref refs/tmp/e3-<name>; prints the commit.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3
cd "$W"
export GIT_INDEX_FILE="$W/build/m4.5e3/s2/idx-snap-$1"
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
read -r -a paths <<< "${SNAP_PATHS:-src tests scripts doc internal include}"
git add -A -- "${paths[@]}"
t=$(git write-tree)
c=$(echo "M4.5e3 session 2: snapshot $1 (not to be landed)" | git commit-tree "$t" -p HEAD)
unset GIT_INDEX_FILE
git update-ref "refs/tmp/e3-$1" "$c"
echo "$c"
git diff --stat HEAD "$c" | tail -1

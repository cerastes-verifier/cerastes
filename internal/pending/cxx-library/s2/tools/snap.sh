#!/usr/bin/env bash
# snap.sh <name>: a snapshot commit of the whole working tree (tracked changes, deletions, untracked files under src
# tests scripts doc internal) on HEAD through a temporary index; ref refs/tmp/cxxlib-s2-<name>; prints the commit.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library
cd "$W"
export GIT_INDEX_FILE="$W/build/cxx-library/s2/idx-snap-$1"
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
git add -A -- src tests scripts doc internal include
t=$(git write-tree)
c=$(echo "C++ library row session 2: snapshot $1 (not to be landed)" | git commit-tree "$t" -p HEAD)
unset GIT_INDEX_FILE
git update-ref "refs/tmp/cxxlib-s2-$1" "$c"
echo "$c"
git diff --stat HEAD "$c" | tail -1

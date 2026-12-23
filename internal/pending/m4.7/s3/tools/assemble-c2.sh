#!/usr/bin/env bash
# assemble-c2.sh <message-file>: Commit 2's object: the whole working tree (src tests scripts doc internal include) on HEAD.
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7
S=$W/build/m4.7/s3
cd "$W"
export GIT_INDEX_FILE="$S/idx-c2"
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
git add -A -- src tests scripts doc internal include
t=$(git write-tree)
c=$(git commit-tree "$t" -p HEAD -F "$1")
unset GIT_INDEX_FILE
git update-ref refs/tmp/m4.7-s3-c2 "$c"
echo "$c"

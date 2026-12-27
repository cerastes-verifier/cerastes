#!/usr/bin/env bash
# snap.sh <name> [<path>...]: a snapshot commit of the working tree (tracked changes, deletions, untracked files) under the
# paths (default: src tests scripts doc internal include) on HEAD through a temporary index, everything else at HEAD;
# ref refs/tmp/e1f-s1-<name>; prints the commit and its diff's last line.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f
export GIT_INDEX_FILE="$W/build/m4.5e1f/s1/idx-snap-$1"
rm -f "$GIT_INDEX_FILE"
git -C "$W" read-tree HEAD
name=$1
shift
if [ $# = 0 ]; then set -- src tests scripts doc internal include; fi
git -C "$W" add -A -- "$@"
t=$(git -C "$W" write-tree)
c=$(echo "M4.5e1f session 1: snapshot $name (not to be landed)" | git -C "$W" commit-tree "$t" -p HEAD)
unset GIT_INDEX_FILE
git -C "$W" update-ref "refs/tmp/e1f-s1-$name" "$c"
echo "$c"
git -C "$W" diff --stat HEAD "$c" | tail -1

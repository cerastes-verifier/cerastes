#!/usr/bin/env bash
# snapsrc.sh <name> <path...>: a snapshot commit of HEAD plus the named paths of the working tree only; ref refs/tmp/s14-s1-<name>
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14
cd "$W"; N=$1; shift
export GIT_INDEX_FILE="$W/build/s14/s1/idx-snap-$N"; rm -f "$GIT_INDEX_FILE"
git read-tree HEAD; git add -A -- "$@"
t=$(git write-tree); c=$(echo "S14 session 1: snapshot $N (not to be landed)" | git commit-tree "$t" -p HEAD)
unset GIT_INDEX_FILE; git update-ref "refs/tmp/s14-s1-$N" "$c"; echo "$c"; git diff --stat HEAD "$c" | tail -1

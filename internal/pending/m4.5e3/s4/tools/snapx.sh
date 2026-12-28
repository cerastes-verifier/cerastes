#!/usr/bin/env bash
# snapx.sh <name> <parent> [paths]: a snapshot commit of S/f2-wt's working tree (default paths: src tests scripts doc) over <parent>'s tree; ref refs/tmp/e3-<name>
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3; S=$W/build/m4.5e3/s4; X=$S/f2-wt
N=$1; P=$2; shift 2; [ $# -gt 0 ] || set -- src tests scripts doc
G=$(git -C "$W" rev-parse --absolute-git-dir)
export GIT_INDEX_FILE="$S/idx-snap-$N"; rm -f "$GIT_INDEX_FILE"
git --git-dir="$G" --work-tree="$X" read-tree "$P"
(cd "$X" && git --git-dir="$G" --work-tree="$X" add -A -- "$@")
t=$(git --git-dir="$G" write-tree)
c=$(echo "M4.5e3 session 4: snapshot $N (not to be landed)" | git --git-dir="$G" commit-tree "$t" -p "$P")
unset GIT_INDEX_FILE
git -C "$W" update-ref "refs/tmp/e3-$N" "$c"; echo "$c"; git -C "$W" diff --stat "$P" "$c" -- src | tail -n 8

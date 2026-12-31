#!/usr/bin/env bash
# cut3.sh <parent> <name> <message file> <patch,patch,..> <file with paths of W>: like cut.sh with several patches and a list of paths
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library
par=$(git -C "$W" rev-parse --verify "$1^{commit}"); shift; name=$1; msg=$2; patches=$3; list=$4
[[ "$name" =~ ^[a-z0-9-]+$ ]]
export GIT_INDEX_FILE="$W/build/cxx-library/s3/idx-cut-$name"
[ ! -e "$GIT_INDEX_FILE" ]
git -C "$W" read-tree "$par"
IFS=, read -ra ps <<< "$patches"; for p in "${ps[@]}"; do git -C "$W" apply --cached --whitespace=nowarn "$p"; done
git -C "$W" add -A --pathspec-from-file="$list"
c=$(git -C "$W" commit-tree "$(git -C "$W" write-tree)" -p "$par" -F "$msg")
rm -f "$GIT_INDEX_FILE"; unset GIT_INDEX_FILE
git -C "$W" update-ref "refs/tmp/cxxlib-s3-$name" "$c"
echo "$c"; git -C "$W" diff --stat "$par" "$c" | tail -1

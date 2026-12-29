#!/usr/bin/env bash
# cut-c2.sh <name>: W's paths without the third commit's tests (S/test-mutator4/c3-files.txt), on HEAD
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s2
export GIT_INDEX_FILE="$S/idx-$1"; rm -f "$GIT_INDEX_FILE"
git -C "$W" read-tree HEAD; git -C "$W" add -A -- src tests scripts doc internal include .github README.md
while read -r f; do git -C "$W" rm -q --cached --ignore-unmatch -- "$f"; done < "$S/test-mutator4/c3-files.txt"
t=$(git -C "$W" write-tree); c=$(echo "candidate $1 (not to be landed)" | git -C "$W" commit-tree "$t" -p "$(git -C "$W" rev-parse HEAD)")
unset GIT_INDEX_FILE; git -C "$W" update-ref "refs/tmp/cxxlib-s2-$1" "$c"; echo "$c"

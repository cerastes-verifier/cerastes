#!/usr/bin/env bash
# cut.sh <ref-name> <message-file> <path>...  : build a commit object on HEAD from exactly the given paths (working-tree
# contents; a path missing from the working tree is removed), via a temporary index; print the commit and its stat.
# Does not move HEAD; land with: git merge --ff-only <commit> (from the worktree, with a clean index for those paths).
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
ref="$1"; msg="$2"; shift 2
export GIT_INDEX_FILE="$W/build/m4.6/s11/idx-$ref"
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
for p in "$@"; do
  if [ -e "$p" ]; then git update-index --add -- "$p"; else git update-index --remove -- "$p"; fi
done
t=$(git write-tree)
c=$(git commit-tree "$t" -p HEAD -F "$msg")
unset GIT_INDEX_FILE
git update-ref "refs/tmp/m4.6-s11-$ref" "$c"
echo "$c"
git diff --stat HEAD "$c" | tail -20

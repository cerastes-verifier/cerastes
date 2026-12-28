#!/usr/bin/env bash
# cut3.sh <name>: Commit 3's tree: src and include from refs/tmp/e3-b2, tests, scripts, doc, internal and the pages from the working tree; ref refs/tmp/e3-<name>
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3
export GIT_INDEX_FILE="$W/build/m4.5e3/s3/idx-cut-$1"
rm -f "$GIT_INDEX_FILE"
git -C "$W" read-tree HEAD
git -C "$W" add -A -- tests scripts doc internal
git -C "$W" rm -r -q --cached -- src include
git -C "$W" read-tree --prefix=src/ refs/tmp/e3-b2:src
git -C "$W" read-tree --prefix=include/ refs/tmp/e3-b2:include
t=$(git -C "$W" write-tree)
unset GIT_INDEX_FILE
c=$(echo "M4.5e3 session 3: $1, Commit 3's tree (not to be landed)" | git -C "$W" commit-tree "$t" -p HEAD)
git -C "$W" update-ref "refs/tmp/e3-$1" "$c"
echo "$c"

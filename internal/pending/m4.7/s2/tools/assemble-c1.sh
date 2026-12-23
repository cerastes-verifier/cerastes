#!/usr/bin/env bash
# assemble-c1.sh <message-file>: Commit 1's object: snapshot a3's tree, with the final lint, its fixtures, the comment mark in
# lower.cpp and the two documents changed since. Prints the commit; does not land it.
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7
S=$W/build/m4.7/s2
cd "$W"
export GIT_INDEX_FILE="$S/idx-c1"
rm -f "$GIT_INDEX_FILE"
git read-tree 62a9194acadd46edbde06b49275ef9033c5dca91
git add -A -- internal/questions.md internal/decisions/0011-verify-driver.md
git add -A -- tests/memory/negative/fnptr_invariant_designator_broken.c tests/memory/negative/fnptr_invariant_designator_ne_broken.c tests/memory/negative/fnptr_static_owning_member.c tests/memory/negative/fnptr_static_owning_pointer.c tests/memory/negative/fnptr_static_owning_reached.c
r=$(git hash-object -w -- "$S/c1/docs/0076.md")
git update-index --add --cacheinfo 100644,"$r",internal/decisions/0076-function-pointers.md
h=$(git hash-object -w -- "$S/il-analyst-c/c1/lower.cpp")
git update-index --add --cacheinfo 100644,"$h",src/vir/lower.cpp
t=$(git write-tree)
c=$(git commit-tree "$t" -p HEAD -F "$1")
unset GIT_INDEX_FILE
git update-ref refs/tmp/m4.7-s2-c1 "$c"
echo "$c"
git diff --stat 62a9194acadd46edbde06b49275ef9033c5dca91 "$c"

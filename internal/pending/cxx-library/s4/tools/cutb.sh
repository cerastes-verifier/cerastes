#!/usr/bin/env bash
# cutb.sh <parent>: Part B's candidate on top of <parent> (Commit C), from the files of W as they are now and the paths given in
# s4/orch/paths-b.txt; the driver's self-test is whole again.  Prints the commit; refs/tmp/cxxlib-s4-cb names it.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s4
export GIT_INDEX_FILE=$S/idx-cut-cb; [ ! -e "$GIT_INDEX_FILE" ]; trap 'rm -f "$S/idx-cut-cb"' EXIT
git -C "$W" read-tree "$1"
git -C "$W" add -A --pathspec-from-file="$S/orch/paths-b.txt"
c=$(git -C "$W" commit-tree "$(git -C "$W" write-tree)" -p "$1" -F "$S/orch/msg-b.txt")
git -C "$W" update-ref refs/tmp/cxxlib-s4-cb "$c"; echo "$c"

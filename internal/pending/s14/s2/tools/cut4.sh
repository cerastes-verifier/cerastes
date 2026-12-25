#!/usr/bin/env bash
# cut4.sh: Commit 4 (Parts P and D) as a commit object on HEAD (Commit E): the port, its twins, the tutorial with its examples, m4.8-triage.md; ref refs/tmp/s14-s2-c4
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s2
export GIT_INDEX_FILE="$S/idx-c4"; rm -f "$GIT_INDEX_FILE"
git -C "$W" read-tree HEAD
git -C "$W" add -A -- tests/memory/verifast/push_all.c tests/memory/negative/push_all_*.c doc internal/notes/m4.8-triage.md
c=$(git -C "$W" commit-tree "$(git -C "$W" write-tree)" -p "$(git -C "$W" rev-parse HEAD)" -F "$S/rec/msg-4.txt")
unset GIT_INDEX_FILE; git -C "$W" update-ref refs/tmp/s14-s2-c4 "$c"; echo "$c"; git -C "$W" diff --stat HEAD "$c" | tail -1

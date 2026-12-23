#!/usr/bin/env bash
# cutmerge.sh <ref> <message file>: the merge commit object (parents HEAD and MERGE_HEAD) from the working tree's tracked files, through a temporary index
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s5
MH=$(git -C "$W" rev-parse MERGE_HEAD); H=$(git -C "$W" rev-parse HEAD)
git -C "$W" diff --no-renames --name-only HEAD | sort -u > "$S/merge-files.txt"
if (cd "$W" && xargs grep -lE '^(<<<<<<< |>>>>>>> )' < "$S/merge-files.txt" 2>/dev/null | grep -v 'handoff-conflict'); then echo "conflict markers left" >&2; exit 1; fi
export GIT_INDEX_FILE=$S/idx-merge; rm -f "$GIT_INDEX_FILE"; git -C "$W" read-tree HEAD
while IFS= read -r f; do if [ -e "$W/$f" ]; then git -C "$W" update-index --add -- "$f"; else git -C "$W" update-index --force-remove -- "$f"; fi; done < "$S/merge-files.txt"
t=$(git -C "$W" write-tree); unset GIT_INDEX_FILE
c=$(git -C "$W" commit-tree "$t" -p "$H" -p "$MH" -F "$2"); git -C "$W" update-ref "refs/tmp/m4.7-s5-$1" "$c"; echo "$c"; wc -l < "$S/merge-files.txt"

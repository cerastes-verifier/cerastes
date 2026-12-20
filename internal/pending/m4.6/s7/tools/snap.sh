#!/usr/bin/env bash
# Snapshot: a commit object = HEAD + the listed worktree files (modified/new: their bytes; missing: deleted), under refs/tmp/<name>.
# Usage: snap.sh <ref name> <file list file>
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
NAME=${1:?ref}; LIST=${2:?list}
export GIT_INDEX_FILE=$W/build/m4.6/s7/snap-$NAME.index
rm -f "$GIT_INDEX_FILE"; git read-tree HEAD
while read -r p; do
  [[ -z "$p" ]] && continue
  if [[ -e "$p" ]]; then git update-index --add --cacheinfo "$(stat -c %a "$p" | sed 's/^7../100755/;s/^6../100644/'),$(git hash-object -w "$p"),$p"; else git rm -q --cached -- "$p"; fi
done < "$LIST"
T=$(git write-tree); C=$(git commit-tree "$T" -p HEAD -m "snapshot $NAME")
git update-ref "refs/tmp/$NAME" "$C"; rm -f "$GIT_INDEX_FILE"
echo "refs/tmp/$NAME = $C"; git diff --stat HEAD "$C" | tail -1

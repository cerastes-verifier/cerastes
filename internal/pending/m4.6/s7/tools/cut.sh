#!/usr/bin/env bash
# Cut a commit object (not landed): HEAD + each listed path from its source. List lines: "<path> <source>", source W
# (the worktree's bytes; a missing file is deleted) or a ref (the path's blob in that ref; absent there: deleted), or
# "<dir>/ W" for every file under a worktree directory. Usage: cut.sh <expected HEAD> <list> <message file> <out name>
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
EXPECT=${1:?head}; LIST=${2:?list}; MSG=${3:?msg}; OUT=${4:?name}
[[ "$(git rev-parse HEAD)" == "$(git rev-parse "$EXPECT")" ]] || { echo "HEAD is not $EXPECT" >&2; exit 1; }
export GIT_INDEX_FILE=$W/build/m4.6/s7/cut-$OUT.index
rm -f "$GIT_INDEX_FILE"; git read-tree HEAD
add_w() { local p=$1; if [[ -e "$p" ]]; then local m=100644; [[ -x "$p" ]] && m=100755; git update-index --add --cacheinfo "$m,$(git hash-object -w "$p"),$p"; else git rm -q --cached --ignore-unmatch -- "$p"; fi; }
while read -r p src; do
  [[ -z "$p" || "$p" == \#* ]] && continue
  if [[ "$src" == W ]]; then
    if [[ "$p" == */ ]]; then while IFS= read -r f; do add_w "$f"; done < <(find "${p%/}" -type f | sort); else add_w "$p"; fi
  elif [[ "$src" == F:* ]]; then
    git update-index --add --cacheinfo "100644,$(git hash-object -w "${src#F:}"),$p"
  else
    if git cat-file -e "$src:$p" 2>/dev/null; then
      m=$(git ls-tree "$src" -- "$p" | awk '{print $1}'); git update-index --add --cacheinfo "$m,$(git rev-parse "$src:$p"),$p"
    else git rm -q --cached --ignore-unmatch -- "$p"; fi
  fi
done < "$LIST"
git diff --cached --stat HEAD | tail -1
T=$(git write-tree); C=$(git commit-tree "$T" -p HEAD -F "$MSG")
echo "$C" > "$W/build/m4.6/s7/cut-$OUT.commit"; rm -f "$GIT_INDEX_FILE"
echo "commit $OUT object $C (not landed)"; git diff --name-status HEAD "$C"

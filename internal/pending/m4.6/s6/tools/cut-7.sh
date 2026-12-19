#!/usr/bin/env bash
# M4.6 session 6, Commit 7 (Part P): the ports and their twins (24 test files) and Part P's reports, on a temporary index.
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
S=build/m4.6/s6
EXPECT_HEAD=${1:?the commit before}
[[ "$(git rev-parse HEAD)" == "$(git rev-parse "$EXPECT_HEAD")" ]] || { echo "HEAD is not $EXPECT_HEAD" >&2; exit 1; }
export GIT_INDEX_FILE=$W/$S/cut7.index
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
n=0
while read -r st p; do
  [[ "$st" == '??' ]] || { echo "unexpected $st $p" >&2; exit 1; }
  git update-index --add --cacheinfo "100644,$(git hash-object -w "$p"),$p"; n=$((n + 1))
done < $S/c7-tests.txt
[[ $n -eq 24 ]] || { echo "expected 24, got $n" >&2; exit 1; }
git add -- internal/pending/m4.6/s6/p
extra="$(git diff --cached --name-only HEAD | grep -v -E '^(tests/|internal/pending/m4\.6/s6/p/)' || true)"
[[ -z "$extra" ]] || { echo "unexpected staged: $extra" >&2; exit 1; }
git diff --cached --stat HEAD | tail -1
T=$(git write-tree)
C=$(git commit-tree "$T" -p HEAD -F $S/msgs/commit-7.txt)
echo "$C" > $S/cut7.commit
unset GIT_INDEX_FILE
echo "commit 7 object $C (not landed)"

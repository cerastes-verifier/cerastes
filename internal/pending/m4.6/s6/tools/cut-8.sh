#!/usr/bin/env bash
# M4.6 session 6, Commit 8 (Part H): src = the frozen h3 snapshot's (refs/tmp/m4.6-s6-h3, src 6ab1cb41); Part H's tests
# (c8-tests.txt: heap_char_*, s61_d fixtures, the F4 retirements, own_payload_reject_string.c re-expected); the lint
# from the audited H lint ref; the record and encoding.md from the worktree; Part H's reports.
# Usage: cut-8.sh <commit before> <H lint ref>
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
S=build/m4.6/s6
EXPECT_HEAD=${1:?commit before}; LINTREF=${2:?H lint ref}
[[ "$(git rev-parse HEAD)" == "$(git rev-parse "$EXPECT_HEAD")" ]] || { echo "HEAD is not $EXPECT_HEAD" >&2; exit 1; }
[[ "$(git rev-parse refs/tmp/m4.6-s6-h3:src)" == "68c404ccd0141a28afa3c2c8fa112286d6b07ec9" ]] || { echo "h2 src moved" >&2; exit 1; }
[[ -z "$(git diff --stat refs/tmp/m4.6-s6-h3 -- src)" ]] || { echo "worktree src differs from h2" >&2; exit 1; }
export GIT_INDEX_FILE=$W/$S/cut8.index
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
git rm -r -q --cached src
git read-tree --prefix=src/ refs/tmp/m4.6-s6-h3:src
n=0
while read -r st p; do
  case "$st" in
    D) git rm -q --cached -- "$p" ;;
    '??'|M) git update-index --add --cacheinfo "100644,$(git hash-object -w "$p"),$p" ;;
    *) echo "unexpected $st $p" >&2; exit 1 ;;
  esac
  n=$((n + 1))
done < $S/c8-tests.txt
[[ $n -eq 89 ]] || { echo "expected 89 test paths, got $n" >&2; exit 1; }
for f in $(git diff --name-only HEAD $LINTREF -- scripts/lint_viper.py scripts/test_lint_viper.py scripts/lint_mutate.py scripts/test_lint_mutate.py scripts/viper_tokens scripts/testdata); do
  git update-index --add --cacheinfo "100644,$(git rev-parse $LINTREF:"$f"),$f"
done
for f in internal/decisions/0075-chars-and-strings.md internal/encoding.md; do
  git update-index --add --cacheinfo "100644,$(git hash-object -w "$f"),$f"
done
git add -- internal/pending/m4.6/s6/h
extra="$(git diff --cached --name-only HEAD | grep -v -E '^(src/|tests/|scripts/(lint_viper|test_lint_viper|lint_mutate|test_lint_mutate)\.py$|scripts/viper_tokens/|scripts/testdata/|internal/decisions/0075-chars-and-strings\.md$|internal/encoding\.md$|internal/pending/m4\.6/s6/h/)' || true)"
[[ -z "$extra" ]] || { echo "unexpected staged: $extra" >&2; exit 1; }
git diff --cached --stat HEAD | tail -1
T=$(git write-tree)
C=$(git commit-tree "$T" -p HEAD -F $S/msgs/commit-8.txt)
echo "$C" > $S/cut8.commit
unset GIT_INDEX_FILE
echo "commit 8 object $C (not landed)"

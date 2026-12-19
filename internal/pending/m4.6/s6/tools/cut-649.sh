#!/usr/bin/env bash
# M4.6 session 6: question 649's pins and record item 10 (l), FIX5's issue-2 pins, the one-past literal, and the two
# slow forall twins moved to the long tier (question 646) with a fast twin. Built on a temporary index from explicit
# paths, on top of Commit 6. The record without Part H's paragraph; questions 647 to 650.
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
S=build/m4.6/s6
EXPECT_HEAD=${1:?Commit 6 hash}
[[ "$(git rev-parse HEAD)" == "$(git rev-parse "$EXPECT_HEAD")" ]] || { echo "HEAD is not $EXPECT_HEAD" >&2; exit 1; }
export GIT_INDEX_FILE=$W/$S/cut649.index
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
n=0
while read -r st p; do
  case "$st" in
    D) git rm -q --cached -- "$p" ;;
    '??') git update-index --add --cacheinfo "100644,$(git hash-object -w "$p"),$p" ;;
    *) echo "unexpected $st $p" >&2; exit 1 ;;
  esac
  n=$((n + 1))
done < $S/c649-tests.txt
[[ $n -eq 41 ]] || { echo "expected 41 test paths, got $n" >&2; exit 1; }
# the record: the worktree's without the paragraph "Amended before H's code" (Part H's commit adds it)
python3 - "$W" <<'PY'
import sys, subprocess
w = sys.argv[1]
p = 'internal/decisions/0075-chars-and-strings.md'
lines = open(w + '/' + p).read().split('\n')
i = [k for k, l in enumerate(lines) if l.startswith("    - **Amended before H's code**")]
j = [k for k, l in enumerate(lines) if l.startswith("17. **`main(int argc")]
assert len(i) == 1 and len(j) == 1 and i[0] < j[0], (i, j)
out = lines[:i[0]] + lines[j[0]:]
data = '\n'.join(out).encode()
head = subprocess.run(['git', 'show', 'HEAD:' + p], capture_output=True, check=True, cwd=w).stdout
added = [l for l in data.decode().split('\n') if l not in set(head.decode().split('\n'))]
assert any('Amended in session 6' in l for l in added), 'no (l) block'
assert not any("Amended before H's code" in l or 'counted_size' in l for l in added), 'H text left'
blob = subprocess.run(['git', 'hash-object', '-w', '--stdin'], input=data, capture_output=True, check=True, cwd=w).stdout.decode().strip()
subprocess.run(['git', 'update-index', '--cacheinfo', '100644,' + blob + ',' + p], check=True, cwd=w)
print('record: %d lines added' % len(added))
PY
git update-index --add --cacheinfo "100644,$(git hash-object -w internal/questions.md),internal/questions.md"
git add -- internal/pending/m4.6/s6/649
extra="$(git diff --cached --name-only HEAD | grep -v -E '^(tests/|internal/decisions/0075-chars-and-strings\.md$|internal/questions\.md$|internal/pending/m4\.6/s6/649/)' || true)"
[[ -z "$extra" ]] || { echo "unexpected staged: $extra" >&2; exit 1; }
if git diff --cached --name-only HEAD | grep -E 'heap_char|verifast/|const_array|/memcmp_|/memcpy|/strlen_'; then echo "foreign test staged" >&2; exit 1; fi
git diff --cached --stat HEAD | tail -2
T=$(git write-tree)
C=$(git commit-tree "$T" -p HEAD -F $S/msgs/commit-649.txt)
echo "$C" > $S/cut649.commit
unset GIT_INDEX_FILE
echo "commit object $C (not landed)"

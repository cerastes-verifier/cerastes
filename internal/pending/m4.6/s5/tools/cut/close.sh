#!/usr/bin/env bash
# M4.6 session 5's close commit from explicit paths (the worktree also holds C2 uncommitted: never `git add -A`).
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
S=build/m4.6/s5
[[ "$(git rev-parse HEAD)" == "$(git rev-parse dc7d606b)" ]] || { echo "HEAD is not dc7d606b" >&2; exit 1; }
for f in internal/status.md internal/handoff.md $S/msgs/commit-close.txt; do
  if grep -n '\[CHECK\]\|\[MACHINES\]\|\[TIME\]' "$f"; then echo "placeholder left in $f" >&2; exit 1; fi
done
[[ $(wc -l < internal/handoff.md) -le 250 ]] || { echo "handoff over 250 lines" >&2; exit 1; }
export GIT_INDEX_FILE=$W/$S/close.index
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
git add -- internal/status.md internal/handoff.md internal/questions.md internal/notes/m4.6.md internal/notes/m8.md \
  internal/notes/m4.8.md plan.md internal/pending/m4.6/s5
bad="$(git diff --cached --name-only HEAD | grep -E '^(src/|tests/|scripts/|internal/encoding\.md$)' || true)"
[[ -z "$bad" ]] || { echo "unexpected: $bad" >&2; exit 1; }
git diff --cached --stat HEAD | tail -3
T=$(git write-tree)
C=$(git commit-tree "$T" -p HEAD -F $S/msgs/commit-close.txt)
unset GIT_INDEX_FILE
git update-ref refs/heads/m4.6 "$C" dc7d606b
git reset -q
git add -N src/viper/selftest_cases69.inc 2>/dev/null || true
git log --oneline -2
git status --short | grep -v '^??' | head -20

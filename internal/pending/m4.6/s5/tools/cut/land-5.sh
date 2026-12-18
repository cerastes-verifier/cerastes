#!/usr/bin/env bash
# Land Commit 5 after check-5's checks: update the branch, reset the index, re-add the .inc intent, show the residue.
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
S=build/m4.6/s5
C=$(cat $S/cut5.commit)
[[ "$(git rev-parse HEAD)" == "$(git rev-parse 96cf3b3e)" ]] || { echo "HEAD moved" >&2; exit 1; }
[[ "$(git rev-parse "$C^")" == "$(git rev-parse HEAD)" ]] || { echo "parent mismatch" >&2; exit 1; }
git update-ref refs/heads/m4.6 "$C" 96cf3b3e
git reset -q
git add -N src/viper/selftest_cases69.inc 2>/dev/null || true
git log --oneline -3
echo "== residue src"; git diff --stat HEAD -- src | tail -12
echo "== residue scripts"; git diff --stat HEAD -- scripts
echo "== residue encoding.md"; git diff HEAD -- internal/encoding.md | grep '^[-+]' | grep -v '^+++\|^---' | cut -c1-120
echo "== residue tracked tests"; git diff --stat HEAD -- tests | tail -5
echo "== untracked tests"; git status --short --untracked-files=all tests | grep '^??' | grep -v -E 'const_array_|s61_b_table|lit_recursion_own_literal_keeps_alarm' || echo "(only C2's)"

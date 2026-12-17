#!/usr/bin/env bash
# M4.6 session 4: Commit 4 (Part V, V2) from the m4.6 worktree's real index. Run from the worktree root.
# Takes V2's paths only; leaves internal/questions.md (close commit) and question 628's pending files (its own commit).
set -euo pipefail
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
[[ -z "$(git diff --cached --name-only)" ]] || { echo "index not empty" >&2; exit 1; }
git add -- src include tests \
  scripts/check_vlibc_headers.sh scripts/run_tests.py scripts/test_run_tests.py \
  internal/decisions/0011-verify-driver.md internal/decisions/0075-chars-and-strings.md \
  internal/encoding.md internal/il-inventory.md \
  internal/pending/m4.6/s4/auditor-v2d-report.md \
  internal/pending/m4.6/s4/il-analyst-spike-report-1.md internal/pending/m4.6/s4/il-analyst-spike-report-2.md \
  internal/pending/m4.6/s4/test-mutator-v2b-report-1.md
# nothing of question 628 may be in it
if git diff --cached --name-only | grep -E 'sysroute|system_read|system_route|part-sys|auditor-sys|bootstrap.sh|format.sh'; then
  echo "628 or CI file staged" >&2; exit 1
fi
# nor any 628 content in a staged V2 file
if git diff --cached | grep -E 'program_file_read_as_system|SystemIncludeRoute|system_read'; then
  echo "628 content staged" >&2; exit 1
fi
git diff --cached --stat | tail -3
git commit -q -F build/m4.6/s4/msgs/commit-4.txt
git log --oneline -1

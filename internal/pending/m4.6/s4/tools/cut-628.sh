#!/usr/bin/env bash
# M4.6 session 4: question 628's commit (a program file the front end read as a system file is refused).
# Stages 628's paths only; leaves internal/questions.md and the notes (close commit).
set -euo pipefail
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
[[ -z "$(git diff --cached --name-only)" ]] || { echo "index not empty" >&2; exit 1; }
cmp build/cerastes build/m4.6/s4/frozen/sys2/cerastes || { echo "build/cerastes is not frozen/sys2" >&2; exit 1; }
git add -- src scripts/object_identity.py scripts/test_run_tests.py \
  tests/scalar doc/modules/ROOT/pages/verifying.adoc doc/modules/ROOT/pages/error-messages.adoc \
  doc/modules/ROOT/examples/verifying \
  internal/decisions/0011-verify-driver.md internal/encoding.md internal/il-inventory.md \
  internal/pending/m4.6/s4/part-sys-encoder.md internal/pending/m4.6/s4/auditor-sys-report.md \
  internal/pending/m4.6/s4/auditor-sys2-report.md internal/pending/m4.6/s4/auditor-sys3-report.md
# anything else staged is a mistake
extra="$(git diff --cached --name-only | grep -v -E '^(src/|scripts/(object_identity|test_run_tests)\.py$|tests/scalar/|doc/modules/ROOT/|internal/decisions/0011-verify-driver\.md$|internal/(encoding|il-inventory)\.md$|internal/pending/m4\.6/s4/)' || true)"
[[ -z "$extra" ]] || { echo "unexpected staged: $extra" >&2; exit 1; }
# the source committed is the source frozen/sys was built from
frozen_src=85dfcabdf7a9feb95e7a8b801cd12573b110cf47; frozen_inc=3f01eb4196f564097a55efc0d4e7994e63e8dbc7
[[ "$(git write-tree --prefix=src/)" == "$frozen_src" ]] || { echo "src differs from frozen/sys2's source" >&2; exit 1; }
[[ "$(git write-tree --prefix=include/)" == "$frozen_inc" ]] || { echo "include differs from frozen/sys2's source" >&2; exit 1; }
echo "src and include = frozen/sys2's source"
git diff --cached --stat | tail -3
git commit -q -F build/m4.6/s4/msgs/commit-628.txt
git log --oneline -1

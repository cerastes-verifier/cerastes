#!/usr/bin/env bash
# M4.6 session 5: the CI-fix commit, then the 633/634 commit, built from patches on a temporary index (the worktree
# also holds Part C1's uncommitted work). Run from the worktree.
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
S=build/m4.6/s5
[[ "$(git rev-parse HEAD)" == "$(git rev-parse 1c9b5526)" ]] || { echo "HEAD moved" >&2; exit 1; }
export GIT_INDEX_FILE=$W/$S/cut.index
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
# --- commit A: the CI fix
git apply --cached $S/test-mutator-c2/ci/ci-fix.patch
TA=$(git write-tree)
CA=$(git commit-tree "$TA" -p HEAD -F $S/msgs/commit-ci.txt)
echo "commit A $CA"
# --- commit B: 633 and 634
git apply --cached $S/fix634.patch
git apply --cached $S/fix633.patch
git apply --cached $S/test-mutator-c2/ci/633-unit-test.patch
git add -- tests/scalar/negative/reject_header_directive_then_include.c tests/scalar/negative/reject_header_line_last.c \
  tests/scalar/negative/reject_header_linemarker_last.c tests/scalar/negative/reject_header_linemarker_last_nested.c \
  tests/scalar/negative/reject_header_linemarker_last_system_flag.c tests/scalar/negative/reject_header_two_directives_last.c \
  tests/scalar/negative/reject_line_directive_last.c tests/scalar/negative/reject_linemarker_last.c \
  tests/scalar/negative/reject_linemarker_last_nl.c tests/scalar/negative/reject_primary_pair_last.c \
  tests/scalar/headers/line_directive_last.h tests/scalar/headers/line_include_after.h tests/scalar/headers/line_include_inner.h \
  tests/scalar/headers/line_marker_last.h tests/scalar/headers/line_marker_last_flag3.h \
  tests/scalar/headers/line_marker_last_outer.h tests/scalar/headers/line_two_last.h \
  internal/decisions/0011-verify-driver.md doc/modules/ROOT/pages/verifying.adoc \
  internal/pending/m4.6/s5/fix-design.md internal/pending/m4.6/s5/auditor-fix-report.md internal/pending/m4.6/s5/fix-evidence
extra="$(git diff --cached --name-only HEAD | grep -v -E '^(src/(backend/(encode\.cpp|system_read\.cpp|verify_config\.(h|cpp))|driver/(verify_main|selftest)\.cpp)|scripts/test_run_tests\.py|tests/scalar/(negative|headers)/|internal/decisions/0011-verify-driver\.md|internal/encoding\.md|doc/modules/ROOT/pages/verifying\.adoc|internal/pending/m4\.6/s5/)' || true)"
[[ -z "$extra" ]] || { echo "unexpected staged: $extra" >&2; exit 1; }
[[ "$(git write-tree --prefix=src/)" == "b7227b0d019e24932a8b86b7eb0527de5290008b" ]] || { echo "src differs from frozen/fix" >&2; exit 1; }
[[ "$(git write-tree --prefix=include/)" == "3f01eb4196f564097a55efc0d4e7994e63e8dbc7" ]] || { echo "include differs" >&2; exit 1; }
[[ "$(git ls-files -s scripts/test_run_tests.py | awk '{print $2}')" == "$(git hash-object scripts/test_run_tests.py)" ]] || { echo "test_run_tests.py differs from the worktree's" >&2; exit 1; }
echo "src and include = frozen/fix's source"
TB=$(git write-tree)
CB=$(git commit-tree "$TB" -p "$CA" -F $S/msgs/commit-fix.txt)
echo "commit B $CB"
git diff --stat "$CA" "$CB" | tail -3
unset GIT_INDEX_FILE
git update-ref refs/heads/m4.6 "$CB" "$(git rev-parse 1c9b5526)"
git reset -q
git add -N src/viper/selftest_cases68.inc
git log --oneline -3

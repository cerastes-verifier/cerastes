#!/usr/bin/env bash
# M4.6 session 6, Commit 6 (Part C2), built on a temporary index from explicit paths (the worktree also holds Part H,
# the ports, the session's pins and the CI split). src = the audited C2 snapshot (refs/tmp/m4.6-s5-c2park, src 73ad289e);
# C2's tests and internal/encoding.md from the same ref (dc7d606b..ref; nothing in those paths changed dc7d606b..HEAD);
# the lint from the audited lint snapshot ($LINTREF, CL3); C2's session-6 reports into internal/pending/m4.6/s6/.
# Usage: cut-6.sh <lint snapshot ref>.  Writes the commit object to build/m4.6/s6/cut6.commit; does not land it.
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
S=build/m4.6/s6
LINTREF=${1:?lint snapshot ref}
PARK=refs/tmp/m4.6-s5-c2park
HEAD0=$(git rev-parse HEAD)
[[ "$HEAD0" == "$(git rev-parse b0c98f71)" ]] || { echo "HEAD is not b0c98f71" >&2; exit 1; }
[[ "$(git rev-parse $PARK:src)" == "73ad289ec77185177d7923967d30dbee3c3f1d86" ]] || { echo "park src moved" >&2; exit 1; }
[[ -z "$(git diff --name-only dc7d606b HEAD -- src tests internal/encoding.md)" ]] || { echo "src/tests/encoding changed since dc7d606b" >&2; exit 1; }
export GIT_INDEX_FILE=$W/$S/cut6.index
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
# src: exactly the audited C2 snapshot
git rm -r -q --cached src
git read-tree --prefix=src/ $PARK:src
[[ "$(git write-tree --prefix=src/)" == "73ad289ec77185177d7923967d30dbee3c3f1d86" ]] || { echo "src != 73ad289e" >&2; exit 1; }
# C2's tests and encoding.md: the ref's changes since dc7d606b, applied path by path
git diff --name-status dc7d606b $PARK -- tests internal/encoding.md > $S/cut6-paths.txt
while IFS=$'\t' read -r st p; do
  case "$st" in
    D) git rm -q --cached -- "$p" ;;
    A|M) git update-index --add --cacheinfo "100644,$(git rev-parse $PARK:"$p"),$p" ;;
    *) echo "unexpected status $st $p" >&2; exit 1 ;;
  esac
done < $S/cut6-paths.txt
# the lint: exactly the blobs of the audited lint snapshot, which must equal the worktree's
LINTP=$(git diff --name-only HEAD $LINTREF -- scripts/lint_viper.py scripts/test_lint_viper.py scripts/lint_mutate.py scripts/test_lint_mutate.py scripts/viper_tokens scripts/testdata/part_c2)
[[ -n "$LINTP" ]] || { echo "no lint change in $LINTREF" >&2; exit 1; }
for f in $LINTP; do
  b=$(git rev-parse $LINTREF:"$f")
  # the worktree may already hold later lint work (Part H): the blobs come from the audited ref only
  git update-index --add --cacheinfo "100644,$b,$f"
done
# C2's session-6 reports
git add -- internal/pending/m4.6/s6/c2
# guards: nothing of Part H, the ports, the pins, the CI split
if git diff --cached --name-only HEAD | grep -E 'heap_char|selftest_cases70|verifast/|forall_not|lit_reads_elem|lit_owns_elem|lit_offset_one_past|check_parts|ci\.yml|check\.sh|ci_profile|ci_toolchains|test_run_tests|questions\.md|0075-chars'; then echo "foreign file staged" >&2; exit 1; fi
extra="$(git diff --cached --name-only HEAD | grep -v -E '^(src/|scripts/(lint_viper|test_lint_viper|lint_mutate|test_lint_mutate)\.py$|scripts/viper_tokens/|scripts/testdata/part_c2/|tests/|internal/encoding\.md$|internal/pending/m4\.6/s6/c2/)' || true)"
[[ -z "$extra" ]] || { echo "unexpected staged: $extra" >&2; exit 1; }
git diff --cached --stat HEAD | tail -3
T=$(git write-tree)
C=$(git commit-tree "$T" -p HEAD -F $S/msgs/commit-6.txt)
echo "$C" > $S/cut6.commit
unset GIT_INDEX_FILE
echo "commit 6 object $C (tree $T); not landed"

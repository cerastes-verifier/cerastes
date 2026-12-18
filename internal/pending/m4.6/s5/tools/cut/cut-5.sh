#!/usr/bin/env bash
# M4.6 session 5, Commit 5 (Part C1), built on a temporary index from explicit paths (the worktree also holds C2).
# src = the final frozen/c1c's source (refs/tmp/m4.6-s5-c1c2, src a009001e); tests from the generator's manifest and the named files;
# encoding.md = the worktree's without C2's paragraph. Run from the worktree, after the lint is final and re-read.
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
S=build/m4.6/s5
HEAD0=$(git rev-parse HEAD)
[[ "$HEAD0" == "$(git rev-parse 96cf3b3e)" ]] || { echo "HEAD is not 96cf3b3e" >&2; exit 1; }
export GIT_INDEX_FILE=$W/$S/cut5.index
rm -f "$GIT_INDEX_FILE"
git read-tree HEAD
# src: exactly frozen/c1c's
git rm -r -q --cached src
git read-tree --prefix=src/ refs/tmp/m4.6-s5-c1c2:src
[[ "$(git write-tree --prefix=src/)" == "a009001e914051f6ede779c818e9cde1d197af4d" ]] || { echo "src != frozen/c1c" >&2; exit 1; }
# the lint (C1's final): exactly the blobs of the re-read lint snapshot refs/tmp/m4.6-s5-cl2
LINTP="scripts/lint_viper.py scripts/test_lint_viper.py scripts/lint_mutate.py scripts/test_lint_mutate.py scripts/testdata/part_c1"
git rm -r -q --cached --ignore-unmatch -- $LINTP
git ls-tree -r refs/tmp/m4.6-s5-cl2 -- $LINTP | git update-index --index-info
for f in $(git ls-tree -r --name-only refs/tmp/m4.6-s5-cl2 -- $LINTP); do
  [[ "$(git hash-object "$f")" == "$(git rev-parse refs/tmp/m4.6-s5-cl2:"$f")" ]] || { echo "worktree $f != cl2" >&2; exit 1; }
done
# tests: the generator's manifest without the one test that needs C2's mapped row
grep -v '^#' $S/test-mutator-c/manifest.tsv | cut -f1 | grep '^tests/' | grep -v 'lit_recursion_own_literal_keeps_alarm\.c$' > $S/cut5-tests.txt
xargs -a $S/cut5-tests.txt git add --
git add -- tests/memory/headers/lit_msg.h tests/memory/headers/lit_macro_init_hdr.h tests/memory/headers/lit_embed_data.bin \
  tests/scalar/negative/reject_has_include.c \
  tests/scalar/negative/reject_has_include_header.c tests/scalar/negative/reject_has_include_next.c \
  tests/scalar/negative/headers/has_include_quoted.h tests/scalar/negative/headers/has_include_next_quoted.h
git add -- tests/memory/negative/lit_offset_past_end_{local_read,local_noread,deref,return_read,return_unread,assign_read,assign_noread}.c
ls tests/viper-smoke/memory/s61_b_*.vpr | grep -v 's61_b_table' | xargs git add --
# the five retired pins (answers 635, 636, 637; Flip F3)
git rm -q --cached tests/memory/negative/str_reject_arg_literal.c tests/memory/negative/str_reject_arg_literal_offset.c \
  tests/vlibc/negative/string_reject_string_literal_argument.c tests/memory/negative/char_reject_macro_user.c \
  tests/memory/negative/reject_string_literal_pointer.c
# the record, the encoding notes without C2's paragraph, the session's pending inputs
git add -- internal/decisions/0075-chars-and-strings.md
python3 - "$W" <<'PY'
import sys, subprocess
w = sys.argv[1]
lines = open(w + '/internal/encoding.md').read().split('\n')
idx = [i for i, l in enumerate(lines) if l.startswith("**`const` arrays of integers and characters (M4.6 Part C2")]
assert len(idx) == 1, idx
i = idx[0]
assert lines[i + 1] == '', 'no blank after C2 paragraph'
out = lines[:i] + lines[i + 2:]
data = '\n'.join(out).encode()
blob = subprocess.run(['git', 'hash-object', '-w', '--stdin'], input=data, capture_output=True, check=True, cwd=w).stdout.decode().strip()
subprocess.run(['git', 'update-index', '--cacheinfo', '100644,' + blob + ',internal/encoding.md'], check=True, cwd=w)
PY
git add -- internal/pending/m4.6/s5/part-c-encoder.md internal/pending/m4.6/s5/part-c-vir.md internal/pending/m4.6/s5/go-c1.md \
  internal/pending/m4.6/s5/go-c1b.md internal/pending/m4.6/s5/auditor-c1-report.md internal/pending/m4.6/s5/auditor-c1b-report.md \
  internal/pending/m4.6/s5/auditor-c1c-report.md internal/pending/m4.6/s5/auditor-cl-report.md internal/pending/m4.6/s5/c1-evidence
[[ -f internal/pending/m4.6/s5/auditor-cl2-report.md ]] && git add -- internal/pending/m4.6/s5/auditor-cl2-report.md
# guard: nothing of C2
if git diff --cached --name-only HEAD | grep -E 'const_array|s61_b_table|selftest_cases69|global_array_reject_qualifiers|array_reject_const_array'; then echo "C2 file staged" >&2; exit 1; fi
extra="$(git diff --cached --name-only HEAD | grep -v -E '^(src/|scripts/(lint_viper|test_lint_viper|lint_mutate|test_lint_mutate)\.py$|scripts/testdata/part_c1/|tests/|internal/decisions/0075-chars-and-strings\.md$|internal/encoding\.md$|internal/pending/m4\.6/s5/)' || true)"
[[ -z "$extra" ]] || { echo "unexpected staged: $extra" >&2; exit 1; }
git diff --cached --stat HEAD | tail -3
T=$(git write-tree)
C=$(git commit-tree "$T" -p HEAD -F $S/msgs/commit-5.txt)
echo "$C" > $S/cut5.commit
echo "commit 5 object $C (not landed: run tools/land-5.sh after the checks)"

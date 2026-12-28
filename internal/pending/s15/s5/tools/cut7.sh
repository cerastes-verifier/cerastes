#!/usr/bin/env bash
# cut7.sh: Commit 7's tree in a side worktree: HEAD, Part P's paths from snapshot c7, the four lint files and their fixtures from the branch s15-part-p, the documents from the working tree
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15; S=$W/build/s15/s5
C7=$(git -C $W rev-parse refs/tmp/s15-s5-c7); P=$(git -C $W rev-parse s15-part-p); BASE=9a8af61c23
export GIT_INDEX_FILE=$S/idx-cut7; rm -f $GIT_INDEX_FILE; git -C $W read-tree HEAD
LINT='scripts/lint_viper.py scripts/lint_mutate.py scripts/test_lint_viper.py scripts/test_lint_mutate.py'
git -C $W diff --name-only --no-renames $BASE $C7 | while read -r f; do
  case " $LINT " in *" $f "*) src=$P;; *) src=$C7;; esac
  case $f in internal/decisions/*|internal/questions.md|internal/notes/*|internal/pending/*) continue;;
    scripts/testdata/part_sp/ro_guard_rows*|scripts/testdata/part_sp/ro_guard_framed*|scripts/testdata/part_sp/ro_unknown_gp*|scripts/testdata/part_sp/wf_own_tie*) continue;; esac
  if e=$(git -C $W ls-tree $src -- "$f") && [ -n "$e" ]; then
    m=${e%% *}; b=$(echo "$e" | awk '{print $3}'); git -C $W update-index --add --cacheinfo "$m,$b,$f"
  else git -C $W update-index --force-remove "$f"; fi
done
for f in internal/decisions/0078-const-objects.md internal/decisions/0041-globals-and-static-locals.md internal/decisions/0075-chars-and-strings.md internal/questions.md internal/notes/m8.md internal/notes/s15.md; do
  git -C $W update-index --add --cacheinfo "100644,$(git -C $W hash-object -w $W/$f),$f"; done
git -C $W ls-files --others --exclude-standard internal/pending/s15/s4 >/dev/null
( cd $W && git add internal/pending/s15/s4 internal/pending/s15/s5/counsel-report-2.md internal/pending/s15/s5/edg-backend-report-1.md internal/pending/s15/s5/proof-commit7.txt )
T=$(git -C $W write-tree); echo $T
git -C $W diff --stat HEAD $T | tail -3

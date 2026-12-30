#!/usr/bin/env bash
# park-f3.sh <last commit of s21>: cut F3's patches against it from snapshot p6 and check that they apply.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21; S=$W/build/s21/s1; L=$(git -C $W rev-parse "$1"); P=$S/close/pending/f3
if git -C $W cat-file -e $L:src/viper/selftest_cases123.inc 2>/dev/null; then echo "F4 is in $1"; fi
T=$(git -C $W merge-tree --write-tree --merge-base=refs/tmp/s21-s1-f4 $L refs/tmp/s21-s1-p6 | head -1) || true
echo "merged tree $T"
git -C $W diff --name-only $L $T -- src tests | while read -r f; do git -C $W show $T:"$f" 2>/dev/null | grep -lq '^<<<<<<<' && echo "CONFLICT $f"; done || true
git -C $W diff --binary $L $T -- src tests > $P/f3-src-tests.patch
git -C $W diff --binary refs/tmp/s21-s1-f4 refs/tmp/s21-s1-p6 -- doc internal > $P/f3-docs.patch
git -C $W diff --binary 1a51161637 refs/tmp/s21-s1-p6 -- src tests doc internal > $P/f3-full-on-base.patch
I=$S/tmp.idx; rm -f $I; GIT_INDEX_FILE=$I git -C $W read-tree $L; GIT_INDEX_FILE=$I git -C $W apply --cached --check $P/f3-src-tests.patch && echo "src and tests apply on $1"
GIT_INDEX_FILE=$I git -C $W read-tree 1a51161637; GIT_INDEX_FILE=$I git -C $W apply --cached --check $P/f3-full-on-base.patch && echo "full patch applies on 1a51161637"
rm -f $I; wc -c $P/*.patch

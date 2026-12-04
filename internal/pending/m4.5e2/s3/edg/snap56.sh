#!/usr/bin/env bash
# e2-edg56 = e2-il74 tree + encode55.cpp (the join)
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3
cd "$W"
export TMPDIR=$W/build/m4.5e2/tmp
BASE=refs/tmp/e2-il74
mk() { local idx tree blob commit
  idx="$TMPDIR/snapidx.$$"; rm -f "$idx"
  blob="$(git hash-object -w "$2")"
  GIT_INDEX_FILE="$idx" git read-tree "$BASE"
  GIT_INDEX_FILE="$idx" git update-index --cacheinfo 100644,"$blob",src/backend/encode.cpp
  tree="$(GIT_INDEX_FILE="$idx" git write-tree)"; rm -f "$idx"
  commit="$(git commit-tree "$tree" -p "$BASE" -m "snapshot $1 (not a session commit)")"
  git update-ref "refs/tmp/$1" "$commit"; echo "refs/tmp/$1 $commit blob $blob"; }
mk e2-edg56 build/m4.5e2/edg/encode55.cpp

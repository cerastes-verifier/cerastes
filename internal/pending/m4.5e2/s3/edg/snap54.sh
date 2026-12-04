#!/usr/bin/env bash
# e2-edg54 (closed: both constants false) and e2-edg54p (probe: both true; NEVER a commit candidate) = e2-il70's tree + build/m4.5e2/edg/encode54{,p}.cpp
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3
cd "$W"
export TMPDIR=$W/build/m4.5e2/tmp
BASE=refs/tmp/e2-il70
mk() { local idx tree blob commit
  idx="$TMPDIR/snapidx.$$"; rm -f "$idx"
  blob="$(git hash-object -w "$2")"
  GIT_INDEX_FILE="$idx" git read-tree "$BASE"
  GIT_INDEX_FILE="$idx" git update-index --cacheinfo 100644,"$blob",src/backend/encode.cpp
  tree="$(GIT_INDEX_FILE="$idx" git write-tree)"; rm -f "$idx"
  commit="$(git commit-tree "$tree" -p "$BASE" -m "snapshot $1 (not a session commit)")"
  git update-ref "refs/tmp/$1" "$commit"; echo "refs/tmp/$1 $commit blob $blob"; }
mk e2-edg54 build/m4.5e2/edg/encode54.cpp
mk e2-edg54p build/m4.5e2/edg/encode54p.cpp

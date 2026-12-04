#!/usr/bin/env bash
# snapshot e2-edg51 (closed) and e2-edg51p (probe: gate open AND kOffsetAtomsLowered true) = e2-il64's tree + the worktree's encode.cpp. NEVER a commit candidate (the p tree).
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3
cd "$W"
export TMPDIR=$W/build/m4.5e2/tmp
BASE=refs/tmp/e2-il64
mk() { local idx tree blob commit
  idx="$TMPDIR/snapidx.$$"; rm -f "$idx"
  blob="$(git hash-object -w "$2")"
  GIT_INDEX_FILE="$idx" git read-tree "$BASE"
  GIT_INDEX_FILE="$idx" git update-index --cacheinfo 100644,"$blob",src/backend/encode.cpp
  tree="$(GIT_INDEX_FILE="$idx" git write-tree)"; rm -f "$idx"
  commit="$(git commit-tree "$tree" -p "$BASE" -m "snapshot $1 (not a session commit)")"
  git update-ref "refs/tmp/$1" "$commit"; echo "refs/tmp/$1 $commit blob $blob"; }
mk e2-edg51 src/backend/encode.cpp
sed -e 's/kPointerArithmeticAnnotations {false}/kPointerArithmeticAnnotations {true}/' -e 's/kOffsetAtomsLowered {false}/kOffsetAtomsLowered {true}/' src/backend/encode.cpp > "$TMPDIR/encode_probe51.cpp"
grep -c 'kPointerArithmeticAnnotations {true}\|kOffsetAtomsLowered {true}' "$TMPDIR/encode_probe51.cpp"
mk e2-edg51p "$TMPDIR/encode_probe51.cpp"

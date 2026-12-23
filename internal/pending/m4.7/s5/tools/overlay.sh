#!/usr/bin/env bash
# overlay.sh <ref> <base commit> <message file> <parents "p1 p2"> [path=file ...]: a commit object: <base>'s tree with each path replaced by the file ("-" deletes)
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s5; R=$1; B=$2; M=$3; P=$4; shift 4
export GIT_INDEX_FILE=$S/idx-ov-$R; rm -f "$GIT_INDEX_FILE"; git -C "$W" read-tree "$B"
for a in "$@"; do p=${a%%=*}; f=${a#*=}
  if [ "$f" = "-" ]; then git -C "$W" update-index --force-remove -- "$p"; continue; fi
  mode=$(git -C "$W" ls-tree "$B" -- "$p" | cut -d' ' -f1); [ -n "$mode" ] || mode=100644
  h=$(git -C "$W" hash-object -w -- "$f"); git -C "$W" update-index --add --cacheinfo "$mode,$h,$p"; done
t=$(git -C "$W" write-tree); unset GIT_INDEX_FILE; pa=(); for q in $P; do pa+=(-p "$(git -C "$W" rev-parse "$q")"); done
c=$(git -C "$W" commit-tree "$t" "${pa[@]}" -F "$M"); git -C "$W" update-ref "refs/tmp/m4.7-s5-$R" "$c"; echo "$c"

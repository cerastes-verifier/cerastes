#!/usr/bin/env bash
# cut_lane.sh <ref> <message file> <lane letter|-> [path=file ...] : (orchestrator) commit object on s16's HEAD: every changed/new/deleted
# path of the lane's worktree (but third_party) against the lane's HEAD, each of which must be unchanged on s16 since that HEAD
# (else give it as path=file, joined by hand), plus the given path=file specs from anywhere. Prints the commit; ref refs/tmp/s16-s1-<ref>.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16; S=$W/build/s16/s1
ref=$1; msg=$2; x=$3; shift 3
declare -A given; for s in "$@"; do given["${s%%=*}"]="${s#*=}"; done
export GIT_INDEX_FILE=$S/idx-cut-$ref; rm -f "$GIT_INDEX_FILE"
git -C "$W" read-tree s16
if [[ $x != - ]]; then
  L=$S/lane-$x; H=$(git -C "$L" rev-parse HEAD)
  while IFS= read -r p; do
    [[ -n "${given[$p]:-}" ]] && continue
    if ! git -C "$W" diff --quiet "$H" s16 -- "$p"; then echo "JOIN NEEDED: $p" >&2; exit 1; fi
    if [[ -e $L/$p ]]; then m=100644; [[ -x $L/$p ]] && m=100755
      git -C "$W" update-index --add --cacheinfo $m,"$(git -C "$W" hash-object -w -- "$L/$p")","$p"
    else git -C "$W" update-index --force-remove -- "$p"; fi
  done < <(cd / && env -u GIT_INDEX_FILE git -C "$L" ls-files --modified --deleted --others --exclude-standard -- . ':!third_party' | sort -u;
           env -u GIT_INDEX_FILE git -C "$L" diff --name-only --cached --diff-filter=A | sort -u)
fi
for p in "${!given[@]}"; do
  m=100644; [[ -x "${given[$p]}" ]] && m=100755
  git -C "$W" update-index --add --cacheinfo $m,"$(git -C "$W" hash-object -w -- "${given[$p]}")","$p"; done
t=$(git -C "$W" write-tree); c=$(git -C "$W" commit-tree "$t" -p "$(git -C "$W" rev-parse s16)" -F "$msg")
unset GIT_INDEX_FILE
git -C "$W" update-ref "refs/tmp/s16-s1-$ref" "$c"; echo "$c"; git -C "$W" diff --stat "$c^" "$c" | tail -45

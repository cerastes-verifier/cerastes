#!/usr/bin/env bash
# compose.sh <out-ref> <message> <ref>... [-- <worktree path>...]
# The orchestrator's composition of a joined tree from snapshot refs (plan section 8: "composed from Part W's
# snapshots only, never from the worktree"; the record is the orchestrator's own file and is taken from the
# worktree by name after `--`).  Base: 8ae0d0f2.  Each ref contributes exactly the paths it changes against the
# base; a path changed by two refs is refused (disjoint ownership).  A temporary index; no branch moves.
set -euo pipefail
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f
base=8ae0d0f275
out="$1"; msg="$2"; shift 2
refs=(); wt=()
while (($#)); do
  if [[ "$1" == -- ]]; then shift; wt=("$@"); break; fi
  refs+=("$1"); shift
done
export GIT_INDEX_FILE="$(mktemp -d)/index"
git read-tree "$base"
seen="$(dirname "$GIT_INDEX_FILE")/owners"; : > "$seen"
for r in "${refs[@]}"; do
  while IFS=$'\t' read -r status path; do
    prev="$(awk -F'\t' -v p="$path" '$2 == p {print $1}' "$seen")"
    if [[ -n "$prev" ]]; then
      echo "compose: $path changed by both $prev and $r" >&2; exit 2
    fi
    printf '%s\t%s\n' "$r" "$path" >> "$seen"
    case "$status" in
      D) git update-index --force-remove -- "$path" ;;
      *) mode_blob="$(git ls-tree "$r" -- "$path" | awk '{print $1" "$3}')"
         git update-index --add --cacheinfo "${mode_blob%% *},${mode_blob##* },$path" ;;
    esac
  done < <(git diff --no-renames --name-status "$base" "$r")
done
for path in ${wt[@]+"${wt[@]}"}; do
  prev="$(awk -F'\t' -v p="$path" '$2 == p {print $1}' "$seen")"
  if [[ -n "$prev" ]]; then
    echo "compose: $path is in $prev and taken from the worktree too" >&2; exit 2
  fi
  blob="$(git hash-object -w -- "$path")"
  git update-index --add --cacheinfo "100644,$blob,$path"
done
tree="$(git write-tree)"
commit="$(git commit-tree "$tree" -p "$base" -m "$msg")"
git update-ref "refs/tmp/$out" "$commit"
echo "refs/tmp/$out = $commit (tree $tree)"
git diff --stat "$base" "$commit" | tail -1

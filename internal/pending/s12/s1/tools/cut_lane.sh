#!/usr/bin/env bash
# cut_lane.sh <ref> <message file> <path=file | pathspec ...> : (orchestrator) commit object on s12's HEAD: every changed, new and
# deleted path of the session worktree W (but third_party) under each pathspec, and each path=file (the content of <file> as
# <path>, which wins).  Prints the commit; ref refs/tmp/s12-s1-<ref>.  Nothing moves s12.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s12
S=$W/build/s12/s1
ref=${1:?ref}
msg=${2:?message file}
shift 2
[[ $# -gt 0 ]] || { echo "cut_lane.sh: name what to commit" >&2; exit 2; }
declare -A given
specs=()
for a in "$@"; do
    if [[ $a == *=* ]]; then
        given["${a%%=*}"]="${a#*=}"
    else
        specs+=("$a")
    fi
done
export GIT_INDEX_FILE=$S/idx-cut-$ref
rm -f "$GIT_INDEX_FILE"
git -C "$W" read-tree s12
if [[ ${#specs[@]} -gt 0 ]]; then
    git -C "$W" ls-files -z --modified --deleted --others --exclude-standard -- "${specs[@]}" ':!third_party' | sort -zu \
        | git -C "$W" update-index -z --add --remove --stdin
fi
for p in "${!given[@]}"; do
    m=100644
    [[ -x "${given[$p]}" ]] && m=100755
    git -C "$W" update-index --add --cacheinfo "$m,$(git -C "$W" hash-object -w -- "${given[$p]}"),$p"
done
t=$(git -C "$W" write-tree)
c=$(git -C "$W" commit-tree "$t" -p "$(git -C "$W" rev-parse s12)" -F "$msg")
unset GIT_INDEX_FILE
git -C "$W" update-ref "refs/tmp/s12-s1-$ref" "$c"
echo "$c"
git -C "$W" diff --stat "$c^" "$c" | tail -45

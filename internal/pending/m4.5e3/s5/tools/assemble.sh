#!/usr/bin/env bash
# assemble.sh [--dry [<revision>]]: the three parts, lint-owner2's and mutator-tests3's files, all as they stand in A (S/a1-wt), onto W's HEAD.
# A commit object is cut from A over A's HEAD (ref refs/tmp/e3-asm) and merged three ways with HEAD (merge-tree); the difference goes into W's working
# tree only (git apply; new files with `git add -N`; no commit, nothing staged).  A conflict leaves its markers in the file and is listed.
# --dry: only the merge against <revision> (default HEAD), W untouched.
set -euo pipefail
export TMPDIR=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s5/tmp
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3
S=$W/build/m4.5e3/s5
A=$S/a1-wt
dry=0
onto=HEAD
if [[ ${1:-} == --dry ]]; then dry=1; onto=${2:-HEAD}; fi
paths=(src tests scripts doc internal/encoding.md)
G=$(git -C "$W" rev-parse --absolute-git-dir)
base=$(git -C "$A" rev-parse HEAD)
# the commit of A's working tree: a temporary index, only our paths over A's HEAD
export GIT_INDEX_FILE="$S/idx-asm"
rm -f "$GIT_INDEX_FILE"
git --git-dir="$G" --work-tree="$A" read-tree "$base"
(cd "$A" && git --git-dir="$G" --work-tree="$A" add -A -- "${paths[@]}")
tree=$(git --git-dir="$G" write-tree)
unset GIT_INDEX_FILE
C=$(echo "M4.5e3 session 5: A as assembled (not to be landed)" | git -C "$W" commit-tree "$tree" -p "$base")
git -C "$W" update-ref refs/tmp/e3-asm "$C"
echo "assemble: A's commit $C over $base: $(git -C "$W" diff --name-only "$base" "$C" | wc -l) files"
rc=0
out=$(git -C "$W" merge-tree --write-tree --name-only --no-messages "$onto" "$C") || rc=$?
merged=$(head -n 1 <<< "$out")
conflicts=$(tail -n +2 <<< "$out")
[[ $rc -le 1 ]] || { echo "assemble: merge-tree failed ($rc)"; exit 1; }
if [[ -n "$conflicts" ]]; then
    echo "assemble: CONFLICTS in:"; sed 's/^/  /' <<< "$conflicts"
else
    echo "assemble: no conflict"
fi
if [[ $dry == 1 ]]; then
    echo "assemble: dry run onto $onto: merged tree $merged; W untouched"
    exit "$rc"
fi
dirty=$(git -C "$W" status --porcelain | grep -Ev '^\?\? (\.codex/|AGENTS\.md)$' || true)
[[ -z "$dirty" ]] || { echo "assemble: W is not clean, nothing applied:"; echo "$dirty"; exit 1; }
git -C "$W" diff --binary --no-renames HEAD "$merged" | git -C "$W" apply --whitespace=nowarn
git -C "$W" diff --name-only --no-renames --diff-filter=A HEAD "$merged" | while IFS= read -r f; do git -C "$W" add -N -- "$f"; done
git -C "$W" diff --stat HEAD | tail -n 3
exit "$rc"

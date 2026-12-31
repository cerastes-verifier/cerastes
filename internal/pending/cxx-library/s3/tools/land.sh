#!/usr/bin/env bash
# land.sh <commit> <patch or ->: the branch moves to <commit> (a child of HEAD); the patch is applied to W's files too, W's other changes stay.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library
c=$1
[ "$(git -C "$W" rev-parse "$c^")" = "$(git -C "$W" rev-parse HEAD)" ]
[ "$(git -C "$W" symbolic-ref HEAD)" = refs/heads/cxx-library ]
if [ "$2" != - ]; then git -C "$W" apply --check --whitespace=nowarn "$2"; git -C "$W" apply --whitespace=nowarn "$2"; fi
git -C "$W" update-ref -m "land $c" refs/heads/cxx-library "$c" "$(git -C "$W" rev-parse HEAD)"
git -C "$W" read-tree "$c"
git -C "$W" update-index -q --refresh || true
git -C "$W" log --oneline -1
git -C "$W" status --short | grep -v '^??' || true

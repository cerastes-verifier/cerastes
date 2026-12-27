#!/usr/bin/env bash
# sidecut.sh <name> <parent rev> <message file> <patch file or -> <install dir or ->: a commit object on <parent>: the patch, then the files of an install directory
# (tests/..., DELETE.txt), made in a scratch checkout; ref refs/tmp/s18-s1-<name>.  W's working tree is never touched.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18; S=$W/build/s18/s1; N=$1; P=$2; M=$3; D=$4; I=$5
C=$S/cut-$N; [ -e "$C" ] && git -C "$W" worktree remove --force "$C"
git -C "$W" worktree add -q --detach "$C" "$P" >/dev/null 2>&1
[ "$D" = - ] || for d in $D; do git -C "$C" apply --3way --index "$d"; done
if [ "$I" != - ]; then
  cp -r "$I/tests/." "$C/tests/"; [ ! -d "$I/doc" ] || cp -r "$I/doc/." "$C/doc/"
  while read -r f; do [ -z "$f" ] || rm "$C/$f"; done < "$I/DELETE.txt"
fi
if [ -n "${HOOK:-}" ]; then (cd "$C" && PGROOT="$C" bash -euo pipefail -c "$HOOK"); fi
git -C "$C" add -A -- tests src scripts internal doc include
c=$(git -C "$C" commit-tree "$(git -C "$C" write-tree)" -p "$(git -C "$W" rev-parse "$P")" -F "$M")
git -C "$W" update-ref "refs/tmp/s18-s1-$N" "$c"
git -C "$W" worktree remove --force "$C"
echo "$c"; git -C "$W" diff --stat "$P" "$c" | tail -1

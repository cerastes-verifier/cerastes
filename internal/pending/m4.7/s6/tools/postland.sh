#!/usr/bin/env bash
# postland.sh <old rev> <new rev>: brings W's working tree from <old> to <new> without touching an agent's edits: an unedited file is checked out, an edited one gets a three-way merge
set -uo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s6; O=$1; N=$2; T=$S/sync/pl; rm -rf $T; mkdir -p $T
git -C "$W" ls-files -t -- src | true
git -C "$W" diff --name-status --no-renames "$O" "$N" | while IFS=$'\t' read -r st f; do
  if [ "$st" = D ]; then if [ -e "$W/$f" ]; then if git -C "$W" show "$O:$f" | cmp -s - "$W/$f"; then rm "$W/$f"; else echo "KEPT (edited, deleted by the commit): $f"; fi; fi; continue; fi
  if [ "$st" = A ] && [ ! -e "$W/$f" ]; then mkdir -p "$(dirname "$W/$f")"; git -C "$W" show "$N:$f" > "$W/$f"; m=$(git -C "$W" ls-tree "$N" -- "$f" | cut -c1-6); [ "$m" = 100755 ] && chmod +x "$W/$f"; continue; fi
  if git -C "$W" show "$O:$f" 2>/dev/null | cmp -s - "$W/$f"; then git -C "$W" show "$N:$f" > "$W/$f"; continue; fi
  if git -C "$W" show "$N:$f" | cmp -s - "$W/$f"; then continue; fi
  if [ "$st" = A ]; then echo "DIFFERS from the commit's new file (kept W's): $f"; continue; fi
  git -C "$W" show "$O:$f" > $T/old; git -C "$W" show "$N:$f" > $T/new; cp "$W/$f" $T/ours
  if git merge-file -p $T/ours $T/old $T/new > $T/m; then cat $T/m > "$W/$f"; echo "merged: $f"; else echo "CONFLICT, W's kept: $f"; fi
done
for f in "$W"/src/viper/selftest_cases9[1-9].inc; do [ -e "$f" ] && ! git -C "$W" cat-file -e "HEAD:${f#$W/}" 2>/dev/null && git -C "$W" add -N "${f#$W/}"; done
git -C "$W" status --short | head -40

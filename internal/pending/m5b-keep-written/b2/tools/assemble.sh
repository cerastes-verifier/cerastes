#!/usr/bin/env bash
# assemble.sh <c7|literals|commit3> [tree]: put one commit together in W (or in another checkout of the branch): the code diff, the test sets by COMMITS.md, the script diffs, the page step.  Stages nothing.
set -euo pipefail
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b2; W=${2:-/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written}; D=$S/drafts
copy() { # <set>: every file of the set except its script diff and notes; an existing file that changes is named
    ( cd "$D/$1" && find . -type f \( -path './tests/*' -o -path './scripts/testdata/*' \) -printf '%P\n' ) | sort | while read -r f; do
        if [ -e "$W/$f" ]; then cmp -s "$D/$1/$f" "$W/$f" || echo "REPLACES an existing file: $f"; fi
        mkdir -p "$(dirname "$W/$f")"; cp "$D/$1/$f" "$W/$f"; done; }
moves() { grep -- ' -> ' "$D/back/MOVES.txt" | sed 's/  *-> */ /' | while read -r a b; do git -C "$W" mv "$a" "$b"; echo "moved $a"; done; }
patch_script() { patch -d "$W" -p1 --no-backup-if-mismatch < "$1"; }
git -C "$W" apply "$D/final/$1.diff"; echo "code: $1.diff"
case $1 in
    c7) copy c7 ;;
    literals) copy 2029; copy 2034; patch_script "$D/2029/selftest.diff" ;;
    commit3) moves; copy commit3; copy c5; copy back; patch_script "$D/c5/selftest.diff"; patch_script "$D/back/selftest.diff" ;;
    *) exit 2 ;;
esac
for p in $(case $1 in c7) echo c7 ;; literals) echo 2029 2034 ;; commit3) echo commit3 ;; esac); do ( cd "$W" && python3 "$D/pages.py" "$p" ) && echo "page: $p"; done
git -C "$W" status --short | awk '{print $1}' | sort | uniq -c

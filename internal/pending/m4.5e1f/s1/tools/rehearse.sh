#!/usr/bin/env bash
# rehearse.sh <out dir>: the merge of W's WORKING TREE (Commit 1 plus the uncommitted Commit 2) with main's 1d95a36f9e,
# file by file with git merge-file (writes only under <out dir>; nothing in git). Lists files changed on both sides, with
# their conflict counts; the merged texts are under <out>/merged/.
set -euo pipefail
M=/home/matt/Documents/cerastes/cerastes
W=$M/.claude/worktrees/m4.5e1f
THEIRS=1d95a36f9e
BASE=$(git -C "$M" merge-base 625f0fa821 "$THEIRS")
O=$1
rm -rf "$O"; mkdir -p "$O/merged" "$O/base" "$O/theirs"
git -C "$M" diff --name-only "$BASE" "$THEIRS" | LC_ALL=C sort > "$O/theirs.list"
{ git -C "$W" diff --name-only "$BASE"; git -C "$W" ls-files --others --exclude-standard; } | LC_ALL=C sort -u > "$O/ours.list"
LC_ALL=C comm -12 "$O/ours.list" "$O/theirs.list" > "$O/both.list"
while IFS= read -r f; do
    k=${f//\//__}
    if git -C "$M" cat-file -e "$BASE:$f" 2>/dev/null; then git -C "$M" show "$BASE:$f" > "$O/base/$k"; else : > "$O/base/$k"; fi
    if ! git -C "$M" cat-file -e "$THEIRS:$f" 2>/dev/null; then echo "deleted-by-theirs $f"; continue; fi
    git -C "$M" show "$THEIRS:$f" > "$O/theirs/$k"
    if [ ! -f "$W/$f" ]; then echo "deleted-by-ours $f"; continue; fi
    rc=0
    git merge-file -p -L ours -L base -L theirs "$W/$f" "$O/base/$k" "$O/theirs/$k" > "$O/merged/$k" || rc=$?
    echo "conflicts=$rc $f"
done < "$O/both.list"

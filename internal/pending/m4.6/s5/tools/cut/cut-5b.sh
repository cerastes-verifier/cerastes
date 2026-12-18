#!/usr/bin/env bash
# Cut and land the fix commit on e51c70e7: one file, src/viper/selftest_cases68.inc, from the side worktree fix5-wt.
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W"
S=build/m4.6/s5
F=src/viper/selftest_cases68.inc
[[ "$(git rev-parse HEAD)" == "$(git rev-parse e51c70e7)" ]] || { echo "HEAD is not e51c70e7" >&2; exit 1; }
# the side worktree's file is exactly e51c70e7's plus fix5.patch
tmp=$(mktemp -d)
git show e51c70e7:$F > "$tmp/orig"
cp "$tmp/orig" "$tmp/fixed"
(cd "$tmp" && patch -s -p2 fixed < "$W/$S/fix5.patch")
cmp -s "$tmp/fixed" "$S/fix5-wt/$F" || { echo "fix5-wt's file is not e51c70e7 + fix5.patch" >&2; exit 1; }
B=$(git hash-object -w "$S/fix5-wt/$F")
export GIT_INDEX_FILE=$W/$S/cut5b.index
rm -f "$GIT_INDEX_FILE"
git read-tree e51c70e7
git update-index --cacheinfo 100644,"$B","$F"
changed="$(git diff --cached --name-only e51c70e7)"
[[ "$changed" == "$F" ]] || { echo "unexpected paths: $changed" >&2; exit 1; }
T=$(git write-tree)
C=$(git commit-tree "$T" -p e51c70e7 -F $S/msgs/commit-5b.txt)
unset GIT_INDEX_FILE
rm -f "$W/$S/cut5b.index"
git update-ref refs/heads/m4.6 "$C" e51c70e7
cp "$S/fix5-wt/$F" "$F"
git reset -q
git add -N src/viper/selftest_cases69.inc 2>/dev/null || true
git log --oneline -3
git diff --stat HEAD -- $F
echo "residue src:"; git diff --stat HEAD -- src | tail -3
rm -rf "$tmp"

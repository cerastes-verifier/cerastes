#!/usr/bin/env bash
# handback-check.sh <agent-id> <area>: the checks at an instance's hand-back (plan 3.2 step 2)
W=/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10
python3 $W/build/s10/s1/tools/mythos_check.py "$1"; echo "model check: exit $?"
echo "248c96e2beaeaff10dad21c0dbe6d1c7b15a871164415f581a06f28d76399f31  $W/build/s10/frozen/eval/SHA256SUMS" | shasum -a 256 -c -
(cd $W/build/s10/frozen/eval && shasum -a 256 -c --quiet SHA256SUMS); echo "frozen sums: exit $?"
echo "git status (tracked changes and untracked, outside internal/pending/s10):"; git -C $W status --porcelain | grep -v '^?? internal/pending/s10/' 
git -C $W diff --stat 16b59a7724 -- src tests scripts include doc third_party | tail -1
echo "area files:"; find $W/internal/pending/s10/eval/"$2" -type f | sed "s|$W/||" | head -60

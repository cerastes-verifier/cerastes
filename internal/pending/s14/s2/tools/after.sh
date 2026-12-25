#!/usr/bin/env bash
# waits for <first>'s baseline, then runs <second>'s: after.sh <first> <second> <commit> <jobs>
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2
until grep -q '^ALL' "$S/$1/steps.txt" 2>/dev/null; do sleep 10; done
exec "$S/tools/baseline.sh" "$2" "$3" "$4"

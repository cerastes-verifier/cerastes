#!/usr/bin/env bash
P=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s1/p93
$P/tools/v.sh "$1" | grep -E 'error|warning|exit|verified' | sed 's/^"[^"]*\/\([^/"]*\)"/\1/' | cut -c1-300

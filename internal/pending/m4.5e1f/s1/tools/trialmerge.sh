#!/usr/bin/env bash
# trialmerge.sh <commit> [<branch> ...]: a trial merge of <commit> against the tips of s15 and m5b (or the branches named), listing
# each conflict with its file and enclosing function; exit 0 none, 1 top level only, 2 inside a function body (a stop). See trialmerge.py.
exec python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/tools/trialmerge.py "$@"

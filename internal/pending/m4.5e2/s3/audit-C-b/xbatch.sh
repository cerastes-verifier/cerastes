#!/usr/bin/env bash
# audit C-b: run every x/<name>.c given (both modes), 2 parallel (the staged-test run takes 3... keep the total at 4 with care)
A=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/audit-C-b
P=${P:-2}
printf '%s\n' "$@" | xargs -P $P -I{} bash -c "$A/run.sh {}"

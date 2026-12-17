#!/usr/bin/env bash
# run.sh <bindir> <std> <file> [extra args]: cerastes verify with the silicon_timeout hook (no Silicon), from the worktree
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
cd "$W" || exit 99
. build/env.sh
bin="$1"; std="$2"; file="$3"; shift 3
exec "$bin/cerastes" verify "$file" --std="$std" --cerastes_verify_selftest=silicon_timeout "$@"

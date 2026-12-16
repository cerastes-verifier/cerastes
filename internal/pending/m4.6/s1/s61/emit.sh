#!/bin/bash
# usage: emit.sh file.c [out.vpr]  -- today's worktree build, no Silicon (the self-test hook), Viper kept
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
. $W/build/env.sh
f=$1; out=${2:-${1%.c}.vpr}
$W/build/cerastes verify "$f" --std=c23 --keep-vpr="$out" --cerastes_verify_selftest=silicon_timeout 2>&1 | tail -5

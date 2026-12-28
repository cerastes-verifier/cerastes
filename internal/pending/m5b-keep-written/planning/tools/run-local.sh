#!/usr/bin/env bash
# usage: run.sh <mode-option> <file>   (prints the IL display to stdout)
set -euo pipefail
S=/tmp/claude-1000/s/650281681349/scratchpad
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/env.sh
includes="$EDG_CLANG_INCL_SCRAPE"
[[ "$1" =~ ^--c([0-9]+)?$ ]] && includes="$EDG_CLANG_CINCL_SCRAPE"
args=()
IFS=: read -r -a dirs <<<"$includes"
for d in "${dirs[@]}"; do [[ -n "$d" ]] && args+=("--sys_include=$d"); done
args+=("--sys_include=$CERASTES_INCLUDE_DIR")
exec "$S/bin/cerastes-fe" --clang_version="$EDG_CLANG_VER_SCRAPE" "${args[@]}" "$1" --il_display "$2"

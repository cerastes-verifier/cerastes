#!/usr/bin/env bash
# fe.sh <mode option> [options] <file>: the FROZEN front end of S15 session 2's base (9e83b3fe0d), read-only, with the base's include paths.
BW=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/base-wt
FE=${A2_FE:-/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s2/frozen/base/cerastes-fe}
. "$BW/build/env.sh"
includes="$EDG_CLANG_INCL_SCRAPE"
for arg in "$@"; do [[ "$arg" =~ ^--c([0-9]+)?$ ]] && includes="$EDG_CLANG_CINCL_SCRAPE"; done
sys=(); IFS=: read -r -a dirs <<<"$includes"; for d in "${dirs[@]}"; do [[ -n "$d" ]] && sys+=("--sys_include=$d"); done
sys+=("--sys_include=${A2_INC:-$CERASTES_INCLUDE_DIR}")
exec "$FE" --clang_version="$EDG_CLANG_VER_SCRAPE" "${sys[@]}" "$@"

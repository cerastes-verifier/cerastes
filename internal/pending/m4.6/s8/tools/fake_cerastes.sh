#!/usr/bin/env bash
# stands in for $CERASTES_VERIFY: the real probe words, plus what macOS prints: -D_FORTIFY_SOURCE=0 after -D__CERASTES__=1
real="/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8/frozen/a/cerastes"
if [[ "$1" == --cerastes_print_edg_command ]]; then
  "$real" "$@" | awk '{print} /^-D__CERASTES__=/{print "-D_FORTIFY_SOURCE=0"}'
else
  exec "$real" "$@"
fi

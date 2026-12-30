#!/usr/bin/env bash
# tm_native.sh files...: native compile check of test drafts (native-ok)
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19
for f in "$@"; do
  grep -q '^// expect: native-ok' "$f" || continue
  for m in c23 c++20; do
    if [ $m = c23 ]; then x=c; else x=c++; fi
    for cc in gcc clang; do
      command -v $cc >/dev/null || continue
      $cc -x $x -std=$m -Wall -Wextra -Werror -fsyntax-only -I$W/include "$f" || echo "FAIL $cc $m $f"
    done
  done
done

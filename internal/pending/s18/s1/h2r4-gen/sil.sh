#!/usr/bin/env bash
# sil.sh files...: Silicon, one at a time, on h2c
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1
for f in "$@"; do m=c23; case $f in *.cpp) m=c++20;; esac
echo "== ${f#$S/auditor-h2r4/p8/}"; "$S/tools/memrun" timeout 300 "$S/frozen/${B:-h2g}/cerastes" verify "$f" --std=$m 2>&1 </dev/null | grep -v '^$' | cut -c1-300 | head -4; echo "exit ${PIPESTATUS[0]}"; done

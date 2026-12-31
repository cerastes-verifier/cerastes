#!/bin/bash
f=$1; shift
P=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s4/counsel-2/p
n=$P/../bin.$$; out=$("$@" -std=c++20 -I/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/include $P/$f -o $n 2>&1); rc=$?
r=-; if [ $rc = 0 ]; then $n; r=$?; fi
echo "$f | $* | compile=$rc run=$r | $(echo "$out" | grep -m1 -E 'error' | sed 's/.*error: //' | cut -c1-160)"

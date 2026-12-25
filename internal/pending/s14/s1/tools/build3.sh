#!/usr/bin/env bash
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s1
flock "$W/build/s14/build.lock" nice -n 5 cmake --build "$W/build/cmake" -j 14 > "$S/w-build3.log" 2>&1; echo "rc=$?" > "$S/w-build3.rc"

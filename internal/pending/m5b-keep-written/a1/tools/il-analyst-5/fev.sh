#!/usr/bin/env bash
# fev.sh <probe.cpp> [fe]: the final tip's front end on test-mutator-A's static_assert probe; prints "name exit assertfail errors"
n=$(basename "$1" .cpp)
DISPLAY_OPT=--cerastes_walk FE=${2:-/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/s4/out/cerastes-fe} nice -n 10 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/fe.sh --c++20 "$1" >/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/fev/$n.out 2>&1; st=$?
echo "$n exit=$st assertfail=$(grep -c 'static assertion failed' /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/fev/$n.out) errors=$(grep -cE '(: |^)error' /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/fev/$n.out)"
rm -f /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/fev/$n.out

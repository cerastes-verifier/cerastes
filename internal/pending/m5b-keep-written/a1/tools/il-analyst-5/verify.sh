#!/usr/bin/env bash
# verify.sh <name> <file>: the final tip's cerastes (java=/bin/false: no prover can start) with test-mutator-A's hook
n=${1//\//_}
( cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/tmp/cwd && timeout 300 nice -n 10 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/s4/out/cerastes verify "$2" --std=c++20 --cerastes_verify_selftest=silicon_timeout > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/verify/$n.txt 2>&1; echo "exit=$?" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/verify/$n.txt )

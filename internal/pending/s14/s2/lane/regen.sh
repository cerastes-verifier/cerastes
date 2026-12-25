#!/usr/bin/env bash
# regen.sh <cerastes>: regenerate the Viper of the lane's tests through the no-Silicon hook, into lane/vpr
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; D=$W/build/s14/s2/test-mutator-b/lane
cd "$W"
. build/env.sh
rm -rf "$D/vpr"
nice -n 10 python3 scripts/regen_vpr.py --out "$D/vpr" -j 6 --cerastes "$1" --only $(cat "$D/list.txt")

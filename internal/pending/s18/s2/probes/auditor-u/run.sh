#!/usr/bin/env bash
# run.sh <w0|u1> <file> <std> [hook]
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2
P=/tmp/claude-1000/s/969051992920/scratchpad/au
set -a; . $S/frozen/w0/env.sh; set +a
b=$1; f=$2; std=$3; n=$(basename $f)
if [ -n "$4" ]; then
  timeout 120 $S/frozen/$b/cerastes verify $f --std=$std --keep-vpr=$P/out/$n.$std.$b.vpr --cerastes_verify_selftest=silicon_timeout > $P/out/$n.$std.$b.hook 2>&1; echo "exit $?" >> $P/out/$n.$std.$b.hook
else
  t0=$(date +%s); TIMEFORMAT="cpu %U"; { time $S/tools/memrun timeout 300 $S/frozen/$b/cerastes verify $f --std=$std --timeout=280 > $P/out/$n.$std.$b.txt 2>&1; } 2> $P/out/$n.$std.$b.cpu; rc=$?; echo "secs $(( $(date +%s) - t0 ))" >> $P/out/$n.$std.$b.txt; echo "exit $rc" >> $P/out/$n.$std.$b.txt
fi

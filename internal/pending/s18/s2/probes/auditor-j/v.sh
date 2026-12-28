#!/bin/bash
# v.sh <file> [std]: hook verdict of the file on u2, join1 (and kwm)
f=$1; std=${2:-c23}; shift; [ $# -gt 0 ] && shift
for b in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/frozen/u2 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/frozen/join1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1/frozen/kwm-final; do
  o=$(timeout 60 $b/cerastes verify $f --std=$std --cerastes_verify_selftest=silicon_timeout "$@" 2>&1); c=$?
  echo "[$(basename $b)] $(basename $f) $std exit $c $(echo "$o" | grep -m2 'error' | sed 's/.*error[^:]*: //' | cut -c1-170 | tr '\n' '|')"
done

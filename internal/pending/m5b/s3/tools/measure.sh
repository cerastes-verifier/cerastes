#!/bin/bash
# usage: measure.sh <commit> : changes/GH in the 32-bit and the four variant configuration pairs, in turn;
# 48 jobs before 05:00 UTC, 24 after; starts no pair from 05:10 UTC on
set -u
ROOT=$HOME/cerastes-m5b/edg-suites
for v in 32 macos-like windows-like variants legacy; do
  now=$(date -u +%H%M)
  if [ "$((10#$now))" -ge 510 ] && [ "$((10#$now))" -lt 700 ]; then echo "STOP before $v at $now"; break; fi
  j=48; [ "$((10#$now))" -ge 500 ] && [ "$((10#$now))" -lt 2100 ] && j=24
  date -u
  echo "start M-$v jobs $j"
  "$ROOT/run2.sh" "M-$v" "$1" "$v" "$j" changes/GH
  head -1 "$ROOT/runs/M-$v/result.txt"
done
date -u

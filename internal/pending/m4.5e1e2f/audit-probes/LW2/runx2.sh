#!/usr/bin/env bash
# LW2 audit: emit + verify (real Silicon) each probe in both modes, then lint with the base (8ae0d0f2, build/audit-LW/base) and this snapshot's lint (j3 = lint42, scripts/).
# usage (lane audit container, /work/cerastes): bash build/audit-LW2/runx2.sh <dir> [files...]
export PYTHONDONTWRITEBYTECODE=1
d=$1; shift
mkdir -p $d/out
files=("$@"); [ ${#files[@]} -eq 0 ] && files=($d/*.c)
for f in "${files[@]}"; do
  n=$(basename $f .c)
  for m in c23 c++20; do
    o=$d/out/$n.$m
    timeout 600 build/cerastes verify $f --std=$m --keep-vpr=$o.vpr --timeout=500 > $o.log 2>&1; rc=$?
    nb=$(python3 build/audit-LW/base/scripts/lint_viper.py $o.vpr 2>&1 | tail -1)
    nn=$(python3 scripts/lint_viper.py $o.vpr 2>&1 | tail -1)
    echo "$n $m rc=$rc | base: $nb | lint42: $nn | $(grep -m1 -E 'error|verified|rejected|internal' $o.log | cut -c1-150)"
  done
done

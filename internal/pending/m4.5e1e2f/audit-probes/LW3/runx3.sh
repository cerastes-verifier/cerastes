#!/usr/bin/env bash
# LW3 audit: emit + verify (real Silicon) each probe in both modes, then lint with the base (8ae0d0f2, build/audit-LW/base), lint47 (scripts/) and weak1 (build/audit-LW3/weak1).
# usage (lane audit container, /work/cerastes): bash build/audit-LW3/runx3.sh <dir> [files...]   (runs the files in parallel, P at a time; default 8)
export PYTHONDONTWRITEBYTECODE=1
d=$1; shift
mkdir -p $d/out
files=("$@"); [ ${#files[@]} -eq 0 ] && files=($d/*.c)
one() {
  f=$1; m=$2; d=$3
  n=$(basename $f .c)
  o=$d/out/$n.$m
  timeout 600 build/cerastes verify $f --std=$m --keep-vpr=$o.vpr --timeout=500 > $o.log 2>&1; rc=$?
  nb=$(python3 build/audit-LW/base/scripts/lint_viper.py $o.vpr 2>&1 | tail -1)
  nn=$(python3 scripts/lint_viper.py $o.vpr 2>&1 | tail -1)
  nw=$(python3 build/audit-LW3/weak1/scripts/lint_viper.py $o.vpr 2>&1 | tail -1)
  echo "$n $m rc=$rc | base: $nb | lint47: $nn | weak1: $nw | $(grep -m1 -E 'error|verified|rejected|internal' $o.log | cut -c1-150)"
}
export -f one
for f in "${files[@]}"; do for m in c23 c++20; do echo "$f $m"; done; done | xargs -P ${P:-8} -n 2 bash -c 'one "$0" "$1" '"$d"

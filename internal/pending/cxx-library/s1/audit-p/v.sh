#!/usr/bin/env bash
# v.sh <file> [stdlib ...]   verify with the frozen driver through memrun; "-" = default row
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1
A=/tmp/claude-1000/s/036681104262/scratchpad/audit-p
f=$1; shift
[[ $# -eq 0 ]] && set -- libstdc++
for lib in "$@"; do
  opt=(); [[ $lib == - ]] || opt=(--stdlib=$lib)
  d=$A/run/$(basename $f).$lib; mkdir -p $d
  out=$(env -C $d $S/tools/memrun ${DRV:-$S/frozen/p-v1/cerastes} verify "${opt[@]}" ${VOPT:-} $A/src/$f 2>&1); rc=$?
  echo "== ${DRVNAME:-p-v1} $f [$lib] rc=$rc"; echo "$out" | sed "s,$A/src/,,g" | cut -c1-400 | head -${VLINES:-6}
done

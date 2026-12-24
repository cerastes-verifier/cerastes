#!/usr/bin/env bash
# q.sh <std> <bins> <file...>: like run.sh, but every run takes one of the TWO slots of this audit first (flock), so that batches may overlap
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; A=$S/audit-u; std=$1; bins=$2; shift 2; mkdir -p $A/slots
one() {
  S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; A=$S/audit-u; b=$1; std=$2; f=$3; n=$(basename "$f"); o=$A/out/$n.$std.$b
  case $b in base) . $S/base-wt/build/env.sh;; f1) . $S/f1-wt/build/env.sh;; v1) . $S/v1-wt/build/env.sh;; esac
  while :; do for k in 1 2; do exec 9>$A/slots/$k; if flock -n 9; then break 2; fi; done; sleep 0.5; done
  t0=$(date +%s)
  $S/tools/memrun env TMPDIR=$A/tmp timeout -k 10 ${T:-300} $S/frozen/$b/cerastes verify "$f" --std=$std > $o 2>&1 9>&-; rc=$?
  echo "exit $rc $(( $(date +%s) - t0 ))s" >> $o
}
export -f one
for b in $bins; do for f in "$@"; do echo "$b $std $f"; done; done | nice -n 10 xargs -P 2 -L 1 bash -c 'one "$@"' _

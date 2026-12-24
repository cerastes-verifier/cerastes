#!/usr/bin/env bash
# run.sh <std> <file...>: the binaries of $BINS (default "v1 base") on each file, 2 at a time
j=${J:-2}; std=$1; shift
one() {
  S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; A=$S/audit-u
  b=$1; std=$2; f=$3; n=$(basename "$f"); o=$A/out/$n.$std.$b
  case $b in base) . $S/base-wt/build/env.sh;; f1) . $S/f1-wt/build/env.sh;; v1) . $S/v1-wt/build/env.sh;; esac
  t0=$(date +%s)
  $S/tools/memrun env TMPDIR=$A/tmp timeout -k 10 ${T:-300} $S/frozen/$b/cerastes verify "$f" --std=$std > $o 2>&1; rc=$?
  echo "exit $rc $(( $(date +%s) - t0 ))s" >> $o
}
export -f one
for f in "$@"; do for b in ${BINS:-v1 base}; do echo "$b $std $f"; done; done | nice -n 10 xargs -P "$j" -L 1 bash -c 'one "$@"' _

#!/usr/bin/env bash
# run.sh <jobs> <std> <bin> <file...>
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; export S
j=$1; std=$2; b=$3; shift 3
one() { b=$1; std=$2; f=$3; n=$(basename "$f" .c); o=$S/audit-r1/out/$n.$std.$b
  . $S/f2-wt/build/env.sh
  t0=$(date +%s); $S/tools/memrun timeout -k 10 ${T:-280} $S/frozen/$b/cerastes verify "$f" --std=$std > $o 2>&1; rc=$?
  echo "exit $rc $(( $(date +%s) - t0 ))s" >> $o; }
export -f one
for f in "$@"; do echo "$b $std $f"; done | nice -n 10 xargs -P "$j" -L 1 bash -c 'one "$@"' _

#!/usr/bin/env bash
# run.sh <jobs> <std> <file...>: both binaries on each file; outputs in out/<name>.<std>.<bin>
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1
A=$S/audit-f
j=$1; std=$2; shift 2
one() {
  S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; A=$S/audit-f
  b=$1; std=$2; f=$3; n=$(basename "$f"); o=$A/out/$n.$std.$b
  if [ "$b" = base ]; then . $S/base-wt/build/env.sh; bin=$S/frozen/base/cerastes; else . $S/f1-wt/build/env.sh; bin=$S/frozen/f1/cerastes; fi
  t0=$(date +%s)
  $S/tools/memrun timeout -k 10 ${T:-300} $bin verify "$f" --std=$std > $o 2>&1; rc=$?
  echo "exit $rc $(( $(date +%s) - t0 ))s" >> $o
}
export -f one
for f in "$@"; do for b in ${BINS:-base f1}; do echo "$b $std $f"; done; done | nice -n 10 xargs -P "$j" -L 1 bash -c 'one "$@"' _
for f in "$@"; do n=$(basename "$f"); echo "=== $n ($std)"; for b in ${BINS:-base f1}; do echo "  [$b] $(tail -1 $A/out/$n.$std.$b)"; grep -E "error|verified|internal|note:" $A/out/$n.$std.$b | sed "s#$A/p/##g; s/^/      /" | cut -c1-330; done; done

#!/usr/bin/env bash
# hook.sh OUTDIR file...: the frozen f2 through the regeneration hook, 4 at a time (no verifier run)
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; export S=$W/build/s14/s2
. $W/build/env.sh
export OUT=$1; shift; mkdir -p $OUT
one() { n=$(basename $1); n=${n%.*}; nice -n 10 $S/tools/memrun timeout -k 5 120 $S/frozen/f2/cerastes verify "$1" --keep-vpr=$OUT/$n.vpr --cerastes_verify_selftest=silicon_timeout > $OUT/$n.out 2>&1; rc=$?
  if [ $rc = 3 ] && grep -q "Silicon did not finish within 0 seconds" $OUT/$n.out && [ $(grep -c . $OUT/$n.out) = 1 ]; then echo "$n ACCEPTED"; else echo "$n rc=$rc $(grep -E 'error|internal' $OUT/$n.out | cut -c1-300 | head -2 | tr '\n' '|')"; fi; }
export -f one
printf '%s\n' "$@" | xargs -P 4 -I{} bash -c 'one {}'

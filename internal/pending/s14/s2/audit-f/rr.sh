#!/usr/bin/env bash
# rr.sh file...: the frozen f1 reader and lowering on each file through the regeneration hook (Silicon is started with a timeout of zero and killed: no verifier run); one line each:
#   ACCEPTED (lowered; Viper kept), REFUSED <tag> <text>, or INTERNAL/OTHER with the output
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s2
. $W/build/env.sh
for f in "$@"; do
  n=$(basename $f); n=${n%.*}
  nice -n 10 $S/tools/memrun timeout -k 5 120 $S/frozen/f1/cerastes verify "$f" --keep-vpr=$S/audit-f/rout/$n.vpr --cerastes_verify_selftest=silicon_timeout > $S/audit-f/rout/$n.out 2>&1
  rc=$?
  if [ $rc = 3 ] && grep -q "Silicon did not finish within 0 seconds" $S/audit-f/rout/$n.out && [ $(grep -c . $S/audit-f/rout/$n.out) = 1 ]; then echo "$n ACCEPTED"
  elif [ $rc = 2 ]; then echo "$n REFUSED $(grep -o 'error #cerastes-[a-z_]*: .*' $S/audit-f/rout/$n.out | cut -c8-200 | head -2 | tr '\n' '|')"
  else echo "$n OTHER rc=$rc $(head -3 $S/audit-f/rout/$n.out | cut -c1-260 | tr '\n' '|')"; fi
done

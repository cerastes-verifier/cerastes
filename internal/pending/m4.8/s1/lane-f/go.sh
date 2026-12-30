#!/usr/bin/env bash
# go.sh: l1, j06t, w8_writes_only, c1-like cells on the measuring binary, today against --exhaleMode=2, 900 s limit, two runs beside each other, twice
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1; R=$S/lane-f/remeasure; P=$S/lane-f/progs/cost; export S R P
. $S/base-wt/build/env.sh
one() { k=$1; o=""; [ "$2" = eh2 ] && o="--exhaleMode=2"; t0=$(date +%s)
  CERASTES_MEASURE_SILICON=$o "$S/frozen/measure/cerastes" verify "$P/$3.c" --std="$4" --timeout=900 > "$R/$3.$4.$2.$k.out" 2> "$R/$3.$4.$2.$k.err"; echo "$3 $4 $2 run$k exit $? $(($(date +%s)-t0))s"; }
export -f one
for k in 1 2; do for f in l1 j06t w8_writes_only; do for s in today eh2; do echo "$k $s $f c23"; done; done; done | xargs -P 2 -n 4 bash -c 'one "$0" "$1" "$2" "$3"' > $R/table.txt 2>&1

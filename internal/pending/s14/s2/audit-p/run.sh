#!/usr/bin/env bash
# run.sh OUTDIR MODES file...: the frozen f2, 2 verifier runs at a time, each through memrun
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; export S=$W/build/s14/s2
. $W/build/env.sh
export OUT=$1 M=$2; shift 2; mkdir -p $OUT
one() { f=${1%%@*}; m=${1##*@}; n=$(basename $f .c)@$m; s=$SECONDS; nice -n 10 $S/tools/memrun timeout -k 5 420 $S/frozen/f2/cerastes verify "$f" --std=$m --timeout=400 > $OUT/$n.out 2>&1; rc=$?; echo "rc=$rc $((SECONDS-s))s" >> $OUT/$n.out; echo "== $n rc=$rc $((SECONDS-s))s"; }
export -f one
for f in "$@"; do for m in ${M//,/ }; do echo "$f@$m"; done; done | xargs -P 2 -I{} bash -c 'one {}'

#!/usr/bin/env bash
# one.sh <file.c|cpp> : one verifier run of the frozen k1 binary through memrun; the outcome goes to out/<name>.log, the Viper to out/<name>.vpr
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/k1-wt/build/env.sh
f=$1; n=$(basename "$f"); o=$S/audit-k/out
std=""; case "$f" in *.cpp) std="--std=c++20";; esac
t0=$(date +%s)
$S/tools/memrun timeout -k 5 ${TMO:-300} ${BIN:-$S/frozen/k1/cerastes} verify "$f" $std --keep-vpr=$o/$n.vpr > $o/$n.log 2>&1
rc=$?
echo "rc=$rc seconds=$(( $(date +%s) - t0 ))" >> $o/$n.log
echo "== $n rc=$rc $(( $(date +%s) - t0 ))s: $(grep -v '^rc=' $o/$n.log | cut -c1-260 | head -6 | tr '\n' '|')"

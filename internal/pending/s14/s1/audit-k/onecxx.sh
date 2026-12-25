#!/usr/bin/env bash
# onecxx.sh <file.c>: the same as one.sh with --std=c++20
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/k1-wt/build/env.sh
f=$1; n=$(basename "$f"); o=$S/audit-k/out
t0=$(date +%s)
$S/tools/memrun timeout -k 5 ${TMO:-300} $S/frozen/k1/cerastes verify "$f" --std=c++20 --keep-vpr=$o/$n.vpr > $o/$n.log 2>&1
rc=$?
echo "== $n (c++20) rc=$rc $(( $(date +%s) - t0 ))s: $(cut -c1-230 $o/$n.log | head -4 | sed -E 's,/home/[^ ]*/audit-k/,,' | tr '\n' '|')"

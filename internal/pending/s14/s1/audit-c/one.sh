#!/usr/bin/env bash
# one.sh <file> [tag]: BIN picks the binary
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/c1-wt/build/env.sh
f=$1; n=$(basename "$f")${2:+.$2}; o=$S/audit-c/out
std=""; case "$f" in *.cpp) std="--std=c++20";; esac
t0=$(date +%s)
$S/tools/memrun timeout -k 5 ${TMO:-300} ${BIN:-$S/frozen/c1/cerastes} verify "$f" $std --keep-vpr=$o/$n.vpr > $o/$n.log 2>&1
rc=$?
echo "== $n rc=$rc $(( $(date +%s) - t0 ))s"; grep -v "^note\|: note:" $o/$n.log | grep -i "error\|verified\|internal\|unsupported\|warning" | sed "s|$S/audit-c/p/||" | cut -c1-330 | head -8

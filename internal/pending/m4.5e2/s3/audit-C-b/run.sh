#!/usr/bin/env bash
# audit C-b runner: run.sh <file> [mode ...]; default modes: both for .c; output out/<base>.<mode>.txt; kept Viper vpr/<base>.<mode>.vpr
L=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local
A=$L/build/audit-C-b
export TMPDIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/tmp
. "$L/build/env.sh" 2>/dev/null
f=$1; shift
modes="$*"
[ -n "$modes" ] || modes="c23 c++20"
b=$(basename "$f")
for m in $modes; do
  o="$A/out/$b.$m.txt"
  t0=$(date +%s)
  ( cd "$A" && timeout 600 "$L/build/cerastes" verify "$f" --std=$m --keep-vpr="$A/vpr/$b.$m.vpr" > "$o" 2>&1; echo "rc=$?" >> "$o" )
  rc=$(tail -1 "$o")
  echo "$b $m $rc time=$(( $(date +%s) - t0 ))s" >> "$A/results.txt"
done

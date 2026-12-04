#!/usr/bin/env bash
# audit C-f item 2, the long probes of round C-e (b, n, p): runV.sh <file>: e2-j45 only, both modes, --timeout=2: a rejection or an internal error of the lowering prints as in a full run;
# an accepted program's Viper is kept (V/vpr) and compared with round C-e's kept Viper of e2-j44 (identical Viper = the same verdict as C-e's full run)
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3
A=$W/build/m4.5e2/audit-C-f
export TMPDIR=$W/build/m4.5e2/tmp
. "$W/build/env.sh" 2>/dev/null
f=$1
b=$(basename "$f")
for m in c23 c++20; do
  o="$A/V/out/$b.$m.txt"
  ( cd "$A" && timeout 120 "$W/build/cerastes" verify "$f" --std=$m --timeout=2 --keep-vpr=$A/V/vpr/$b.$m.vpr > "$o" 2>&1; echo "rc=$?" >> "$o" )
  echo "V $b $m $(tail -1 "$o")" >> "$A/V/results.txt"
done

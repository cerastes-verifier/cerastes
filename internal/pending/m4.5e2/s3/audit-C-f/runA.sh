#!/usr/bin/env bash
# audit C-f phase A (classification): runA.sh <file> : the file on BOTH binaries in BOTH modes with --timeout=2: a rejection (exit 2) prints its errors; an accepted program is cut off by the
# timeout (exit 3, "Silicon did not finish") or finishes, and its Viper is kept either way.  Outputs A/out, A/base-out (last line rc=N), Viper A/vpr, A/base-vpr; one line per run in A/results.txt
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3
A=$W/build/m4.5e2/audit-C-f
export TMPDIR=$W/build/m4.5e2/tmp
. "$W/build/env.sh" 2>/dev/null
f=$1
b=$(basename "$f")
modes="c23 c++20"
case "$b" in *.cpp) modes="c++20";; esac
for m in $modes; do
  for which in now base; do
    if [ $which = now ]; then BINX=$W/build/cerastes; od=out; vd=vpr; else BINX=/home/mborland/Documents/cerastes/cerastes/build/cerastes; od=base-out; vd=base-vpr; fi
    o="$A/A/$od/$b.$m.txt"
    ( cd "$A" && timeout 120 "$BINX" verify "$f" --std=$m --timeout=2 --keep-vpr=$A/A/$vd/$b.$m.vpr > "$o" 2>&1; echo "rc=$?" >> "$o" )
    echo "$od $b $m $(tail -1 "$o")" >> "$A/A/results.txt"
  done
done

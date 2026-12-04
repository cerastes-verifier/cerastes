#!/usr/bin/env bash
# audit C-f runner: run.sh <file> [mode ...]; default modes: both for .c, c++20 for .cpp; output out/<base>.<mode>.txt (stdout+stderr merged, last line rc=N);
# kept Viper vpr/<base>.<mode>.vpr; one line per run in results.txt.  BIN overrides the binary (the main checkout's pre-session binary -> OUTD=base-out, kept Viper base-vpr/)
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3
A=$W/build/m4.5e2/audit-C-f
export TMPDIR=$W/build/m4.5e2/tmp
. "$W/build/env.sh" 2>/dev/null
BINX=${BIN:-$W/build/cerastes}
OUTD=${OUTD:-out}
f=$1; shift
modes="$*"
[ -n "$modes" ] || modes="c23 c++20"
b=$(basename "$f")
case "$b" in *.cpp) modes="c++20";; esac
for m in $modes; do
  o="$A/$OUTD/$b.$m.txt"
  t0=$(date +%s)
  opts=$(grep -m1 '^// verify-options:' "$f" | sed 's#// verify-options: *##')
  if [ "$OUTD" = out ]; then keep="--keep-vpr=$A/vpr/$b.$m.vpr"; else keep="--keep-vpr=$A/base-vpr/$b.$m.vpr"; fi
  ( cd "$A" && timeout 900 "$BINX" verify "$f" --std=$m $opts $keep > "$o" 2>&1; echo "rc=$?" >> "$o" )
  rc=$(tail -1 "$o")
  echo "$OUTD $b $m $rc time=$(( $(date +%s) - t0 ))s" >> "$A/results.txt"
done

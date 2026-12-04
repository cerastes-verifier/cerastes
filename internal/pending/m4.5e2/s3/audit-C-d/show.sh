#!/usr/bin/env bash
# show.sh <base> ... : print the error/summary lines of each run's output
A=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-d
D=${OUTD:-out}
for b in "$@"; do for o in $A/$D/$b.*.txt; do [ -f "$o" ] || continue; echo "== $(basename $o): $(tail -1 $o)"; grep -E "error|warning|verified|internal|timeout|rejected" "$o" | cut -c1-${CUT:-330} | head -${N:-12}; done; done

#!/usr/bin/env bash
# drafts.sh <file>: one K draft in c23 on the frozen k1 binary; prints MATCH/DIFFER against its `expect:` lines (error and rejected lines by category or tag and line; `verified`)
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/k1-wt/build/env.sh
f=$1; n=$(basename "$f"); o=$S/audit-k/drafts; mkdir -p $o
t0=$(date +%s)
$S/tools/memrun timeout -k 5 ${TMO:-150} $S/frozen/k1/cerastes verify "$f" --keep-vpr=$o/$n.vpr > $o/$n.log 2>&1
rc=$?
want=$(grep '^// expect:' "$f" | grep -v native-ok | sed -e 's,^// expect: ,,' -e 's/  *$//' | sort | tr '\n' ';')
got=$( { grep -oE ':[0-9]+: error: [a-z-]+:' $o/$n.log | sed -E 's/^:([0-9]+): error: ([a-z-]+):/error \2 @ L\1/'; grep -oE 'line [0-9]+: error #cerastes-[a-z_]+' $o/$n.log | sed -E 's/line ([0-9]+): error #(cerastes-[a-z_]+)/rejected \2 @ L\1/'; grep -q ': verified' $o/$n.log && echo verified; } | sort | tr '\n' ';')
v=DIFFER; [ "$want" = "$got" ] && v=MATCH
echo "$v $n rc=$rc $(( $(date +%s) - t0 ))s want=[$want] got=[$got]"

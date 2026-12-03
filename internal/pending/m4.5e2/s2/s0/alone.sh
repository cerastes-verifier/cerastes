#!/bin/sh
# each file ALONE (nothing else of this session on the box), c23, lane build then frozen build; times in build/m4.5e2/s0/alone.tsv
out=build/m4.5e2/s0/alone.tsv; : > $out
for spec in "tests/long/memory/owning_field_loop_chain3.c 360" "tests/long/memory/negative/owning_field_loop_chain3_drop.c 540" "tests/long/memory/negative/owning_field_loop_chain_cell_write_false_alarm.c 360" "tests/long/memory/negative/owning_global_leaf_replace_member_false_alarm.c 1080" "tests/long/memory/negative/owning_global_leaf_replace_struct_false_alarm.c 1320"; do
  set -- $spec; f=$1; t=$2
  for b in build build/e2s2-frozen; do
    s=$(date +%s); u=$(uptime | sed 's/.*load average: //')
    $b/cerastes verify $f --std=c23 --timeout=$t > build/m4.5e2/s0/alone.last 2>&1; rc=$?
    e=$(date +%s)
    printf '%s\t%s\t%s s\trc=%s\tload %s\t%s\n' "$f" "$b" $((e - s)) $rc "$u" "$(date -u +%T)" >> $out
  done
done
echo done >> $out

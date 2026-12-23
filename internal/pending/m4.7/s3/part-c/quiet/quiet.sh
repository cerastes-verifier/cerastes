#!/bin/bash
# quiet.sh <deadline epoch>: each program once per round, two rounds, one at a time, only while no java runs and the one-minute load is below 4
P=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s3/part-c
out=$P/quiet/quiet.txt
: > $out
quiet() { [ "$(pgrep -c java)" = 0 ] && awk '{exit !($1 < 4)}' /proc/loadavg; }
for round in 1 2; do
  for spec in spike:tab16 spike:ctl_int16 spike:tab16_local spike:ctl_int16_local spike:copy spike:ctl_copy spike:pred spike:ctl_pred rec:list rec:ctl_list; do
    dir=${spec%:*}; n=${spec#*:}
    while ! quiet; do
      [ "$(date +%s)" -ge "$1" ] && { echo "$(date -u +%T) deadline: not quiet, stopped before $n round $round (load $(cut -d' ' -f1 /proc/loadavg), java $(pgrep -c java))" >> $out; exit 0; }
      sleep 15
    done
    before=$(cut -d' ' -f1 /proc/loadavg)
    cp $P/$dir/logs/$n.log $P/quiet/$n.loaded.log 2>/dev/null
    LIMIT=150 $P/$dir/tools/run.sh $n &
    pid=$!
    others=0
    while kill -0 $pid 2>/dev/null; do
      c=$(pgrep -c java); [ "$c" -gt 1 ] && others=$((c - 1))
      sleep 2
    done
    wait $pid
    cp $P/$dir/logs/$n.log $P/quiet/$n.r$round.log
    echo "$(date -u +%T) round $round $n: load before $before after $(cut -d' ' -f1 /proc/loadavg), others' java during: $others | $(grep -o 'Silicon [a-z ]*.*in [0-9.]*s' $P/quiet/$n.r$round.log | tail -1) | $(tail -1 $P/quiet/$n.r$round.log)" >> $out
  done
done
echo "$(date -u +%T) complete" >> $out

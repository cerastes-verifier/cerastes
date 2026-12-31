#!/usr/bin/env bash
# Self-test of watchdog.sh: a sleeping program named z3, and one named java with a silicon.jar argument, both orphaned
# in groups of their own (as a dead memrun or driver leaves them), and a java with a living parent that must stay.
T=$(cd "$(dirname "$0")" && pwd); S=$(dirname "$T")
z=$(bash -c "set -m; '$T/fake-bin/z3' >/dev/null 2>&1 & echo \$!")
j=$(bash -c "set -m; '$T/fake-bin/java' -jar '$T/fake-bin/silicon.jar' >/dev/null 2>&1 & echo \$!")
set -m
"$T/fake-bin/java" -jar "$T/fake-bin/silicon.jar" >/dev/null 2>&1 & keep=$!
sleep 1
ps -o pid=,ppid=,pgid=,comm= -p "$z,$j,$keep"
"$T/watchdog.sh" 15
alive() { ps -o pid= -p "$1" >/dev/null && echo alive || echo gone; }
echo "orphan z3 $z: $(alive "$z"); orphan java $j: $(alive "$j"); java with a parent $keep: $(alive "$keep")"
tail -9 "$S/watchdog.log" | cut -c1-200; tail -1 "$S/memory.log"
"$T/stopours.sh" "$keep" | cut -c1-120

#!/bin/sh
# usage: rungroup.sh <name> <list>   (in lane work)
n=$1; l=$2
rm -f build/m4.5e2/s0/$n.times
echo "start $(date -u +%T) $(uptime)" > build/m4.5e2/s0/$n.wall
TIMES_OUT=build/m4.5e2/s0/$n.times python3 build/m4.5e2/s0/timed_run_tests.py -j 6 --long -v $(cat $l) > build/m4.5e2/s0/$n.log 2>&1
echo "rc=$?" >> build/m4.5e2/s0/$n.log
echo "end $(date -u +%T) $(uptime)" >> build/m4.5e2/s0/$n.wall

#!/bin/sh
# usage: rerun_group.sh <list> <outprefix>   (in /work/cerastes of lane work; 6 parallel single-file harness runs, each -j 1)
list=$1; out=$2
mkdir -p $out.d; : > $out.times
echo "start $(date -u +%H:%M:%S) $(uptime)" > $out.wall
cat $list | xargs -P 6 -I{} sh -c 'f={}; opt=""; case $f in tests/long/*) opt=--long;; esac; s=$(date +%s); python3 scripts/run_tests.py -j 1 $opt -v $f > '$out'.d/$(echo $f | tr / _).log 2>&1; rc=$?; e=$(date +%s); echo "$rc $((e - s)) $f" >> '$out'.times'
echo "end $(date -u +%H:%M:%S) $(uptime)" >> $out.wall

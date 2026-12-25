#!/bin/bash
# runclasses.sh <test file> <class list> <log dir> <jobs>: one unittest process per class
file=$1; list=$2; out=$3; jobs=$4
mkdir -p $out
xargs -P $jobs -I{} sh -c 'nice -n 10 python3 "$0" "{}" > "$1/{}.log" 2>&1; echo "{} $?" >> "$1/rc.txt"' "$file" "$out" < $list

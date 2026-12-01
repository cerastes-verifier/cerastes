#!/usr/bin/env bash
# run1.sh <file> <mode>: verify one file in one mode; outputs beside the file (in build/audit-L3 only)
f="$1"; m="$2"
case "$f" in build/audit-L3/*) ;; *) echo "refusing $f: not under build/audit-L3"; exit 9;; esac
case "$m" in c23) std=c23;; c++20) std=c++20;; *) echo "bad mode $m"; exit 9;; esac
out="$f.$m.out"
s=$(date +%s)
timeout 600 build/cerastes verify "$f" --keep-vpr="$f.$m.vpr" --std=$std > "$out" 2>&1
rc=$?
e=$(date +%s)
echo "exit=$rc time=$((e-s))s" >> "$out"
echo "$f $m exit=$rc time=$((e-s))s"

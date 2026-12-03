#!/bin/sh
# audit B runner: one cerastes verify at a time; out/<file>.<mode>.txt, rc and seconds in out/summary.txt
cd /work/cerastes/build/audit-B || exit 2
for spec in "$@"; do
  f=${spec%%:*}; rest=${spec#*:}; m=${rest%%:*}; opts=${rest#*:}; [ "$opts" = "$rest" ] && opts=""
  s=$(date +%s)
  timeout 600 ../cerastes verify "$f" --std=$m $opts --keep-vpr=out/$f.$m.vpr > out/$f.$m.txt 2>&1
  rc=$?
  e=$(date +%s)
  echo "$f $m rc=$rc $((e - s))s" >> out/summary.txt
done

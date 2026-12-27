#!/usr/bin/env bash
# Sweep: every standard header (the extensionless top-level files of libstdc++ 16 and 15), one TU each, under libc++ and libstdc++ 16 and 15.
set -u
S=/tmp/claude-1000/s/094487129815/scratchpad
out=$S/s1/sweep; mkdir -p $out/src
( ls -p /usr/include/c++/16 | grep -v / | grep -v '\.' ; ls -p /usr/include/c++/15 | grep -v / | grep -v '\.' ) | sort -u > $out/headers.txt
: > $out/results.tsv
while read -r h; do
  printf '#include <%s>\n' "$h" > $out/src/$h.cpp
  for cfg in v1 s16 s15; do
    NOVLIBC=1 $S/s1/fe.sh $cfg $out/src/$h.cpp > $out/$cfg.$h.log 2>&1; rc=$?
    n=$(grep -c ': error #\|catastrophic error\|: error:' $out/$cfg.$h.log)
    w=$(grep -c ': warning #' $out/$cfg.$h.log)
    printf '%s\t%s\t%s\t%s\t%s\n' "$cfg" "$h" "$rc" "$n" "$w" >> $out/results.tsv
  done
done < $out/headers.txt
echo DONE >> $out/results.tsv

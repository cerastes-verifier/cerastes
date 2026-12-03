#!/bin/sh
# drive.sh <listfile>: each line "<file> <mode>" (mode c or cpp); run from /work/cerastes
# writes build/audit-X/out/<stem>.<mode>.{log,vpr,vpr.map}; prints one summary block per probe
cd /work/cerastes || exit 9
mkdir -p build/audit-X/out
while read -r f mode extra; do
  [ -z "$f" ] && continue
  stem=$(basename "$f"); stem=${stem%.*}
  o=build/audit-X/out/$stem.$mode
  std=""
  [ "$mode" = cpp ] && std="--std=c++20"
  [ "$mode" = c ] && std="--std=c23"
  timeout 600 build/cerastes verify "$f" $std $extra --keep-vpr=$o.vpr > $o.log 2>&1
  rc=$?
  echo "exit=$rc" >> $o.log
  echo "### $stem [$mode] exit=$rc"
  grep -v '^exit=' $o.log | cut -c1-400 | head -12
done < "$1"

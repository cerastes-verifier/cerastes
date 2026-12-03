#!/bin/bash
# run.sh <list-file>: each line "<file> <mode>"; runs cerastes verify, 4 at a time, writes out/<base>.<mode>.txt with rc
cd /work/cerastes
mkdir -p build/audit-A2/out
one() {
  f="$1"; m="$2"; b=$(basename "$f")
  o="build/audit-A2/out/$b.$m"
  s=$(date +%s)
  timeout 600 build/cerastes verify "$f" --std="$m" --keep-vpr="$o.vpr" > "$o.txt" 2>&1
  rc=$?
  e=$(date +%s)
  echo "rc=$rc time=$((e-s))s" >> "$o.txt"
  echo "$b.$m rc=$rc $((e-s))s"
}
export -f one
xargs -P 4 -L 1 bash -c 'one "$0" "$1"' < "$1"

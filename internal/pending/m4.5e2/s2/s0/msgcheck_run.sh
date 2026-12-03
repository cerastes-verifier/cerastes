#!/bin/sh
# usage (in lane work): msgcheck_run.sh <bin dir> <outdir> ; reads build/m4.5e2/s0/msgcheck.list (file std vopts)
bin=$1; out=$2; rm -rf $out; mkdir -p $out
export bin out
awk -F'\t' '{v=$3; if (v=="") v="-"; print $1, $2, v}' build/m4.5e2/s0/msgcheck.list | xargs -P 6 -L 1 sh -c 'f=$0; std=$1; vo=$2; [ "$vo" = - ] && vo=; n=$(echo "$f.$std" | tr "/" "_"); s=$(date +%s); $bin/cerastes verify $f --std=$std $vo > $out/$n.txt 2>&1; rc=$?; e=$(date +%s); echo "rc=$rc t=$((e - s))" >> $out/$n.txt'
echo done > $out/DONE

#!/usr/bin/env bash
# one display at a time (the dry run holds the other slots)
D=$(dirname "$(dirname "$(readlink -f "$0")")")
i=0
while IFS=$'\t' read -r path mode extra; do
  i=$((i+1))
  n=$(printf '%02d' $i)
  FE=$D/s3/out/cerastes-fe nice -n 10 python3 $D/full.py --$mode $path < /dev/null > $D/tmp/tw.il 2>/dev/null
  { echo "# $i $path"; PYTHONPATH=$D/tools python3 $D/tools/tw.py $D/tmp/tw.il; } > $D/tw/$n.txt 2>&1
  rm -f $D/tmp/tw.il
done < $D/wrong.list
echo done

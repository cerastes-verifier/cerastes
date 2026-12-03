#!/bin/sh
# in lane work; probes in build/m4.5e2/s0/probes/ ; each: frozen then new, c23 and c++20; sequential
out=build/m4.5e2/s0/probes-out; rm -rf $out; mkdir -p $out
for f in build/m4.5e2/s0/probes/*.c tests/memory/negative/range_struct_past_end_live.c; do
  b=$(basename $f .c)
  for std in c23 c++20; do
    for bin in build/e2s2-frozen build; do
      tag=$(basename $bin)
      $bin/cerastes verify $f --std=$std > $out/$b.$std.$tag.txt 2>&1; echo "rc=$?" >> $out/$b.$std.$tag.txt
    done
  done
done
echo done > $out/DONE

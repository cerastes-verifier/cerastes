#!/bin/sh
# audit B2 item 3 backstop: re-emit round B's kept programs (no Silicon) with this build and compare .vpr and .map with round B's (built at e2-jb1)
cd /work/cerastes/build/audit-B || exit 2
mkdir -p ../audit-B2/re
for v in out/*.vpr; do
  b=$(basename "$v" .vpr)
  m=${b##*.}
  f=${b%.*}
  [ -f "$f" ] || { echo "$b: no source $f, skipped"; continue; }
  timeout 120 ../cerastes verify "$f" --std=$m --keep-vpr=../audit-B2/re/$b.vpr --cerastes_verify_selftest=silicon_timeout > ../audit-B2/re/$b.txt 2>&1
  if cmp -s "$v" ../audit-B2/re/$b.vpr; then vs=same; else vs=DIFF; fi
  diff "$v.map" ../audit-B2/re/$b.vpr.map > ../audit-B2/re/$b.mapdiff
  echo "$b vpr=$vs map_lines_changed=$(grep -c '^<' ../audit-B2/re/$b.mapdiff)"
done

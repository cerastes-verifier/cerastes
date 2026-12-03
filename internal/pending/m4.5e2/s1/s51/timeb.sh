#!/usr/bin/env bash
cd /work/cerastes
for r in 1 2 3 4 5; do
  for prog in b1_loop b2_writes b3_walk; do
    for v in c cpp; do
      f=build/m4.5e2/fx_b/s51_${prog}_$v.vpr
      s=$(date +%s%N)
      python3 scripts/run_tests.py $f >/dev/null 2>&1
      e=$(date +%s%N)
      echo "$prog $v $(( (e - s) / 1000000 )) load=$(cut -d' ' -f1 /proc/loadavg)"
    done
  done
done

cd /work/cerastes/build/s6
for f in q*.c; do for m in c23 c++20; do echo "=== $f $m"; ../e2-frozen/cerastes verify $f --std=$m 2>&1 | head -30; done; done

cd /work/cerastes/build/s6c
for f in r1.c r2.c; do for m in c23 c++20; do echo "=== $f $m"; ../e2-frozen/cerastes verify $f --std=$m 2>&1 | grep -E "error|verified" | cut -c1-260; done; done

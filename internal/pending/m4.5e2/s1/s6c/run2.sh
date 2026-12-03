cd /work/cerastes/build/s6c
for m in c23 c++20; do echo "=== g1.c $m"; ../e2-frozen/cerastes verify g1.c --std=$m 2>&1 | grep -E "error|verified" | cut -c1-200; done

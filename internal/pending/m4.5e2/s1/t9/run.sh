cd /work/cerastes/build/e2-t9
for m in c23 c++20; do echo "== $m"; ../e2-frozen/cerastes verify o1.c --std=$m 2>&1 | grep -E "error|verified" | cut -c1-260; done

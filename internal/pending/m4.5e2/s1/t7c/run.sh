cd /work/cerastes/build/e2-t7c
for m in c23 c++20; do echo "== $m"; ../cerastes verify w1.c --std=$m 2>&1 | grep -E "error|warning" | cut -c1-200; done

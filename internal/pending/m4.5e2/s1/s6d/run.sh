cd /work/cerastes/build/s6d/t
for f in *.c *.cpp; do
  for m in c23 c++20; do
    case $f in *.cpp) [ $m = c23 ] && continue;; esac
    echo "=== $f $m"; ../../e2-frozen/cerastes verify $f --std=$m 2>&1 | grep -E "error|warning|verified|Error" | cut -c1-190
  done
done
cd /work/cerastes
python3 scripts/run_tests.py --check-headers build/s6d/t 2>&1 | tail -15

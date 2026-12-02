cd /work/cerastes
git rev-parse --short HEAD; echo status=[$(git status --short | wc -l)]
cd build/e1e2f-lw-shapes
for f in shape_a_global_array shape_b_formal_compare x3_global x4_global_zero; do
  for m in c23 c++20; do
    ../cerastes verify $f.c --std=$m --keep-vpr=out/$f.$m.vpr --cerastes_verify_selftest=silicon_timeout > out/$f.$m.log 2>&1
    echo "$f $m rc=$? $(tail -1 out/$f.$m.log | cut -c1-110)"
  done
done

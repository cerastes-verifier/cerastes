#!/bin/sh
# audit B2: the remaining sequential batch (items 1, 2, 3, then C++ for item 1, then the slow member probes with a longer timeout)
cd /work/cerastes/build/audit-B2 || exit 2
mkdir -p out/copy
./run.sh cm3_wrong.c:c23 cm3_ok.c:c23 cg3_wrong.c:c23 cg3_ok.c:c23 ml2__md_ok.c:c23 ml__hb_ok.c:c23
echo "== item 2" >> out/summary.txt
for f in copy/*.c; do ./run.sh "$f:c23" "$f:c++20"; done
echo "== item 2 lint" >> out/summary.txt
./lintcopy.sh > out/lintcopy.txt 2>&1
echo "== item 3" >> out/summary.txt
./reB.sh > out/reB.txt 2>&1
python3 mapcheck.py re > out/mapcheck.txt 2>&1
echo "== item 1 c++20" >> out/summary.txt
for f in cm_wrong cm_brk_wrong cm_null_wrong cm_null_ok cm3_wrong cm3_ok mg_a mg_a_ok mg_b mg_brk mg_fresh mg_fresh_int mg_d mg_d_ok mg_d2b gsl__gs_a_wrong gsl__gs_b_wrong gsl__gs_b_ok gsl__gs_fresh_b_wrong gsl__gs_brk_wrong gl2__gbrk_b_wrong gl2__gbrk_b_ok gl2__gb_last_wrong gl2__gb_ok gl2__gfresh_b_wrong gl2__gfresh_b_interior_wrong gl2__ga_wrong gl2__gb_wrong gl2__gb2_wrong gl2__gd_wrong gl2__gfresh_alias_wrong gl2__gfresh_name_wrong gl2__gfresh_name_interior_wrong ml__hb_wrong ml__hb2_wrong ml__hb_ok ol__ol_wrong cg3_wrong cg3_ok ml2__ma_wrong ml2__ma_ok ml2__md_wrong ml2__mb_wrong; do ./run.sh "$f.c:c++20"; done
./run.sh sl.c:c++20
echo "== slow member probes" >> out/summary.txt
./run.sh cp3_wrong.c:c23:--timeout=590 cp3_ok.c:c23:--timeout=590 cp_wrong.c:c23:--timeout=590
echo "== done" >> out/summary.txt

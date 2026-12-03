#!/bin/sh
# audit B2: the last batch (edg11's macro routes, the NULL store in a loop that names g, the member fresh-malloc variant)
cd /work/cerastes/build/audit-B2 || exit 2
echo "== batch7" >> out/summary.txt
for f in a2/c16_macro_source.c a2/c19_macro_subexpr.c a2/c22_macro_plain_pointer.c a2/c23_macro_subscript.c; do ./run.sh "$f:c23" "$f:c++20"; done
./run.sh mn_null_wrong.c:c23 mn_null_ok.c:c23 mn_null_wrong.c:c++20 mn_null_ok.c:c++20
./run.sh ml2__mfresh_b_wrong.c:c23:--timeout=590 ml2__mfresh_b_ok.c:c23:--timeout=590 ml2__mfresh_b_wrong.c:c++20:--timeout=590 cp3_wrong.c:c++20:--timeout=590
echo "== batch7 done" >> out/summary.txt

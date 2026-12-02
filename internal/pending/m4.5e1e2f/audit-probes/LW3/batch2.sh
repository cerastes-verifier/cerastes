#!/usr/bin/env bash
# LW3 audit: item 1 (a) re-verified and re-linted (copies of the LW/LW2 sources), (d) and (e) probes: emit + verify both modes, lint base / lint47 / weak1
export PYTHONDONTWRITEBYTECODE=1
D=build/audit-LW3
cd /work/cerastes
mkdir -p $D/a
cp build/audit-LW2/r3/r3_range_member_ptr.c build/audit-LW2/r3/r3c_reversed.c build/audit-LW2/r3/r3d_no_cross.c build/audit-LW2/s/x3_global.c build/audit-LW2/s/x4_global_zero.c build/audit-LW2/s/shape_a_global_array.c build/audit-LW2/s/shape_b_formal_compare.c $D/a/
s=$(date +%s)
P=10 bash $D/runx3.sh $D/d > $D/run_d.txt 2>&1
P=12 bash $D/runx3.sh $D/e > $D/run_e.txt 2>&1
P=14 bash $D/runx3.sh $D/a > $D/run_a.txt 2>&1
echo "batch2 $(( $(date +%s)-s ))s" >> $D/batch2.log

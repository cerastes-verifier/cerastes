#!/usr/bin/env bash
# LW3 audit, fixed-cost runs (lane audit, 32 jobs, one at a time): twoedit on lint47 (wvir, y1, y3), lintcmp base vs lint47 over j2a's regen and VIR, diffw (lint47 vs weak1) over wvir, wregen and the LW/LW2 probe outputs
export PYTHONDONTWRITEBYTECODE=1
D=build/audit-LW3
cd /work/cerastes
s=$(date +%s); python3 $D/twoedit.py $D/te47_vir.tsv 32 build/audit-LW/wvir > $D/te47_vir.out 2>&1; echo "twoedit wvir $(( $(date +%s)-s ))s" >> $D/batch1.log
s=$(date +%s); python3 $D/twoedit.py $D/te47_y1.tsv 4 build/audit-LW/y/out/y1_arrays_beside.c23.vpr build/audit-LW/y/out/y1_arrays_beside.c++20.vpr > $D/te47_y1.out 2>&1; echo "twoedit y1 $(( $(date +%s)-s ))s" >> $D/batch1.log
s=$(date +%s); python3 $D/twoedit.py $D/te47_y3.tsv 4 build/audit-LW2/y3/out/y3_matrix_beside.c23.vpr build/audit-LW2/y3/out/y3_matrix_beside.c++20.vpr > $D/te47_y3.out 2>&1; echo "twoedit y3 $(( $(date +%s)-s ))s" >> $D/batch1.log
s=$(date +%s); python3 scripts/lintcmp.py --base build/audit-LW/base --new scripts --jobs 32 --out $D/lintcmp47 build/audit-LW/regen build/audit-LW/vir > $D/lintcmp47.log 2>&1; echo "lintcmp rc=$? $(( $(date +%s)-s ))s" >> $D/batch1.log
s=$(date +%s); python3 $D/diffw.py 32 build/audit-LW/wvir build/audit-LW/wregen build/audit-LW/x build/audit-LW/x2 build/audit-LW/y build/audit-LW/w build/audit-LW2/s build/audit-LW2/r3 build/audit-LW2/y3 build/audit-LW2/z build/audit-LW2/g build/audit-LW2/twotype > $D/diffw_corpora.out 2>&1; echo "diffw corpora $(( $(date +%s)-s ))s" >> $D/batch1.log
echo DONE >> $D/batch1.log

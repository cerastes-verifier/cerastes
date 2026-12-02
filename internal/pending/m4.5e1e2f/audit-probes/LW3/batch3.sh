#!/usr/bin/env bash
# LW3 audit, item 1(f): does the pinning to the entry's type decide any mutant?  lint_mutate with NEW = weak1 (the pinning removed) and BASE = lint47: a "regression" is a mutant clean under
# weak1 and refused by lint47, i.e. one the pinning decides.  16 jobs (batch2's Silicon runs take the rest of the lane's 32).
export PYTHONDONTWRITEBYTECODE=1
D=build/audit-LW3
cd /work/cerastes
s=$(date +%s)
python3 scripts/lint_mutate.py --new $D/weak1 --base scripts --scope contracts --classes count-restated,loaded-restated,witness-entry-renamed,witness-type-bogus,witness-entry-dropped,witness-comment-dropped,ensures-false,row-dropped,row-doubled --max-per-class 12 --seed 3 --jobs 16 --by-kind --out $D/mutw_vir_contracts.tsv build/audit-LW/wvir > $D/mutw_vir_contracts.log 2>&1
echo "mutw vir contracts rc=$? $(( $(date +%s)-s ))s" >> $D/batch3.log
s=$(date +%s)
two=$(ls build/audit-LW2/twotype/*/*.vpr scripts/testdata/part_w/*.vpr 2>/dev/null)
python3 scripts/lint_mutate.py --new $D/weak1 --base scripts --scope contracts --jobs 16 --by-kind --out $D/mutw_two_contracts.tsv $two > $D/mutw_two_contracts.log 2>&1
echo "mutw two contracts rc=$? $(( $(date +%s)-s ))s" >> $D/batch3.log
s=$(date +%s)
python3 scripts/lint_mutate.py --new $D/weak1 --base scripts --scope trusted --jobs 16 --by-kind --out $D/mutw_two_trusted.tsv $two > $D/mutw_two_trusted.log 2>&1
echo "mutw two trusted rc=$? $(( $(date +%s)-s ))s" >> $D/batch3.log
echo DONE >> $D/batch3.log

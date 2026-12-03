#!/usr/bin/env bash
# Task 2 of instance 4 (the three items the preflight row names beyond the briefing).  Run once; never run again.
cd /work/cerastes || exit 1
. build/env.sh
O=build/e2-c4-task2.log
: > "$O"
note() { printf '\n#### %s\n' "$*" | tee -a "$O"; }
t0=$SECONDS
note "1a regen_vpr.py --out build/e2-c4-regen (default selection)"
t=$SECONDS
python3 scripts/regen_vpr.py --out build/e2-c4-regen > build/e2-c4-regen.log 2>&1
echo "exit $? ($((SECONDS-t))s)" | tee -a "$O"; tail -n 3 build/e2-c4-regen.log | tee -a "$O"
note "1b vprdiff.py build/e2-jb2-regen build/e2-c4-regen"
python3 scripts/vprdiff.py build/e2-jb2-regen build/e2-c4-regen > build/e2-c4-vprdiff.txt 2>&1
echo "exit $?" | tee -a "$O"; wc -l build/e2-c4-vprdiff.txt | tee -a "$O"; head -n 60 build/e2-c4-vprdiff.txt >> "$O"
note "1c lint_viper.py build/e2-c4-regen"
t=$SECONDS
python3 scripts/lint_viper.py build/e2-c4-regen > build/e2-c4-lint.log 2>&1
echo "exit $? ($((SECONDS-t))s)" | tee -a "$O"; tail -n 5 build/e2-c4-lint.log | tee -a "$O"
note "2 VIR cases e2a_ e2b_ through the harness"
rm -rf build/e2-c4-vir-e2; mkdir -p build/e2-c4-vir-e2
cp build/vir-selftest/e2a_* build/vir-selftest/e2b_* build/e2-c4-vir-e2/
nfiles=$(ls build/e2-c4-vir-e2 | wc -l)
ncases=$(ls build/e2-c4-vir-e2/*.vpr | wc -l)
echo "files $nfiles cases $ncases" | tee -a "$O"
t=$SECONDS
python3 scripts/run_tests.py --expect-passed "$ncases" build/e2-c4-vir-e2 > build/e2-c4-vir-e2.log 2>&1
echo "exit $? ($((SECONDS-t))s)" | tee -a "$O"; tail -n 4 build/e2-c4-vir-e2.log | tee -a "$O"
note "3 rejections.py build/e2-c4-rej.txt --base build/e2-jb2-rej.txt"
t=$SECONDS
python3 scripts/rejections.py build/e2-c4-rej.txt --base build/e2-jb2-rej.txt > build/e2-c4-rej.log 2>&1
echo "exit $? ($((SECONDS-t))s)" | tee -a "$O"; grep -v "^note:" build/e2-c4-rej.log | tail -n 30 | cut -c1-220 | tee -a "$O"
echo "TOTAL $((SECONDS-t0))s" | tee -a "$O"

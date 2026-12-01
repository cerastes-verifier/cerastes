cd /work/cerastes && . build/env.sh
P=build/e1e2e-j5; mkdir -p $P
python3 scripts/regen_vpr.py --out $P/regen -j 16 > $P/regen.log 2>&1; echo regen rc=$?; tail -n 2 $P/regen.log
python3 scripts/vprdiff.py build/e1e2e-a3e4/base-regen $P/regen > $P/vprdiff-base.log 2>&1; echo vprdiff-base rc=$?; tail -n 4 $P/vprdiff-base.log
python3 scripts/vprdiff.py $P/j3-regen $P/regen > $P/vprdiff-j3.log 2>&1; echo vprdiff-j3 rc=$?; head -n 40 $P/vprdiff-j3.log
python3 scripts/rejections.py $P/rej.txt --base build/e1e2e-a3e4/rejected-base.txt -j 16 > $P/rej.log 2>&1; echo rej rc=$?; grep -E "^(total|added|changed|removed)|MISMATCH" $P/rej.log
echo done > $P/proof.done

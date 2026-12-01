cd /work/cerastes && . build/env.sh
P=build/e1e2e-j6; mkdir -p $P
t0=$(date +%s)
python3 scripts/regen_vpr.py --out $P/regen -j 32 > $P/regen.log 2>&1; echo "regen rc=$? $(( $(date +%s)-t0 ))s"; tail -n 2 $P/regen.log
python3 scripts/vprdiff.py build/e1e2e-j1/base/regen $P/regen > $P/vprdiff-base.log 2>&1; echo vprdiff-base rc=$?; tail -n 5 $P/vprdiff-base.log
t0=$(date +%s)
build/cerastes-vir-selftest $P/vir > $P/vir.log 2>&1; echo "selftest rc=$? $(( $(date +%s)-t0 ))s"; tail -n 2 $P/vir.log
(cd build/e1e2e-j1/base/vir && find . -type f | sort) > $P/vb.list; (cd $P/vir && find . -type f | sort) > $P/vn.list
wc -l $P/vb.list $P/vn.list
echo base-only:; comm -23 $P/vb.list $P/vn.list | head -n 5; echo base-differ:; comm -12 $P/vb.list $P/vn.list | while read f; do cmp -s build/e1e2e-j1/base/vir/$f $P/vir/$f || echo $f; done | head -n 20; echo vir-cmp-done
cmp build/e1e2e-j1/rejected-base.txt build/m4.5e1e2e-s0-skip 2>/dev/null
t0=$(date +%s)
python3 scripts/rejections.py $P/rej.txt --base build/e1e2e-j1/rejected-base.txt -j 32 > $P/rej.log 2>&1; echo "rej rc=$? $(( $(date +%s)-t0 ))s"; grep -E "^(total|added|changed|removed)|MISMATCH" $P/rej.log
echo done > $P/stepsA.done

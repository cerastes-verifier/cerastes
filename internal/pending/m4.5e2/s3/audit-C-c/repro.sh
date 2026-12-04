#!/usr/bin/env bash
# audit C-c: reproduce the join's evidence (self-test vs base, rejection corpus vs base, regeneration vs base); 4 parallel at most
L=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local
A=$L/build/audit-C-c
export TMPDIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/tmp
cd "$L" || exit 2
. build/env.sh
mkdir -p "$A/vir"
t0=$(date +%s)
build/cerastes-vir-selftest "$A/vir" > "$A/selftest.log" 2>&1; echo "selftest rc=$? $(( $(date +%s) - t0 ))s" >> "$A/repro.done"
tail -1 "$A/selftest.log" >> "$A/repro.done"
python3 - "$L/build/e2s3-base/vir" "$A/vir" >> "$A/repro.done" <<'PY'
import sys, os, filecmp
b, n = sys.argv[1], sys.argv[2]
bf = sorted(os.listdir(b)); nf = set(os.listdir(n))
missing = [f for f in bf if f not in nf]
diff = [f for f in bf if f in nf and not filecmp.cmp(os.path.join(b, f), os.path.join(n, f), shallow=False)]
new = sorted(nf - set(bf))
print(f"vir vs base: {len(bf)} base files, {len(missing)} missing, {len(diff)} differ, {len(new)} new files ({len([f for f in new if f.endswith('.vpr')])} new .vpr)")
for f in missing[:20]: print("  missing", f)
for f in diff[:20]: print("  differs", f)
PY
t0=$(date +%s)
python3 scripts/rejections.py "$A/rej.txt" --base build/e2s3-rejected-base.txt -j 4 > "$A/rej.log" 2>&1; echo "rej rc=$? $(( $(date +%s) - t0 ))s" >> "$A/repro.done"
t0=$(date +%s)
python3 scripts/regen_vpr.py --out "$A/regen" -j 4 > "$A/regen.log" 2>&1; echo "regen rc=$? $(( $(date +%s) - t0 ))s" >> "$A/repro.done"
tail -2 "$A/regen.log" >> "$A/repro.done"
python3 scripts/vprdiff.py build/e2s3-base/regen "$A/regen" > "$A/vprdiff.log" 2>&1; echo "vprdiff rc=$?" >> "$A/repro.done"
tail -3 "$A/vprdiff.log" >> "$A/repro.done"
echo "lane status lines: $(git status --short | wc -l)" >> "$A/repro.done"
echo finished >> "$A/repro.done"

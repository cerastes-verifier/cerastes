#!/usr/bin/env bash
# audit C-e: the self-test against the base's files and against round C-d's (e2-j43), the rejection record against C-d's, the regeneration against C-d's; 4 parallel at most; writes only under audit-C-e
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3
A=$W/build/m4.5e2/audit-C-e
D=$W/build/m4.5e2/audit-C-d
BASEVIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/vir
export TMPDIR=$W/build/m4.5e2/tmp
export PYTHONDONTWRITEBYTECODE=1
cd "$W" || exit 2
. build/env.sh
mkdir -p "$A/vir"
t0=$(date +%s)
build/cerastes-vir-selftest "$A/vir" > "$A/selftest.log" 2>&1; echo "selftest rc=$? $(( $(date +%s) - t0 ))s" >> "$A/repro.done"
tail -1 "$A/selftest.log" >> "$A/repro.done"
python3 - "$BASEVIR" "$D/vir" "$A/vir" >> "$A/repro.done" <<'PY'
import sys, os, filecmp
for label, b in (("base", sys.argv[1]), ("C-d (e2-j43)", sys.argv[2])):
    n = sys.argv[3]
    bf = sorted(os.listdir(b)); nf = set(os.listdir(n))
    missing = [f for f in bf if f not in nf]
    diff = [f for f in bf if f in nf and not filecmp.cmp(os.path.join(b, f), os.path.join(n, f), shallow=False)]
    new = sorted(nf - set(bf))
    print(f"vir vs {label}: {len(bf)} files there, {len(missing)} missing now, {len(diff)} differ, {len(new)} new files")
    for f in missing[:40]: print("  missing", f)
    for f in diff[:40]: print("  differs", f)
    if label != "base":
        for f in new[:40]: print("  new", f)
PY
t0=$(date +%s)
python3 scripts/rejections.py "$A/rej.txt" --base "$D/rej.txt" -j 4 > "$A/rej.log" 2>&1; echo "rej rc=$? $(( $(date +%s) - t0 ))s" >> "$A/repro.done"
t0=$(date +%s)
python3 scripts/regen_vpr.py --out "$A/regen" -j 4 > "$A/regen.log" 2>&1; echo "regen rc=$? $(( $(date +%s) - t0 ))s" >> "$A/repro.done"
tail -2 "$A/regen.log" >> "$A/repro.done"
python3 scripts/vprdiff.py "$D/regen" "$A/regen" > "$A/vprdiff.log" 2>&1; echo "vprdiff rc=$?" >> "$A/repro.done"
tail -3 "$A/vprdiff.log" >> "$A/repro.done"
echo finished >> "$A/repro.done"

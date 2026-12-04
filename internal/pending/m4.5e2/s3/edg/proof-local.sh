#!/usr/bin/env bash
# usage: proof-local.sh <ref> <tag>
# Closed-gate (or any) composition proof in the LOCAL lane, against the local baseline
# (lane build/e2s3-base/{regen,vir}, build/e2s3-rejected-base.txt; see state file).
# Checks the snapshot out detached in the lane, builds at -j 8, then under the local-run lock:
#   1. VIR self-test -> build/e2s3-<tag>/vir (problems; old cases identical to base vir; new counted)
#   2. rejections.py --base build/e2s3-rejected-base.txt
#   3. regen_vpr.py -> build/e2s3-<tag>/regen, vprdiff.py against the base regen
# Writes a summary to <session>/build/m4.5e2/logs/<tag>-proof.done (last line "finished").
# Never run a second proof beside this one; the lane is edg-backend's.
set -u
S=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3
L=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local
export TMPDIR=$S/build/m4.5e2/tmp
ref="$1"; tag="$2"; LOG=$S/build/m4.5e2/logs; D=$LOG/$tag-proof.done
rm -f "$D"
cd "$L" || exit 2
[ -d build/e2s3-base/regen ] || { echo "no baseline" > "$D"; exit 2; }
git checkout -q -f --detach "refs/tmp/$ref" || { echo "checkout failed" > "$D"; exit 1; }
echo "ref $ref $(git rev-parse --short HEAD)" > "$D"
{ time flock "$S/build/m4.5e2/build.lock" cmake --build build/cmake -j 8; } > "$LOG/$tag-build.log" 2>&1 || { echo "build failed" >> "$D"; exit 1; }
. build/env.sh
mkdir -p "build/e2s3-$tag"
# 1. the VIR self-test
rm -rf "build/e2s3-$tag/vir"; mkdir -p "build/e2s3-$tag/vir"
uptime > "$LOG/$tag-vir.uptime"; t0=$(date +%s)
flock "$S/build/m4.5e2/local-run.lock" build/cerastes-vir-selftest "build/e2s3-$tag/vir" > "$LOG/$tag-vir.log" 2>&1; echo "vir rc $? ($(( $(date +%s) - t0 )) s local, uptime $(cat "$LOG/$tag-vir.uptime"))" >> "$D"
tail -1 "$LOG/$tag-vir.log" >> "$D"
python3 - "$L/build/e2s3-base/vir" "$L/build/e2s3-$tag/vir" >> "$D" <<'PY'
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
# 2. rejections
uptime > "$LOG/$tag-rej.uptime"; t0=$(date +%s)
flock "$S/build/m4.5e2/local-run.lock" python3 scripts/rejections.py "build/e2s3-$tag/rej.txt" --base build/e2s3-rejected-base.txt -j 8 > "$LOG/$tag-rej.log" 2>&1; echo "rej rc $? ($(( $(date +%s) - t0 )) s local)" >> "$D"
tail -3 "$LOG/$tag-rej.log" >> "$D"
# 3. regen and vprdiff
rm -rf "build/e2s3-$tag/regen"
uptime > "$LOG/$tag-regen.uptime"; t0=$(date +%s)
flock "$S/build/m4.5e2/local-run.lock" python3 scripts/regen_vpr.py --out "build/e2s3-$tag/regen" -j 8 > "$LOG/$tag-regen.log" 2>&1; echo "regen rc $? ($(( $(date +%s) - t0 )) s local, uptime $(cat "$LOG/$tag-regen.uptime"))" >> "$D"
tail -2 "$LOG/$tag-regen.log" >> "$D"
python3 scripts/vprdiff.py build/e2s3-base/regen "build/e2s3-$tag/regen" > "$LOG/$tag-vprdiff.log" 2>&1; echo "vprdiff rc $?" >> "$D"
tail -3 "$LOG/$tag-vprdiff.log" >> "$D"
echo "status lines: $(git status --short | wc -l)" >> "$D"
echo "constants: $(grep -c 'kPointerArithmeticAnnotations {false}' src/backend/encode.cpp) gate-false, $(grep -c 'kOffsetAtomsLowered {false}' src/backend/encode.cpp) lowered-false" >> "$D"
echo finished >> "$D"

#!/usr/bin/env bash
# baseline.sh <name> <revision> <jobs>: a frozen worktree of <revision> (mkwt.sh), its VIR self-test and its lint, regeneration
# (both modes, with the .map files), corpus lint (CERASTES_JOBS=1), rejections and raw texts, into s1/<name>. Every step's result and
# time in s1/<name>/steps.txt. READY-vpr is written when the regeneration is complete, READY when everything is.
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f
S=$W/build/m4.5e1f/s1
N=$1
REV=$2
J=${3:-4}
B=$S/$N-wt
O=$S/$N
L=$S/$N-logs
rm -f "$O/READY-vpr" "$O/READY"
mkdir -p "$O" "$L"
step() {
    local name=$1; shift; local t0; t0=$(date +%s)
    "$@" > "$L/$name.log" 2>&1
    local rc=$?
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"
    return $rc
}
# FROM=regen resumes after build and st (steps.txt is kept)
if [ "${FROM:-}" != regen ]; then
    : > "$O/steps.txt"
    step build "$S/tools/mkwt.sh" "$N-wt" "$REV" "$N" || { echo "BUILD FAILED"; tail -20 "$L/build.log"; exit 1; }
fi
cd "$B" || exit 1
export CERASTES_JOBS=1
if [ "${FROM:-}" != regen ]; then step st build/cerastes-vir-selftest "$O/st"; fi
# the regeneration comes first after the self-test: others wait for READY-vpr
step regen env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$S/frozen/$N/cerastes" -j "$J" && echo "regeneration complete $(date -u +%FT%TZ)" > "$O/READY-vpr"
step st-lint nice -n 5 python3 scripts/lint_viper.py "$O"/st/*.vpr
step corpus-lint nice -n 5 python3 scripts/lint_viper.py "$O/vpr"
step rejections env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/rejections.py "$O/rejections.txt" --bin-dir build -j "$J"
step rejtexts env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" build -j "$J"
echo ALL >> "$O/steps.txt"
echo "all steps run $(date -u +%FT%TZ) (their results: steps.txt)" > "$O/READY"
for n in st st-lint regen corpus-lint rejections rejtexts; do echo "== $n"; tail -3 "$L/$n.log"; done
cat "$O/steps.txt"

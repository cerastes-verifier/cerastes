#!/usr/bin/env bash
# mbase-baseline.sh <jobs>: the baseline of the frozen mbase binary over main's tests (S/m-base-wt), into S/mbase: self-test
# files, regeneration (both modes, maps; READY-vpr), rejection corpus and raw texts; READY. No lint (main's full check did it).
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f
S=$W/build/m4.5e1f/s1
D=$S/m-base-wt
F=$S/frozen/mbase
O=$S/mbase
L=$S/mbase-logs
J=${1:-4}
mkdir -p "$O" "$L"
rm -f "$O/READY-vpr" "$O/READY"
cd "$D" || exit 1
export CERASTES_JOBS=1
: > "$O/steps.txt"
step() {
    local name=$1; shift; local t0; t0=$(date +%s)
    "$@" > "$L/$name.log" 2>&1
    local rc=$?
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"
    return $rc
}
step st "$F/cerastes-vir-selftest" "$O/st"
step regen env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j "$J" && echo "regeneration complete $(date -u +%FT%TZ)" > "$O/READY-vpr"
step rejections env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/rejections.py "$O/rejections.txt" --bin-dir "$F" -j "$J"
step rejtexts env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" "$F" -j "$J"
echo ALL >> "$O/steps.txt"
echo "all steps run $(date -u +%FT%TZ) (their results: steps.txt)" > "$O/READY"

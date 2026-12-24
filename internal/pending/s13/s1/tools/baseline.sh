#!/usr/bin/env bash
# baseline.sh <name> <revision> <jobs>: a frozen worktree of <revision>, its regeneration, VIR self-test, rejections and texts.
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13
S=$W/build/s13/s1
N=$1; REV=$2; J=${3:-8}
B=$S/$N-wt
O=$S/$N
L=$S/$N-logs
mkdir -p "$O" "$L"
"$S/tools/mkwt.sh" "$N-wt" "$REV" "$N" > "$L/build.log" 2>&1 || { echo "BUILD FAILED"; tail -20 "$L/build.log"; exit 1; }
cd "$B" || exit 1
export CERASTES_JOBS=1
step() {
    local name=$1; shift; local t0; t0=$(date +%s)
    "$@" > "$L/$name.log" 2>&1
    local rc=$?
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"
}
: > "$O/steps.txt"
step st build/cerastes-vir-selftest "$O/st"
step regen nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$S/frozen/$N/cerastes" -j "$J"
step rejections env MEM_ONE=20G "$S/tools/memrun" nice -n 5 python3 scripts/rejections.py "$O/rejections.txt" -j "$J"
step rejtexts env MEM_ONE=20G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" build -j "$J"
echo ALL >> "$O/steps.txt"
for n in st regen rejections rejtexts; do echo "== $n"; tail -2 "$L/$n.log"; done
cat "$O/steps.txt"

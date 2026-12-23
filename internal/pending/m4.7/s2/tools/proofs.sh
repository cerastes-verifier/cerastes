#!/usr/bin/env bash
# M4.7 session 2: the proofs of snapshot x5 against $S/base; at most 2 verifier runs at a time.
S=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s2
O=$S/x5
L=$O/logs
cd "$S/audit-x5-wt" || exit 1
export CERASTES_JOBS=1
step() {
    local name=$1; shift; local t0; t0=$(date +%s)
    "$@" > "$L/$name.log" 2>&1
    local rc=$?
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"
}
: > "$O/steps.txt"
step st build/cerastes-vir-selftest "$O/st"
step regen python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$S/frozen/x5/cerastes" -j 3
step vprdiff python3 scripts/vprdiff.py "$S/base/vpr" "$O/vpr"
step rejections python3 scripts/rejections.py "$O/rejections.txt" --base "$S/base/rejections.txt" -j 3
step rejtexts python3 internal/pending/m4.5f5/s4/tools/rejtexts.py "$O/rej-out" build -j 3

echo ALL >> "$O/steps.txt"

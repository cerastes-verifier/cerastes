#!/usr/bin/env bash
# baseline.sh <name> <revision> <regeneration jobs> [verifier jobs]: a frozen worktree of <revision>, its VIR self-test and regeneration, both lints,
# rejections and texts. SKIP_BUILD=1 when mkwt.sh ran already. READY-regen when the regeneration is complete, READY when all is.
# The regeneration runs no Silicon; the rejections do run the verifier, at most [verifier jobs] at a time (default 2).
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3
S=$W/build/m4.5e3/s4
N=$1; REV=$2; RJ=${3:-8}; VJ=${4:-2}; FN=${FROZEN:-$N}
B=$S/$N-wt
O=$S/$N
L=$S/$N-logs
mkdir -p "$O" "$L"
if [ "${SKIP_BUILD:-0}" != 1 ]; then "$S/tools/mkwt.sh" "$N-wt" "$REV" "$FN" > "$L/build.log" 2>&1 || { echo "BUILD FAILED"; tail -20 "$L/build.log"; exit 1; }; fi
cd "$B" || exit 1
export CERASTES_JOBS=1
step() {
    local name=$1; shift; local t0; t0=$(date +%s)
    "$@" > "$L/$name.log" 2>&1
    local rc=$?
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"
}
: > "$O/steps.txt"
step st "$S/tools/memrun" nice -n 5 build/cerastes-vir-selftest "$O/st"
step regen nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$S/frozen/$FN/cerastes" -j "$RJ"
grep -q "^regen rc=0 " "$O/steps.txt" && date -u +%FT%TZ > "$O/READY-regen"
# shellcheck disable=SC2086,SC2046
step stlint nice -n 5 python3 scripts/lint_viper.py "$O"/st/*.vpr
step vlint nice -n 5 python3 scripts/lint_viper.py "$O/vpr"
step rejections env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/rejections.py "$O/rejections.txt" -j "$VJ"
step rejtexts env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" build -j "$VJ"
echo ALL >> "$O/steps.txt"
date -u +%FT%TZ > "$O/READY"
for n in st regen stlint vlint rejections rejtexts; do echo "== $n"; tail -2 "$L/$n.log"; done
cat "$O/steps.txt"

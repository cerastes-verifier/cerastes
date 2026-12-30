#!/usr/bin/env bash
# baseline.sh <name> <revision> <regeneration jobs> [verifier jobs]: a frozen worktree of <revision>, its regeneration, VIR self-test, rejections and texts.
# The regeneration runs no Silicon; the rejections do run the verifier, at most [verifier jobs] at a time (default 2).
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19
S=$W/build/s19/s1
N=$1; REV=$2; RJ=${3:-8}; VJ=${4:-2}
B=$S/$N-wt
O=$S/$N
L=$S/$N-logs
mkdir -p "$O" "$L"
[ -f "$S/frozen/$N/README" ] || "$S/tools/mkwt.sh" "$N-wt" "$REV" "$N" > "$L/build.log" 2>&1 || { echo "BUILD FAILED"; tail -20 "$L/build.log"; exit 1; }
cd "$B" || exit 1
# shellcheck source=/dev/null
. "$B/build/env.sh"
export CERASTES_JOBS=1
step() {
    local name=$1; shift; local t0; t0=$(date +%s)
    "$@" > "$L/$name.log" 2>&1
    local rc=$?
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"
}
: > "$O/steps.txt"
step st "$S/tools/memrun" nice -n 5 build/cerastes-vir-selftest "$O/st"
step regen nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$S/frozen/$N/cerastes" -j "$RJ"
step rejtexts env MEM_RUNNER=1 "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" build -j "$VJ"
# the record of tags and lines is derived from those raw outputs, so that the verifier runs are made once
step rejections env MEM_RUNNER=1 "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejrecord.py" "$B" "$O/rej-out" "$O/rejections.txt"
echo ALL >> "$O/steps.txt"
for n in st regen rejections rejtexts; do echo "== $n"; tail -2 "$L/$n.log"; done
cat "$O/steps.txt"

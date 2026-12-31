#!/usr/bin/env bash
# side.sh <name> <revision> [regeneration jobs] [refusal jobs]: the witness of one side for the join's proof:
# worktree S/side-<name>-wt with its frozen build S/frozen/side-<name>, then in parallel the self-test files,
# the regeneration and the refusals' raw texts and record, into S/side-<name>/ (logs S/side-<name>-logs/).  No Silicon.
set -uo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8
S=$W/build/m4.8/s3
N=side-$1; REV=$2; RJ=${3:-5}; VJ=${4:-2}
B=$S/$N-wt; O=$S/$N; L=$S/$N-logs; F=$S/frozen/$N
mkdir -p "$O" "$L"
if [ ! -f "$F/README" ]; then
    JOBS=${BUILD_JOBS:-8} "$S/tools/mkwt.sh" "$N-wt" "$REV" "$N" > "$L/build.log" 2>&1 || { echo "BUILD FAILED $N" >> "$O/steps.txt"; exit 1; }
fi
: > "$O/steps.txt"
export CERASTES_JOBS=1
step() {
    local name=$1; shift; local t0; t0=$(date +%s)
    "$@" > "$L/$name.log" 2>&1
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$?" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"
}
inside() { env -C "$B" bash -c '. build/env.sh && exec "$@"' bash "$@"; }
step st inside "$S/tools/memrun" nice -n 5 "$F/cerastes-vir-selftest" "$O/st" &
step regen inside nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j "$RJ" &
{
    step rejtexts inside env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" build -j "$VJ"
    step rejections inside env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejrecord.py" "$B" "$O/rej-out" "$O/rejections.txt" --keep-failures
} &
wait
echo ALL >> "$O/steps.txt"

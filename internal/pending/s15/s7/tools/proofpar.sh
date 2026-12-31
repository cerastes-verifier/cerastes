#!/usr/bin/env bash
# proofpar.sh <name> <checkout with the tests> <frozen name> <regeneration jobs> <verifier jobs>: proof.sh with its three independent steps side by side.
# The self-test and the regeneration run no Silicon; the refusals do (at most <verifier jobs>). The record follows the refusals.
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s7; N=$1; D=$2; F=$S/frozen/$3; J=$4; V=$5; O=$S/$N; L=$S/$N-logs; mkdir -p "$O" "$L"
cd "$D" || exit 1; export CERASTES_JOBS=1
# shellcheck source=/dev/null
. "$D/build/env.sh"
: > "$O/steps.txt"
step() { local n=$1; shift; local t0; t0=$(date +%s); "$@" > "$L/$n.log" 2>&1; echo "$n rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"; }
step st "$F/cerastes-vir-selftest" "$O/st" &
step regen nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j "$J" &
{ step rejtexts env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" build -j "$V"
  step rejections env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejrecord.py" "$D" "$O/rej-out" "$O/rejections.txt" --keep-failures; } &
wait
echo ALL >> "$O/steps.txt"; cat "$O/steps.txt"

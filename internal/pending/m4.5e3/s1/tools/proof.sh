#!/usr/bin/env bash
# proof.sh <name> <checkout with the tests> <frozen name> <jobs for rejections> [regeneration jobs=4]: self-test, regeneration (under S/regen.lock),
# rejections and raw texts of a frozen binary over a checkout's tests, into S/<name> (logs S/<name>-logs); REJ=0 leaves the rejections out
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1; N=$1; D=$2; F=$S/frozen/$3; J=$4; RJ=${5:-4}; O=$S/$N; L=$S/$N-logs; mkdir -p "$O" "$L"
# run it from the frozen binary's own checkout: the vlibc_source_fixture tests read no other
cd "$D" || exit 1; export CERASTES_JOBS=1; : > "$O/steps.txt"
step() { local n=$1; shift; local t0; t0=$(date +%s); "$@" > "$L/$n.log" 2>&1; echo "$n rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"; }
step st "$S/tools/memrun" nice -n 5 "$F/cerastes-vir-selftest" "$O/st"
step regen flock "$S/regen.lock" nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j "$RJ"
if [ "${REJ:-1}" = 1 ]; then
    step rejections env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/rejections.py "$O/rejections.txt" -j "$J"
    step rejtexts env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" build -j "$J"
fi
echo ALL >> "$O/steps.txt"

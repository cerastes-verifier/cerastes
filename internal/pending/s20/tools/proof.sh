#!/usr/bin/env bash
# proof.sh <name> <checkout with the tests> <frozen name> <jobs>: self-test, regeneration, rejections and texts of a frozen binary over a checkout's tests, into s1/<name>
# <jobs> are the regeneration jobs (no Silicon); the rejection runs take VJ jobs (default 8): they end before Silicon.
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s1; N=$1; D=$2; F=$S/frozen/$3; J=$4; O=$S/$N; L=$S/$N-logs; mkdir -p "$O" "$L"
# run it from the frozen binary's own checkout: the vlibc_source_fixture tests read no other
cd "$D" || exit 1; export CERASTES_JOBS=1
# shellcheck source=/dev/null
. "$D/build/env.sh"
: > "$O/steps.txt"
step() { local n=$1; shift; local t0; t0=$(date +%s); "$@" > "$L/$n.log" 2>&1; echo "$n rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"; }
step st "$F/cerastes-vir-selftest" "$O/st"
step regen nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j "$J"
if [ "${REJ:-1}" = 1 ]; then
step rejtexts env MEM_ONE=12G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" build -j "${VJ:-8}"
step rejections env MEM_ONE=12G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejrecord.py" "$D" "$O/rej-out" "$O/rejections.txt" --keep-failures; fi
echo ALL >> "$O/steps.txt"

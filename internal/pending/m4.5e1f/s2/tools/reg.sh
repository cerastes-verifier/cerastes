#!/usr/bin/env bash
# reg.sh <name> <checkout under s2> <frozen name> <jobs>: base2.sh over another checkout and binary, into S/<name>
# reg.sh <name> <checkout under s2> <frozen name> <jobs>: base2.sh over another checkout and binary, into S/<name>
# reg.sh <name> <checkout under s2> <frozen name> <jobs>: base2.sh over another checkout and binary, into S/<name>
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s2
J=$S/$2; O=$S/$1; L=$S/$1-logs; F=$S/frozen/$3
cd "$J" || exit 1
# shellcheck source=/dev/null
. "$J/build/env.sh"
export CERASTES_JOBS=1
mkdir -p "$O" "$L"
: > "$O/steps.txt"
step() { local n=$1; shift; local t0; t0=$(date +%s); "$@" > "$L/$n.log" 2>&1; echo "$n rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"; }
step st "$S/tools/memrun" nice -n 5 "$F/cerastes-vir-selftest" "$O/st"
step regen env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j "$4"
step rejtexts env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts2.py" "$O/rej-out" build -j "$4"
step record python3 "$S/tools/rejrecord.py" "$J" "$O/rej-out" "$O/rejections.txt"
echo ALL >> "$O/steps.txt"

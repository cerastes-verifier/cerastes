#!/usr/bin/env bash
# proofb6.sh: proofj.sh for the checked tree b6ab059196 itself, into $S/b6, few jobs at low priority beside the full check
S=$(cd "$(dirname "$0")/.." && pwd); J=$S/check/wt; O=$S/b6; L=$S/b6-logs; F=$S/frozen/b6
cd "$J" || exit 1
# shellcheck source=/dev/null
. "$J/build/env.sh"
export CERASTES_JOBS=1; : > "$O/steps.txt"
step() { local n=$1; shift; local t0; t0=$(date +%s); "$@" > "$L/$n.log" 2>&1; echo "$n rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"; }
step st "$F/cerastes-vir-selftest" "$O/st"
step regen python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j 4
step rejtexts python3 "$S/tools/rejtexts2.py" "$O/rej-out" build -j 4
step record python3 "$S/tools/rejrecord.py" "$J" "$O/rej-out" "$O/rejections.txt"
echo ALL >> "$O/steps.txt"

#!/usr/bin/env bash
# p1proof.sh: S/tools/proof.sh's four steps for frozen/p1 over the BASE's checkout (base-wt).  proof.sh itself would run the refusals with base-wt/build,
# that is the base's binaries; here every run of the refusals takes p1's (p1shim/scripts: cerastes -> frozen/p1, cerastes-fe.sh with an env.sh naming frozen/p1).
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1; D=$S/base-wt; F=$S/frozen/p1; O=$S/p1proof; L=$S/p1proof-logs; mkdir -p "$O" "$L"
cd "$D" || exit 1; export CERASTES_JOBS=1
# shellcheck source=/dev/null
. "$D/build/env.sh"
: > "$O/steps.txt"
step() { local n=$1; shift; local t0; t0=$(date +%s); "$@" > "$L/$n.log" 2>&1; echo "$n rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"; }
step st "$F/cerastes-vir-selftest" "$O/st"
step regen nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j 8
step rejtexts env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" "$S/p1shim/scripts" -j 2
step rejections env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/p1rejrecord.py" "$D" "$O/rej-out" "$O/rejections.txt" "$S/p1shim/scripts" --keep-failures
echo ALL >> "$O/steps.txt"

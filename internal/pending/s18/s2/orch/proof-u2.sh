#!/usr/bin/env bash
# the proof of u2: self-test and regeneration in one lane, refusals and their raw texts in the other; then the comparisons with S/base
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2; F=$S/frozen/u2; O=$S/pu2; L=$S/pu2-logs; mkdir -p "$O" "$L"
until [ -e "$F/README" ]; do sleep 5; done
cd "$S/u2-wt" || exit 1; export CERASTES_JOBS=1; : > "$O/steps.txt"
step() { local n=$1; shift; local t0; t0=$(date +%s); "$@" > "$L/$n.log" 2>&1; echo "$n rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"; }
( step st "$F/cerastes-vir-selftest" "$O/st"; step regen nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j 6 ) &
( step rejections env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/rejections.py "$O/rejections.txt" -j 2
  step rejtexts env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" build -j 2 ) &
wait
echo ALL >> "$O/steps.txt"
{ python3 "$S/tools/cmpvpr.py" "$S/base/vpr" "$O/vpr"; echo; python3 "$S/tools/uncond.py" "$S/base/vpr" "$O/vpr" | tail -60; echo; python3 "$S/tools/cmpreg.py" "$S/base/st" "$O/st"; echo; cat "$S/tools/cmprej.sh" | head -3; diff "$S/base/rejections.txt" "$O/rejections.txt" | grep '^[<>]' | cut -c1-160 | sort | uniq -c | head -80; python3 "$S/tools/cmptexts.py" "$S/base/rej-out" "$O/rej-out"; } > "$O/compare.txt" 2>&1
echo COMPARED >> "$O/steps.txt"

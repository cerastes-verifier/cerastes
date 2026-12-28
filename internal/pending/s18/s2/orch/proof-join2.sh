#!/usr/bin/env bash
# the proof of join2: self-test and regeneration in one lane, refusals and their raw texts in the other; then the comparisons with S/base
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2; F=$S/frozen/join2; O=$S/pjoin2; L=$S/pjoin2-logs; mkdir -p "$O" "$L"
until [ -e "$F/README" ]; do sleep 5; done
cd "$S/join2-wt" || exit 1; export CERASTES_JOBS=1; : > "$O/steps.txt"
step() { local n=$1; shift; local t0; t0=$(date +%s); "$@" > "$L/$n.log" 2>&1; echo "$n rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"; }
( step st "$F/cerastes-vir-selftest" "$O/st"; step regen nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j 12 ) &
( step rejections env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/rejections.py "$O/rejections.txt" -j 2
  step rejtexts env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" build -j 2 ) &
wait
echo ALL >> "$O/steps.txt"
E=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s3; H=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1/edg-backend-M/final
{ python3 "$S/tools/cmpjoin.py" "$O/vpr" "$E/base/vpr" s18="$S/pu2/vpr" kw="$H/vpr" e3="$E/b1-v0/vpr"; echo; python3 "$S/tools/cmpjoin.py" "$O/st" "$E/base/st" s18="$S/pu2/st" kw="$H/st" e3="$E/b1-v0/st"; echo; python3 "$S/tools/cmpjoin.py" "$O/rej-out" "$E/base/rej-out" s18="$S/pu2/rej-out" kw="$H/rej-out" e3="$E/b1-v0/rej-out"; } > "$O/compare.txt" 2>&1
echo COMPARED >> "$O/steps.txt"

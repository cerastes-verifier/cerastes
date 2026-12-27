#!/usr/bin/env bash
# the merged binary over the merged tree's tests, from its own checkout: self-test, regeneration, rejections with raw texts
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3 || exit 1; O=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1/pmg; L=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1/pmg-logs; mkdir -p $O $L; export CERASTES_JOBS=1; : > $O/steps.txt
step() { local n=$1; shift; local t0; t0=$(date +%s); "$@" > "$L/$n.log" 2>&1; echo "$n rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"; }
step st /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1/frozen/mg/cerastes-vir-selftest $O/st
step regen nice -n 5 python3 scripts/regen_vpr.py --out $O/vpr --cerastes /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1/frozen/mg/cerastes -j 12
step rejtexts env MEM_ONE=16G /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1/tools/memrun nice -n 5 python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1/tools/rejtexts.py $O/rej-out build -j 10
cat $O/steps.txt; tail -n 2 $L/regen.log $L/rejtexts.log

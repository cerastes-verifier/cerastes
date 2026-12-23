#!/usr/bin/env bash
# base (S16's build, main's code) against new (m5b: 747 + the pin with 1010's fix), both on S16's tests
set -u
J=${J:-12}; O=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b/diff; R="env -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16 PYTHONDONTWRITEBYTECODE=1 CERASTES_JOBS=1"
st(){ n=$1; shift; t0=$(date +%s); "$@" > $O/$n.log 2>&1; echo "$n rc=$? seconds=$(($(date +%s)-t0)) done=$(date -u +%H:%M:%SZ)" >> $O/steps.txt; }
for k in base new; do
  st $k-rejections $R python3 scripts/rejections.py $O/$k-rejections.txt --bin-dir /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b/bin-$k -j $J
  st $k-rejtexts $R python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b/tools/rejtexts.py $O/$k-rej-out /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b/bin-$k -j $J
  st $k-list $R python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b/tools/listing.py $O/$k-list $J /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b/bin-$k/cerastes-fe.sh
  st $k-regen $R python3 scripts/regen_vpr.py --out $O/$k-vpr --cerastes /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b/bin-$k/cerastes -j $J
done
st vprdiff python3 scripts/vprdiff.py --strict-new $O/base-vpr $O/new-vpr
echo ALL >> $O/steps.txt

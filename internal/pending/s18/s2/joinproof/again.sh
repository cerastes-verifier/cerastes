#!/usr/bin/env bash
# the ownership proof again, with its output kept: half B's side rebuilt from 257d7f9823, at the lowest priority beside the check
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2; E=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s3
JOBS=4 nice -n 19 "$S/tools/mkwt.sh" kw-wt 257d7f9823 kw > "$S/orch/joinproof/mkwt.log" 2>&1 || exit 1
cd "$S/kw-wt" || exit 1; export CERASTES_JOBS=1; mkdir -p "$S/pkw"
nice -n 19 "$S/frozen/kw/cerastes-vir-selftest" "$S/pkw/st" > "$S/orch/joinproof/st.log" 2>&1
nice -n 19 python3 scripts/regen_vpr.py --out "$S/pkw/vpr" --cerastes "$S/frozen/kw/cerastes" -j 4 > "$S/orch/joinproof/regen.log" 2>&1
MEM_ONE=16G nice -n 19 "$S/tools/memrun" python3 "$S/tools/rejtexts.py" "$S/pkw/rej-out" build -j 1 > "$S/orch/joinproof/texts.log" 2>&1
echo DONE > "$S/orch/joinproof/done"

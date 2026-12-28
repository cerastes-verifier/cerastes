#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2; E=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s3
cd "$S/join2-wt" || exit 1
rm -rf "$S/orch/vpr-b2"
python3 scripts/regen_vpr.py --out "$S/orch/vpr-b2" --cerastes "$E/frozen/b2/cerastes" -j 8 --only $(git ls-files 'tests/memory/forall_*' 'tests/memory/negative/forall_*')

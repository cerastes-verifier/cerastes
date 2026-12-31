#!/usr/bin/env bash
# checkdrv.sh <commit>: the checks of Commit C that depend on src/ alone, side by side on the landing worktree.
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s4; D=$S/land-wt; L=$S/orch/checkdrv; mkdir -p "$L/vir"
JOBS=${JOBS:-14} "$S/tools/landwt.sh" "$1" > "$L/build.log" 2>&1 || { echo "build failed"; tail -5 "$L/build.log"; exit 1; }
export D S L; . "$D/build/env.sh"
one() { local n=${1%%|*} c=${1#*|} s=$(date +%s); (cd "$D" && bash -c "$c") > "$L/$n.log" 2>&1; local rc=$?; echo "$n rc=$rc $(( $(date +%s)-s )) s: $(tail -1 "$L/$n.log" | cut -c1-170)"; }
export -f one
printf '%s\0' 'driver|build/cerastes --selftest' 'vir|build/cerastes-vir-selftest "$L"/vir' 'fingerprint|python3 scripts/shim_fingerprint.py --all' \
  'values|CERASTES_JOBS=8 python3 scripts/stdlib_values.py' | xargs -0 -P 4 -I{} bash -c 'one "$1"' _ {}

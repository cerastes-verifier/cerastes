#!/usr/bin/env bash
# lint.sh <scripts dir: c4|c1> <vpr...>
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/k2-wt/build/env.sh
export CERASTES_JOBS=1
d=$1; shift
for f in "$@"; do echo "== $(basename $f) $(python3 $S/audit-r2/$d/scripts/lint_viper.py $f 2>&1 | cut -c1-420 | tail -4)"; done

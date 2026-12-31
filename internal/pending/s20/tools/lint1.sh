#!/usr/bin/env bash
# lint1.sh <checkout dir> <frozen name> <out name> <list>: the no-Silicon regeneration of the listed tests and the checkout's lint over it
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s1
cd "$S/$1" || exit 1
. build/env.sh; export CERASTES_JOBS=1
mapfile -t T < "$4"; O=$S/orch/$3; rm -rf "$O"
nice -n 10 python3 scripts/regen_vpr.py --out "$O" --cerastes "$S/frozen/$2/cerastes" -j 4 --only "${T[@]}" > "$O.regen.log" 2>&1; echo "regen rc=$?"; tail -2 "$O.regen.log"
find "$O" -name '*.vpr' | wc -l
nice -n 10 python3 scripts/lint_viper.py "$O" > "$O.lint.log" 2>&1; echo "lint rc=$?"; tail -5 "$O.lint.log"
